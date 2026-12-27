import random
import re

TOHUM = 2026
SENARYO_SAYISI = 200
COP_SAYISI = 100
LIMITLER = {"withdrawal": 50000, "transfer": 100000, "paybill": 200000}


def para_yaz(kurus):
    return f"{kurus // 100}.{kurus % 100:02d}"


def para_oku(metin):
    if not re.fullmatch(r"[0-9]+(\.[0-9]{1,2})?", metin):
        return None
    lira, _, kesir = metin.partition(".")
    return int(lira) * 100 + int(kesir.ljust(2, "0"))


def no_gecerli(metin):
    return re.fullmatch(r"[0-9]{5}", metin) is not None and metin != "00000"


def isim_gecerli(metin):
    return 1 <= len(metin) <= 20 and metin.strip(" ") != "" and not re.search(r'[,"\r\n]', metin)


class Model:
    def __init__(self, hesaplar, admin, sahip):
        self.hesaplar = {no: dict(h) for no, h in hesaplar.items()}
        self.admin = admin
        self.sahip = sahip
        self.toplam = {}
        self.silinen = set()
        self.yeni = set()
        self.gecmis = []

    def uygula(self, komut, p):
        if komut in ("create", "delete", "disable", "changeplan") and not self.admin:
            return False
        no = p["no"]
        sahip = p["sahip"] if self.admin else self.sahip
        if not no_gecerli(no) or not isim_gecerli(sahip):
            return False
        tutar = 0
        if "tutar" in p:
            tutar = para_oku(p["tutar"])
            if tutar is None:
                return False
        if komut == "create":
            if no in self.hesaplar or no in self.silinen or tutar > 9999999:
                return False
            self.hesaplar[no] = {"sahip": sahip, "durum": "A", "bakiye": tutar, "plan": "SP", "sayac": 1}
            self.yeni.add(no)
            self.gecmis.append(f"create,{no},,{sahip},{para_yaz(tutar)},")
            return True
        h = self.hesaplar.get(no)
        if h is None or h["sahip"] != sahip or no in self.yeni:
            return False
        if komut == "delete":
            del self.hesaplar[no]
            self.silinen.add(no)
            self.gecmis.append(f"delete,{no},,,,")
            return True
        if h["durum"] != "A":
            return False
        if komut == "disable":
            h["durum"] = "D"
        elif komut == "changeplan":
            if h["plan"] == "NP":
                return False
            h["plan"] = "NP"
        else:
            return self.para_islemi(komut, p, no, h, tutar)
        h["sayac"] += 1
        self.gecmis.append(f"{komut},{no},,,,")
        return True

    def para_islemi(self, komut, p, no, h, tutar):
        if tutar == 0:
            return False
        hedef_no = p.get("hedef", "")
        kurum = p.get("kurum", "")
        hedef = None
        if komut == "transfer":
            hedef = self.hesaplar.get(hedef_no)
            if hedef is None or hedef is h or hedef["durum"] != "A" or hedef_no in self.yeni:
                return False
        if komut == "paybill" and kurum not in ("EC", "CQ", "FI"):
            return False
        anahtar = (komut, kurum)
        toplam = self.toplam.get(anahtar, 0) + tutar
        if not self.admin and komut in LIMITLER and toplam > LIMITLER[komut]:
            return False
        ucret = 5 if h["plan"] == "SP" else 10
        yeni = h["bakiye"] + (tutar if komut == "deposit" else -tutar) - ucret
        if not 0 <= yeni <= 9999999:
            return False
        if hedef is not None:
            if hedef["bakiye"] + tutar > 9999999:
                return False
            hedef["bakiye"] += tutar
            hedef["sayac"] += 1
        h["bakiye"] = yeni
        h["sayac"] += 1
        self.toplam[anahtar] = toplam
        self.gecmis.append(f"{komut},{no},{hedef_no},,{para_yaz(tutar)},{kurum}")
        return True


def hesap_metni(hesaplar):
    return "".join(
        f"{no},{h['sahip']},{h['durum']},{para_yaz(h['bakiye'])},{h['plan']},{h['sayac']}\n"
        for no, h in sorted(hesaplar.items()))


def senaryo_uret(r):
    isimler = ["Ahmet", "Mehmet", "Ayse"]
    numaralar = [f"{i:05d}" for i in range(1, 9)]
    hesaplar = {}
    for no in r.sample(numaralar, 6):
        hesaplar[no] = {
            "sahip": r.choice(isimler), "durum": r.choice("AAAAD"),
            "bakiye": r.choice([0, 5, 50005, 9999990, r.randint(0, 500000)]),
            "plan": r.choice(["SP", "NP"]), "sayac": r.randint(0, 9)}
    ilk = hesaplar[sorted(hesaplar)[0]]
    ilk["durum"] = "A"
    admin = r.random() < 0.5
    sahip = ilk["sahip"]
    model = Model(hesaplar, admin, sahip)
    girdi = ["login", "admin"] if admin else ["login", "standard", sahip]
    beklenen = ["OK"]
    komutlar = ["withdrawal", "transfer", "paybill", "deposit"] * 3 + ["create", "delete", "disable", "changeplan"]
    for _ in range(r.randint(5, 30)):
        komut = r.choice(komutlar)
        no = r.choice(numaralar + ["12X45", "", "00000", "123456"]) if r.random() < 0.3 else r.choice(sorted(hesaplar))
        gercek_sahip = model.hesaplar.get(no, {}).get("sahip", "Can")
        p = {"no": no, "sahip": gercek_sahip if r.random() < 0.85 else r.choice(isimler + ["", "a,b", "x" * 21])}
        if komut == "transfer":
            p["hedef"] = r.choice(numaralar)
        if komut == "paybill":
            p["kurum"] = r.choice(["EC", "CQ", "FI", "EC", "XX"])
        if komut in ("withdrawal", "transfer", "paybill", "deposit", "create"):
            p["tutar"] = r.choice(["0", "0.01", "0.05", "500", "1000.00", "2000", "abc", "1.234", "-1",
                                   para_yaz(r.randint(1, 60000)), para_yaz(r.randint(1, 60000)), "99999.99"])
        girdi.append(komut)
        if admin or komut in ("withdrawal", "transfer", "paybill", "deposit"):
            girdi.append(p["no"])
            if admin:
                girdi.append(p["sahip"])
            girdi += [p[a] for a in ("hedef", "kurum", "tutar") if a in p]
        beklenen.append("OK" if model.uygula(komut, p) else "HATA")
    girdi.append("logout")
    beklenen.append("OK")
    return hesap_metni(hesaplar), girdi, beklenen, hesap_metni(model.hesaplar), "".join(g + "\n" for g in model.gecmis)


def cop_uret(r):
    satirlar = []
    for _ in range(r.randint(1, 40)):
        satirlar.append(bytes(r.randrange(256) for _ in range(r.choice([0, 3, 20, 300]))))
        satirlar.append(r.choice([b"withdrawal", b"transfer", b"create", b"login", b"00001", b"Ahmet", b"5"]))
    return (b"login\nadmin\n" + b"\n".join(satirlar)).replace(b"\x1a", b"\x1b")
