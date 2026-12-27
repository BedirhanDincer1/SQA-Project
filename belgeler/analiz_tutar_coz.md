# `tutar_coz` analizi: basic block, yol, döngü

Sorumlu: Bedo. Kaynak: `src/dogrulama.c`. Blok izleri `python testler/iz.py` ile üretilir ve `sonuclar/iz.txt` dosyasına yazılır.

## Fonksiyon ne yapıyor

`"200.5"` metnini 20050 kuruşa çevirir. Önce noktaya kadar olan rakamları, sonra en fazla iki ondalık haneyi okur.

## Kontrol akış grafiği

![tutar_coz akış diyagramı](cfg_tutar_coz.png)

Bileşik `hane < 2 && rakam` koşulu tek düğümde gösterildi. Bütün `return` düğümleri tek bir "Son" düğümüne bağlı sayıldı.

## Basic block kapsamı

| Blok | İçerik | Örnek test |
|---|---|---|
| B1 | Değişkenler sıfırlanır | TC-D30 |
| B2 | Karakter rakam mı? | TC-D30 |
| B3 | Rakam liraya eklenir, tavan kontrolü | TC-D30 |
| B4 | Lira tavanda sabitlenir | TC-D42 |
| B5 | Sonraki karakter | TC-D30 |
| B6 | Hiç rakam okunmadı mı? | TC-D30 |
| B7 | Hata: rakam yok | TC-D35 |
| B8 | Nokta var mı? | TC-D30 |
| B9 | Nokta atlanır | TC-D31 |
| B10 | Ondalık hane var mı? | TC-D31 |
| B11 | Hane eklenir | TC-D31 |
| B12 | Hiç hane yok mu? | TC-D31 |
| B13 | Hata: `200.` | TC-D34 |
| B14 | Tek hane mi? | TC-D31 |
| B15 | Kesir 10 ile çarpılır | TC-D31 |
| B16 | Fazladan karakter var mı? | TC-D30 |
| B17 | Hata: fazladan karakter | TC-D33 |
| B18 | Sonuç yazılır | TC-D30 |

Sonuç: **18 / 18 blok**, 26 / 26 kenar çalıştı.

## Yol kapsamı

26 kenar, 19 düğüm: V(G) = 26 − 19 + 2 = **9** bağımsız yol.

| Yol | Test | Girdi | İz |
|---|---|---|---|
| 1 | TC-D35 | `.50` | B1 B2 B6 B7 |
| 2 | TC-D38 | `5,00` | 1 rakam, B8, B16, B17 |
| 3 | TC-D45 | `10` | 2 rakam, B8, B16, B18 |
| 4 | TC-D30 | `200` | 3 rakam, B8, B16, B18 |
| 5 | TC-D34 | `200.` | B9, B10, B12, B13 |
| 6 | TC-D40 | `0.00` | B10 – B11 iki kez, B14, B16, B18 |
| 7 | TC-D31 | `200.5` | B10 – B11 bir kez, B14, B15, B16, B18 |
| 8 | TC-D42 | 26 haneli sayı | B4 defalarca, B8, B16, B18 |
| 9 | **Gidilemez** | – | Aşağıda |

**Neden 9. yol gidilemez?** `hane`, B11 bloğunun kaç kez çalıştığını sayar. B13 yalnızca B11 hiç çalışmadıysa, B15 yalnızca bir kez çalıştıysa seçilir; B14'ten doğrudan B16'ya yalnızca iki kez çalıştıysa geçilir. Yani B11 tekrar sayısı ile sonraki dal birbirine bağlıdır. Grafik bunları ayrı seçimler sayar, kod buna izin vermez. Örneğin "B11 hiç çalışmasın ama B15 çalışsın" yolu imkansızdır. Bu bağ bağımsız yol sayısını bir azaltır.

Gidilebilir **8 / 8** bağımsız yol test edildi. Testlerin kenar vektörlerinin rankı 8'dir.

## Döngü kapsamı

| Tekrar | Döngü 1: lira rakamları (B2 – B5) | Döngü 2: ondalık haneler (B10 – B11) |
|---|---|---|
| 0 | TC-D36 `abc` | TC-D34 `200.` |
| 1 | TC-D38 `5,00` | TC-D31 `200.5` |
| 2 | TC-D45 `10` | TC-D32 `200.05` |
| Çok | TC-D30 (3), TC-D42 (26) | **İmkansız** |

Döngü 2'de `hane < 2` koşulu üçüncü tekrarı engeller. TC-D33 (`200.055`) bunu gösterir: iki tekrar olur, üçüncü rakam B17'de hata verir.
