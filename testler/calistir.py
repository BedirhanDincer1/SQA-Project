import csv
import random
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import rastgele
from cikti import cikti_kapsami_yaz
from kurallar import KURALLAR
from senaryolar import SENARYOLAR

KOK = Path(__file__).resolve().parent.parent
HESAP_BASLIGI = "account_id,owner,status,balance,plan,transaction_count\n"
GECMIS_BASLIGI = "command,account_id,target_id,owner,amount,company\n"
ESKI_GECMIS = "onceki oturumun gecmisi\n"
BAYRAKLAR = ["-std=c99", "-Wall", "-Wextra", "-Wpedantic"]
MODULLER = ["dogrulama", "dosya", "oturum", "hesap", "islem"]
SURE_SINIRI = 20
SEVIYE = {"dogrulama": "Birim", "oturum": "Birim", "dosya": "Entegrasyon",
          "hesap": "Entegrasyon", "islem": "Entegrasyon", "hata": "Entegrasyon"}


def derle(kaynaklar, hedef, klasor, bayraklar):
    komut = ["gcc", *BAYRAKLAR, *bayraklar, *[str(k) for k in kaynaklar], "-o", str(hedef)]
    sonuc = subprocess.run(komut, cwd=klasor, capture_output=True, text=True)
    if sonuc.returncode != 0:
        raise RuntimeError("Derleme hatasi:\n" + sonuc.stderr)
    if sonuc.stderr:
        print(sonuc.stderr)


def oturum_calistir(program, girdi, baslangic, kayit_engelli=False):
    with tempfile.TemporaryDirectory() as gecici:
        klasor = Path(gecici)
        hesap = klasor / "accounts.csv"
        gecmis = klasor / "transactions.csv"
        if baslangic is not None:
            hesap.write_bytes((HESAP_BASLIGI + baslangic).encode())
        gecmis.write_bytes(ESKI_GECMIS.encode())
        if kayit_engelli:
            (klasor / "accounts.csv.tmp").mkdir()
        sonuc = subprocess.run([str(program)], input=girdi, cwd=klasor,
                               capture_output=True, timeout=SURE_SINIRI)
        return {
            "konsol": sonuc.stdout.decode("utf-8", "replace").replace("\r\n", "\n"),
            "kod": sonuc.returncode,
            "hesaplar": hesap.read_bytes().decode() if hesap.exists() else None,
            "gecmis": gecmis.read_bytes().decode(),
        }


def sonuclari_ayikla(konsol):
    return [kod or "OK" for kod in re.findall(r"(?:OK:|HATA \[(\w+)\]:)", konsol)]


def onkosul_metni(s):
    if s["baslangic"] is None:
        return "accounts.csv yok"
    metin = "accounts.csv: " + " ; ".join(s["baslangic"].splitlines())
    return metin + (" ; gecici dosya olusturulamaz" if s["kayit_engelli"] else "")


def girdi_yap(satirlar):
    return "".join(s + "\n" for s in satirlar).encode()


def test_kaynaklari(kaynak, modul):
    return [kaynak / f"{m}.c" for m in MODULLER if modul != "hata" or m != "dosya"]


def birim_testleri(kaynak, derleme, bayraklar):
    kayitlar = []
    for modul in SEVIYE:
        c_dosyalari = test_kaynaklari(kaynak, modul)
        klasor = derleme / f"test_{modul}"
        klasor.mkdir(parents=True, exist_ok=True)
        program = klasor / f"test_{modul}.exe"
        derle([*c_dosyalari, kaynak.parent / "testler" / f"test_{modul}.c"], program, klasor, bayraklar)
        cikti = subprocess.run([str(program)], cwd=klasor, capture_output=True, text=True, timeout=SURE_SINIRI)
        for satir in cikti.stdout.splitlines():
            id, gereksinim, teknik, amac, onkosul, girdi, beklenen, gercek, sonuc = satir.split("\t")
            kayitlar.append([id, SEVIYE[modul], gereksinim, teknik, amac, onkosul, girdi, beklenen, gercek, sonuc])
        if cikti.returncode not in (0, 1) or not cikti.stdout:
            kayitlar.append([f"TC-COKME-{modul}", SEVIYE[modul], "GR-06", "Saglamlik", "Test programi coktu",
                             "Yok", f"test_{modul}", "0", str(cikti.returncode), "KALDI"])
    return kayitlar


def dosya_farki(beklenen, gercek):
    for ad, b, g in (("accounts.csv", beklenen[2], gercek[2]), ("transactions.csv", beklenen[3], gercek[3])):
        if b != g:
            farkli = sorted(set((g or "").splitlines()) - set((b or "").splitlines()))
            return f" ({ad} farkli: {farkli[0] if farkli else 'eksik satir'})"
    return ""


def sistem_testleri(program, log_klasoru):
    kayitlar = []
    for s in SENARYOLAR:
        girdi = girdi_yap(s["girdi"])
        g = oturum_calistir(program, girdi, s["baslangic"], s["kayit_engelli"])
        ilk_hesaplar = None if s["baslangic"] is None else HESAP_BASLIGI + s["baslangic"]
        if s["dosyalar_degismez"]:
            beklenen = [s["sonuclar"], s["cikis_kodu"], ilk_hesaplar, ESKI_GECMIS]
        else:
            beklenen = [s["sonuclar"], s["cikis_kodu"], HESAP_BASLIGI + s["hesaplar"],
                        GECMIS_BASLIGI + s["islemler"]]
        gercek = [sonuclari_ayikla(g["konsol"]), g["kod"], g["hesaplar"], g["gecmis"]]
        if s["id"] == "TC-S01":
            beklenen.append((KOK / "ornek" / "beklenen_konsol.txt").read_bytes().decode().replace("\r\n", "\n"))
            gercek.append(g["konsol"])
        gecti = beklenen == gercek
        kayitlar.append([s["id"], "Sistem", s["gereksinim"], s["teknik"], s["amac"],
                         onkosul_metni(s), " > ".join(x[:40] for x in s["girdi"]),
                         " / ".join(beklenen[0]), " / ".join(gercek[0]) + dosya_farki(beklenen, gercek),
                         "GECTI" if gecti else "KALDI"])
        if log_klasoru:
            klasor = log_klasoru / s["id"]
            klasor.mkdir(parents=True)
            (klasor / "girdi.txt").write_bytes(girdi)
            (klasor / "konsol.txt").write_bytes(g["konsol"].encode())
            (klasor / "accounts.csv").write_bytes((g["hesaplar"] or "").encode())
            (klasor / "transactions.csv").write_bytes(g["gecmis"].encode())
            if not gecti:
                (klasor / "fark.txt").write_text(f"BEKLENEN\n{beklenen}\n\nGERCEK\n{gercek}\n", encoding="utf-8")
    return kayitlar


def rastgele_testler(program):
    r = random.Random(rastgele.TOHUM)
    kalan = []
    komut_sayisi = 0
    for i in range(rastgele.SENARYO_SAYISI):
        ilk, girdi, beklenen, hesaplar, gecmis = rastgele.senaryo_uret(r)
        g = oturum_calistir(program, girdi_yap(girdi), ilk)
        gercek = ["OK" if x == "OK" else "HATA" for x in sonuclari_ayikla(g["konsol"])]
        komut_sayisi += len(beklenen)
        if (gercek, g["kod"], g["hesaplar"], g["gecmis"]) != (
                beklenen, 0, HESAP_BASLIGI + hesaplar, GECMIS_BASLIGI + gecmis):
            kalan.append(i)
    cop_kalan = []
    ilk = "00001,Ahmet,A,1500.00,SP,0\n"
    for i in range(rastgele.COP_SAYISI):
        g = oturum_calistir(program, rastgele.cop_uret(r), ilk)
        if (g["kod"], g["hesaplar"], g["gecmis"]) != (1, HESAP_BASLIGI + ilk, ESKI_GECMIS):
            cop_kalan.append(i)
    return [
        ["TC-R01", "Sistem", "GR-06,GR-03,GR-04,GR-05,FS-02,FS-03", "Rastgele",
         f"{rastgele.SENARYO_SAYISI} oturum {komut_sayisi} komut bagimsiz Python modeliyle karsilastirilir (tohum {rastgele.TOHUM})",
         "Her oturum icin rastgele 6 hesap", "rastgele.senaryo_uret", "kalan=[]", f"kalan={kalan}", "KALDI" if kalan else "GECTI"],
        ["TC-R02", "Sistem", "GR-06,FR-10", "Shotgun",
         f"{rastgele.COP_SAYISI} rastgele bayt girdisi cokme yapmaz ve dosyalari degistirmez (tohum {rastgele.TOHUM})",
         "accounts.csv: Ahmet 1500.00 TL", "rastgele.cop_uret", "kalan=[]", f"kalan={cop_kalan}", "KALDI" if cop_kalan else "GECTI"],
    ]


def tum_testler(kaynak, derleme, bayraklar=(), log_klasoru=None):
    derleme.mkdir(parents=True, exist_ok=True)
    kayitlar = birim_testleri(kaynak, derleme, list(bayraklar))
    program = derleme / "banka.exe"
    derle(sorted(kaynak.glob("*.c")), program, derleme, list(bayraklar))
    kayitlar += sistem_testleri(program, log_klasoru)
    kayitlar += rastgele_testler(program)
    return kayitlar


def izlenebilirlik_yaz(kayitlar, yol):
    sonuclar = {k[0]: k[-1] for k in kayitlar}
    bos = []
    with open(yol, "w", newline="", encoding="utf-8") as dosya:
        yazici = csv.writer(dosya)
        yazici.writerow(["kural", "aciklama", "test_idleri", "gecen", "kalan"])
        for kural, aciklama, metin in KURALLAR:
            idler = ["TC-" + i for i in metin.split()]
            bilinmeyen = [i for i in idler if i not in sonuclar]
            if bilinmeyen:
                raise RuntimeError(f"{kural}: olmayan test {bilinmeyen}")
            gecen = sum(sonuclar[i] == "GECTI" for i in idler)
            yazici.writerow([kural, aciklama, " ".join(idler), gecen, len(idler) - gecen])
            if not idler:
                bos.append(f"{kural} ({aciklama})")
    return bos


def main():
    sonuc_klasoru = KOK / "sonuclar"
    shutil.rmtree(sonuc_klasoru / "oturumlar", ignore_errors=True)
    sonuc_klasoru.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory() as gecici:
        kayitlar = tum_testler(KOK / "src", Path(gecici) / "derleme", log_klasoru=sonuc_klasoru / "oturumlar")
    idler = [k[0] for k in kayitlar]
    tekrar = sorted({i for i in idler if idler.count(i) > 1})
    if tekrar:
        print("Tekrarlanan test numaralari:", tekrar)
        return 1
    with open(sonuc_klasoru / "test_sonuclari.csv", "w", newline="", encoding="utf-8") as dosya:
        yazici = csv.writer(dosya)
        yazici.writerow(["id", "seviye", "gereksinim", "teknik", "amac", "onkosul", "girdi", "beklenen", "gercek", "sonuc"])
        yazici.writerows(kayitlar)
    bos = izlenebilirlik_yaz(kayitlar, sonuc_klasoru / "izlenebilirlik.csv")
    cikti = cikti_kapsami_yaz(KOK / "src", sonuc_klasoru / "oturumlar", sonuc_klasoru / "cikti_kapsami.csv")
    kalan = [k for k in kayitlar if k[-1] != "GECTI"]
    for k in kayitlar:
        if "-a" in sys.argv or k in kalan:
            print(f"{k[-1]}  {k[0]:8} {k[4]}  beklenen={k[7]}  gercek={k[8]}")
    print(f"Toplam: {len(kayitlar)}  Gecen: {len(kayitlar) - len(kalan)}  Kalan: {len(kalan)}")
    print(f"Kural kapsami: {len(KURALLAR) - len(bos)}/{len(KURALLAR)}  Testi olmayan: {', '.join(bos) or 'yok'}")
    print(f"Cikti kapsami: {cikti[0]}/{cikti[1]}")
    return 1 if kalan else 0


if __name__ == "__main__":
    sys.exit(main())
