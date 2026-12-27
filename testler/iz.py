import subprocess
import tempfile
from pathlib import Path

from calistir import KOK, SURE_SINIRI, derle, test_kaynaklari

BASLIK = '''#include <stdio.h>
static int iz(const char *blok) { printf("@%s\\n", blok); return 1; }
static int kosul(const char *ad, int deger) { printf("@%s=%d\\n", ad, deger != 0); return deger; }
'''

HEDEFLER = [
    ("tutar_coz", "dogrulama", ["dogrulama"], [
        ("    long kesir = 0;\n", '    long kesir = 0;\n    iz("B1");\n'),
        ("while (rakam_mi(metin[i])) {\n        lira", 'while (iz("B2") && rakam_mi(metin[i])) {\n        iz("B3");\n        lira'),
        ("            lira = LIRA_TAVANI;", '            iz("B4");\n            lira = LIRA_TAVANI;'),
        ("        i++;\n    }\n    if (i == 0) {\n", '        iz("B5");\n        i++;\n    }\n    iz("B6");\n    if (i == 0) {\n        iz("B7");\n'),
        ("    if (metin[i] == '.') {\n", '    iz("B8");\n    if (metin[i] == \'.\') {\n        iz("B9");\n'),
        ("while (hane < 2 && rakam_mi(metin[i])) {\n", 'while (iz("B10") && hane < 2 && rakam_mi(metin[i])) {\n            iz("B11");\n'),
        ("        if (hane == 0) {\n", '        iz("B12");\n        if (hane == 0) {\n            iz("B13");\n'),
        ("        if (hane == 1) {\n", '        iz("B14");\n        if (hane == 1) {\n            iz("B15");\n'),
        ("    if (metin[i] != '\\0') {\n", '    iz("B16");\n    if (metin[i] != \'\\0\') {\n        iz("B17");\n'),
        ("    *kurus =", '    iz("B18");\n    *kurus ='),
    ]),
    ("transfer_yap", "islem", ["islem", "hata"], [
        ("    if (tutar <= 0) {\n", '    iz("B1");\n    if (tutar <= 0) {\n        iz("B2");\n'),
        ("    if (kaynak_no == hedef_no) {\n", '    iz("B3");\n    if (kaynak_no == hedef_no) {\n        iz("B4");\n'),
        ("    hata = aktif_hesaba_eris(s, kaynak_no, sahip, &kaynak);\n    if (hata != TAMAM) {\n",
         '    iz("B5");\n    hata = aktif_hesaba_eris(s, kaynak_no, sahip, &kaynak);\n    if (hata != TAMAM) {\n        iz("B6");\n'),
        ("    hedef = hesap_bul(s, hedef_no);\n    if (hedef == NULL) {\n",
         '    iz("B7");\n    hedef = hesap_bul(s, hedef_no);\n    if (hedef == NULL) {\n        iz("B8");\n'),
        ("    if (hedef->yeni) {\n", '    iz("B9");\n    if (hedef->yeni) {\n        iz("B10");\n'),
        ("    if (hedef->durum != DURUM_AKTIF) {\n", '    iz("B11");\n    if (hedef->durum != DURUM_AKTIF) {\n        iz("B12");\n'),
        ("    if (hedef->islem_sayisi >= SAYAC_UST_SINIR) {\n",
         '    iz("B13");\n    if (hedef->islem_sayisi >= SAYAC_UST_SINIR) {\n        iz("B14");\n'),
        ("    hata = limit_kontrol(&s->oturum, KOMUT_TRANSFER, 0, tutar);\n    if (hata != TAMAM) {\n",
         '    iz("B15");\n    hata = limit_kontrol(&s->oturum, KOMUT_TRANSFER, 0, tutar);\n    if (hata != TAMAM) {\n        iz("B16");\n'),
        ("    kaynak_bakiye = kaynak->bakiye - tutar", '    iz("B17");\n    kaynak_bakiye = kaynak->bakiye - tutar'),
        ("    if (kaynak_bakiye < 0) {\n", '    if (kaynak_bakiye < 0) {\n        iz("B18");\n'),
        ("    if (hedef_bakiye > BAKIYE_UST_SINIR) {\n", '    iz("B19");\n    if (hedef_bakiye > BAKIYE_UST_SINIR) {\n        iz("B20");\n'),
        ("    if (!gecmis_yer_ac(&s->gecmis)) {\n", '    iz("B21");\n    if (!gecmis_yer_ac(&s->gecmis)) {\n        iz("B22");\n'),
        ("    kaynak->bakiye = kaynak_bakiye;\n", '    iz("B23");\n    kaynak->bakiye = kaynak_bakiye;\n'),
    ]),
    ("komut_izni_kontrol", "oturum", ["oturum"], [
        ("if (!oturum->acik && komut != KOMUT_LOGIN)",
         'if (kosul("K1.A", !oturum->acik) && kosul("K1.B", komut != KOMUT_LOGIN))'),
        ("if (oturum->acik && komut == KOMUT_LOGIN)",
         'if (kosul("K2.A", oturum->acik) && kosul("K2.B", komut == KOMUT_LOGIN))'),
        ("if (!oturum->admin && komut >= KOMUT_CREATE)",
         'if (kosul("K3.A", !oturum->admin) && kosul("K3.B", komut >= KOMUT_CREATE))'),
    ]),
]


def izle(fonksiyon, modul, test, degisiklikler):
    with tempfile.TemporaryDirectory() as gecici:
        klasor = Path(gecici)
        (klasor / "src").mkdir()
        (klasor / "testler").mkdir()
        for yol in (KOK / "src").iterdir():
            (klasor / "src" / yol.name).write_text(yol.read_text(encoding="utf-8"), encoding="utf-8")
        for ad in ("test_araci.h", f"test_{test}.c"):
            (klasor / "testler" / ad).write_text((KOK / "testler" / ad).read_text(encoding="utf-8"), encoding="utf-8")
        hedef = klasor / "src" / f"{modul}.c"
        metin = hedef.read_text(encoding="utf-8")
        bas = metin.index(f"Hata {fonksiyon}(")
        son = metin.index("\n}\n", bas)
        govde = metin[bas:son]
        for eski, yeni in degisiklikler:
            if govde.count(eski) != 1:
                raise RuntimeError(f"{fonksiyon}: {eski!r} {govde.count(eski)} kez bulundu")
            govde = govde.replace(eski, yeni)
        hedef.write_text(BASLIK + metin[:bas] + govde + metin[son:], encoding="utf-8")
        program = klasor / "iz.exe"
        derle([*test_kaynaklari(klasor / "src", test), klasor / "testler" / f"test_{test}.c"],
              program, klasor, ["-w"])
        cikti = subprocess.run([str(program)], cwd=klasor, capture_output=True, text=True, timeout=SURE_SINIRI).stdout
    izler = {}
    adimlar = []
    for satir in cikti.splitlines():
        if satir.startswith("@"):
            adimlar.append(satir[1:])
        elif satir.startswith("TC-"):
            if adimlar:
                izler[satir.split("\t")[0]] = adimlar
            adimlar = []
    return izler


def main():
    satirlar = []
    for fonksiyon, modul, testler, degisiklikler in HEDEFLER:
        izler = {}
        for test in testler:
            izler.update(izle(fonksiyon, modul, test, degisiklikler))
        gorulen = {a for adimlar in izler.values() for a in adimlar}
        satirlar += [f"{fonksiyon}: {len(izler)} test, {len(gorulen)} farkli blok veya kosul sonucu"]
        satirlar += [f"  {id}  {' '.join(adimlar)}" for id, adimlar in izler.items()]
        satirlar.append("")
    metin = "\n".join(satirlar)
    (KOK / "sonuclar").mkdir(exist_ok=True)
    (KOK / "sonuclar" / "iz.txt").write_text(metin, encoding="utf-8")
    print(metin)


if __name__ == "__main__":
    main()
