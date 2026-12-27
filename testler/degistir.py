import shutil
import tempfile
from pathlib import Path

from calistir import KOK, tum_testler


def degistirip_calistir(degisiklikler):
    with tempfile.TemporaryDirectory() as gecici:
        klasor = Path(gecici)
        shutil.copytree(KOK / "src", klasor / "src")
        shutil.copytree(KOK / "testler", klasor / "testler", ignore=shutil.ignore_patterns("__pycache__"))
        for dosya, eski, yeni in degisiklikler:
            hedef = klasor / "src" / dosya
            metin = hedef.read_text(encoding="utf-8")
            if metin.count(eski) != 1:
                raise RuntimeError(f"{dosya}: degisecek metin {metin.count(eski)} kez bulundu")
            hedef.write_text(metin.replace(eski, yeni), encoding="utf-8")
        return [k for k in tum_testler(klasor / "src", klasor / "derleme", ["-w"]) if k[-1] != "GECTI"]
