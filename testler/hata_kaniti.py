import sys

from calistir import KOK
from degistir import degistirip_calistir

HATALAR = [
    ("H-01", "Sayac 999999999 degerini gecince program kendi dosyasini okuyamiyordu", [
        ("hesap.c", "if ((*sonuc)->islem_sayisi >= SAYAC_UST_SINIR)", "if (0)"),
        ("islem.c", "if (hedef->islem_sayisi >= SAYAC_UST_SINIR)", "if (0)"),
    ]),
    ("H-02", "Bazi gecersiz UTF-8 dizileri isim olarak kabul ediliyordu", [
        ("dogrulama.c", "if (!ikinci_bayt_gecerli((unsigned char)metin[i], (unsigned char)metin[i + 1]))", "if (0)"),
    ]),
    ("H-03", "Kayit yarida kalirsa eski dosyalar geri gelmiyordu", [
        ("dosya.c", "    if (!yedekle(asil, yedek)) {\n        return 0;\n    }\n", "    remove(asil);\n"),
        ("dosya.c", "        yedegi_geri_al(yedek, asil);\n        return 0;\n", "        return 0;\n"),
        ("dosya.c", "            yedegi_geri_al(yedek_gecmis, gecmis_yolu);\n", ""),
    ]),
    ("H-04", "Yedek alinamadigi halde kayda devam ediliyordu", [
        ("dosya.c", "    if (!yedekle(asil, yedek)) {\n        return 0;\n    }\n", "    yedekle(asil, yedek);\n"),
        ("dosya.c", "    if (remove(yedek) != 0 && errno != ENOENT) {\n        return 0;\n    }\n", "    remove(yedek);\n"),
    ]),
]


def main():
    satirlar = []
    basarili = True
    for id, aciklama, degisiklikler in HATALAR:
        kalanlar = degistirip_calistir(degisiklikler)
        basarili = basarili and bool(kalanlar)
        satirlar += [f"{id}  {aciklama}", "  Duzeltme geri alininca kalan testler:"]
        satirlar += [f"    {k[0]}  {k[4]}  beklenen={k[7]}  gercek={k[8]}" for k in kalanlar]
        satirlar.append("")
    satirlar.append("Sonuc: her hata en az bir testle yakalaniyor" if basarili else "Sonuc: YAKALANMAYAN HATA VAR")
    metin = "\n".join(satirlar) + "\n"
    (KOK / "sonuclar").mkdir(exist_ok=True)
    (KOK / "sonuclar" / "hata_kaniti.txt").write_text(metin, encoding="utf-8")
    print(metin)
    return 0 if basarili else 1


if __name__ == "__main__":
    sys.exit(main())
