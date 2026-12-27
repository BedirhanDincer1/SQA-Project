import sys
import tempfile
from pathlib import Path

from calistir import KOK, tum_testler
from degistir import degistirip_calistir

SONRADAN_EKLENEN = {"TC-" + i for i in (
    "D26 D27 D45 D60 D61 D62 D63 D64 D65 D66 D67 F24 F25 F50 F51 F52 F53 F54 F55 F56 F57 F58 F59 F60 F61 F62 F63 F64 F65 F66 F67 O31 O32 I25 I26 "
    "H30 H31 H32 H33 H34 H35 H36 H37 H38 H39 I09 I50 I51 I52 I53 I54 I55 I56 I57 I60 I61 I62 I63 "
    "X08 X09 T03 C04").split()}

MUTANTLAR = [
    ("M01", "Bedirhan", "Deger", "dosya.c", "uzunluk > 9", "uzunluk > 8"),
    ("M02", "Bedirhan", "Karar", "dosya.c", "uzunluk < 4", "uzunluk <= 4"),
    ("M03", "Bedirhan", "Ifade", "dogrulama.c", "            kesir = kesir * 10;\n", "            ;\n"),
    ("M04", "Yusuf", "Deger", "ortak.h", "CEKIM_LIMITI 50000L", "CEKIM_LIMITI 50001L"),
    ("M05", "Yusuf", "Karar", "oturum.c", "toplam + tutar > limit", "toplam + tutar >= limit"),
    ("M06", "Yusuf", "Ifade", "hesap.c", "    h->durum = DURUM_PASIF;\n    h->islem_sayisi++;\n",
     "    h->durum = DURUM_PASIF;\n"),
    ("M07", "Kerem", "Deger", "ortak.h", "UCRET_NP 10L", "UCRET_NP 11L"),
    ("M08", "Kerem", "Karar", "islem.c", "hedef_bakiye > BAKIYE_UST_SINIR", "hedef_bakiye >= BAKIYE_UST_SINIR"),
    ("M09", "Kerem", "Ifade", "islem.c", "    kaynak->bakiye = kaynak_bakiye;\n", ""),
    ("M10", "Bedirhan", "Karar", "dogrulama.c", "lira > LIRA_TAVANI", "lira >= LIRA_TAVANI"),
]

ESDEGER = {
    "M10": "lira tavana esitken govde yine lira = LIRA_TAVANI atar; deger degismez, bu yuzden davranis aynidir.",
}


def skor(olduren_testler):
    gecerli = [m[0] for m in MUTANTLAR if m[0] not in ESDEGER]
    olen = [id for id in gecerli if olduren_testler[id]]
    return f"{len(olen)} / ({len(MUTANTLAR)} - {len(ESDEGER)}) = %{100 * len(olen) / len(gecerli):.1f}"


def main():
    with tempfile.TemporaryDirectory() as gecici:
        temel = tum_testler(KOK / "src", Path(gecici) / "derleme")
    if any(k[-1] != "GECTI" for k in temel):
        print("Orijinal programda kalan test var, mutasyon baslatilmadi.")
        return 1
    rapor = [f"Orijinal program: {len(temel)} testin tamami gecti", ""]
    ilk, son = {}, {}
    for m in MUTANTLAR:
        kalanlar = degistirip_calistir([m[3:]])
        son[m[0]] = [k[0] for k in kalanlar]
        ilk[m[0]] = [k for k in son[m[0]] if k not in SONRADAN_EKLENEN]
        rapor.append(f"{m[0]}  {m[1]:6} {m[2]:6} {m[3]:12} {m[4].strip()!r} -> {m[5].strip()!r}")
        if m[0] in ESDEGER:
            rapor.append(f"     ESDEGER: {ESDEGER[m[0]]}")
        rapor.append(f"     ilk paket: {'OLDU' if ilk[m[0]] else 'YASADI'}   son paket: {'OLDU' if son[m[0]] else 'YASADI'}")
        for k in kalanlar[:3]:
            rapor.append(f"     {k[0]}: beklenen={k[7]}  gercek={k[8]}")
        rapor.append("")
    rapor += [f"Ilk skor: {skor(ilk)}", f"Son skor: {skor(son)}"]
    metin = "\n".join(rapor) + "\n"
    (KOK / "sonuclar").mkdir(exist_ok=True)
    (KOK / "sonuclar" / "mutasyon.txt").write_text(metin, encoding="utf-8")
    print(metin)
    return 0


if __name__ == "__main__":
    sys.exit(main())
