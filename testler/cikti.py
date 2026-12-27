import csv
import re

KOMUTLAR = ["withdrawal", "transfer", "paybill", "deposit", "create", "delete", "disable", "changeplan"]


def kodlar(kaynak):
    metin = (kaynak / "main.c").read_text(encoding="utf-8")
    tablo = metin[metin.index("HATALAR[HATA_SAYISI]"):metin.index("static Sistem sistem")]
    return re.findall(r'\{"(\w+)"', tablo)[1:] + re.findall(r"HATA \[(\w+)\]", metin)


def siniflar(kaynak):
    s = [("Konsol", f"HATA [{k}]", "konsol.txt", rf"HATA \[{k}\]") for k in kodlar(kaynak)]
    s += [("Konsol", f"OK: {k}", "konsol.txt", rf"OK: {k} ") for k in KOMUTLAR + ["logout", "standard", "admin"]]
    s += [("accounts.csv", f"durum {d}", "accounts.csv", rf"(?m)^\d{{5}},[^,]*,{d},") for d in "AD"]
    s += [("accounts.csv", f"plan {p}", "accounts.csv", rf",{p},\d+") for p in ("SP", "NP")]
    s += [("transactions.csv", f"komut {k}", "transactions.csv", rf"(?m)^{k},") for k in KOMUTLAR]
    s += [("transactions.csv", f"kurum {k}", "transactions.csv", rf",{k}\n") for k in ("EC", "CQ", "FI")]
    s += [("transactions.csv", "sadece başlık", "transactions.csv", r"\Acommand,[^\n]*\n\Z")]
    return s


def cikti_kapsami_yaz(kaynak, oturumlar, yol):
    sayac = [0, 0]
    with open(yol, "w", newline="", encoding="utf-8") as dosya:
        yazici = csv.writer(dosya)
        yazici.writerow(["cikti", "sinif", "test_sayisi", "test_idleri"])
        for grup, ad, dosya_adi, desen in siniflar(kaynak):
            idler = [k.name for k in sorted(oturumlar.iterdir())
                     if re.search(desen, (k / dosya_adi).read_text(encoding="utf-8"))]
            yazici.writerow([grup, ad, len(idler), " ".join(idler)])
            sayac[0] += bool(idler)
            sayac[1] += 1
    return sayac
