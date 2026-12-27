import difflib
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from calistir import KOK

KOD_DEGISIKLIGI = [("src/ortak.h", "CEKIM_LIMITI 50000L", "CEKIM_LIMITI 60000L")]

TEST_DEGISIKLIKLERI = [
    ("testler/test_oturum.c", "cekim toplami 499.99", "cekim toplami 599.99"),
    ("testler/test_oturum.c", "KOMUT_WITHDRAWAL, 0, 29999)", "KOMUT_WITHDRAWAL, 0, 39999)"),
    ("testler/test_oturum.c", "cekim toplami 500.00", "cekim toplami 600.00"),
    ("testler/test_oturum.c", "KOMUT_WITHDRAWAL, 0, 30000)", "KOMUT_WITHDRAWAL, 0, 40000)"),
    ("testler/test_oturum.c", "cekim toplami 500.01", "cekim toplami 600.01"),
    ("testler/test_oturum.c", "KOMUT_WITHDRAWAL, 0, 30001)", "KOMUT_WITHDRAWAL, 0, 40001)"),
    ("testler/senaryolar.py", '"200.00", "withdrawal", "00001", "300.01",\n', '"200.00", "withdrawal", "00001", "400.01",\n'),
    ("testler/senaryolar.py", '"200.00", "withdrawal", "00001", "300.01"]', '"200.00", "withdrawal", "00001", "400.01"]'),
    ("testler/senaryolar.py", '"withdrawal", "00004", "300",\n', '"withdrawal", "00004", "400",\n'),
    ("testler/senaryolar.py", "00004,Ahmet,A,4699.90,NP,1", "00004,Ahmet,A,4599.90,NP,1"),
    ("testler/senaryolar.py", "withdrawal,00004,,,300.00,", "withdrawal,00004,,,400.00,"),
    ("testler/rastgele.py", '"withdrawal": 50000', '"withdrawal": 60000'),
]


def uygula(klasor, degisiklikler):
    farklar = []
    for dosya, eski, yeni in degisiklikler:
        yol = klasor / dosya
        metin = yol.read_text(encoding="utf-8")
        if metin.count(eski) != 1:
            raise RuntimeError(f"{dosya}: {eski!r} {metin.count(eski)} kez bulundu")
        sonuc = metin.replace(eski, yeni)
        yol.write_text(sonuc, encoding="utf-8")
        farklar += difflib.unified_diff(metin.splitlines(), sonuc.splitlines(), dosya, dosya, lineterm="", n=0)
    return farklar


def calistir(klasor):
    sonuc = subprocess.run([sys.executable, str(klasor / "testler" / "calistir.py")],
                           capture_output=True, text=True, encoding="utf-8", errors="replace",
                           env={**os.environ, "PYTHONIOENCODING": "utf-8"})
    return sonuc.returncode, sonuc.stdout.splitlines()


def main():
    rapor = []
    kodlar = []
    with tempfile.TemporaryDirectory() as gecici:
        klasor = Path(gecici) / "limit_600"
        for ad in ("src", "testler", "ornek"):
            shutil.copytree(KOK / ad, klasor / ad, ignore=shutil.ignore_patterns("__pycache__"))
        adimlar = [
            ("1. Baslangic: limit 500.00, mevcut testler", []),
            ("2. Gereksinim degisti: limit 600.00, eski testler", KOD_DEGISIKLIGI),
            ("3. Etkilenen testler guncellendi", TEST_DEGISIKLIKLERI),
            ("4. Limit yeniden 500.00, testler eski haline dondu",
             [(d, y, e) for d, e, y in KOD_DEGISIKLIGI + TEST_DEGISIKLIKLERI]),
        ]
        for baslik, degisiklikler in adimlar:
            farklar = uygula(klasor, degisiklikler)
            kod, cikti = calistir(klasor)
            kodlar.append(kod)
            rapor += [baslik, *["   " + f for f in farklar], *["   " + c for c in cikti], ""]
    basarili = kodlar == [0, 1, 0, 0]
    rapor.append("Sonuc: " + ("beklenen gibi, sadece limite bagli testler etkilendi" if basarili else "BEKLENMEYEN SONUC"))
    metin = "\n".join(rapor) + "\n"
    (KOK / "sonuclar").mkdir(exist_ok=True)
    (KOK / "sonuclar" / "regresyon.txt").write_text(metin, encoding="utf-8")
    print(metin)
    return 0 if basarili else 1


if __name__ == "__main__":
    sys.exit(main())
