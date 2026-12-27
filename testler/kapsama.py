import json
import subprocess
import tempfile
from collections import defaultdict
from pathlib import Path

from calistir import KOK, tum_testler


def olc(derleme):
    satirlar = defaultdict(lambda: defaultdict(int))
    dallar = defaultdict(lambda: defaultdict(int))
    for veri in derleme.rglob("*.gcda"):
        cikti = subprocess.run(["gcov", "-j", "-t", "-b", veri.name], cwd=veri.parent,
                               capture_output=True, text=True, check=True).stdout
        for metin in cikti.splitlines():
            for dosya in json.loads(metin)["files"]:
                ad = Path(dosya["file"]).name
                if ad.startswith("test_") or not ad.endswith(".c"):
                    continue
                for s in dosya["lines"]:
                    satirlar[ad][s["line_number"]] += s["count"]
                    for i, d in enumerate(s["branches"]):
                        dallar[ad][(s["line_number"], i)] += d["count"]
    return satirlar, dallar


def main():
    with tempfile.TemporaryDirectory() as gecici:
        derleme = Path(gecici) / "derleme"
        kayitlar = tum_testler(KOK / "src", derleme, ["--coverage", "-O0"])
        satirlar, dallar = olc(derleme)
    rapor = [f"Calisan test: {len(kayitlar)}", "",
             f"{'Dosya':16}{'Satir':>12}{'%':>8}{'Dal':>12}{'%':>8}"]
    toplam = [0, 0, 0, 0]
    ayrinti = []
    for ad in sorted(satirlar):
        s, d = satirlar[ad], dallar[ad]
        sayilar = [sum(v > 0 for v in s.values()), len(s), sum(v > 0 for v in d.values()), len(d)]
        toplam = [a + b for a, b in zip(toplam, sayilar)]
        rapor.append(satir_yaz(ad, sayilar))
        kaynak = (KOK / "src" / ad).read_text(encoding="utf-8").splitlines()
        for no in sorted(n for n, v in s.items() if v == 0):
            ayrinti.append(f"calismayan satir  {ad}:{no}  {kaynak[no - 1].strip()}")
        for no in sorted({n for (n, _), v in d.items() if v == 0 and s[n] > 0}):
            ayrinti.append(f"eksik dal         {ad}:{no}  {kaynak[no - 1].strip()}")
    rapor += [satir_yaz("TOPLAM", toplam), "", *ayrinti]
    metin = "\n".join(rapor) + "\n"
    (KOK / "sonuclar").mkdir(exist_ok=True)
    (KOK / "sonuclar" / "kapsama.txt").write_text(metin, encoding="utf-8")
    print(metin)


def satir_yaz(ad, n):
    return f"{ad:16}{n[0]:>7}/{n[1]:<4}{100 * n[0] / n[1]:>8.1f}{n[2]:>7}/{n[3]:<4}{100 * n[2] / n[3]:>8.1f}"


if __name__ == "__main__":
    main()
