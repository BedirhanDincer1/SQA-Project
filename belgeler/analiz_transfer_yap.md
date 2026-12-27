# `transfer_yap` analizi: basic block, yol, veri akışı

Sorumlu: Kerem. Kaynak: `src/islem.c`. Blok izleri `sonuclar/iz.txt` dosyasında.

## Fonksiyon ne yapıyor

Kaynak hesaptan tutar ve ücreti düşer, hedef hesaba tam tutarı ekler. Bütün kontroller bitmeden hiçbir hesap değişmez.

## Kontrol akış grafiği

![transfer_yap akış diyagramı](cfg_transfer_yap.png)

## Basic block ve yol kapsamı

34 kenar, 24 düğüm: V(G) = 34 − 24 + 2 = **12** bağımsız yol. 11 karar var, her "evet" bir hata ile bitiyor, hepsi "hayır" ise transfer yapılıyor.

| Yol | Son blok | Test | Durum |
|---|---|---|---|
| 1 | B2 `HATA_TUTAR_SIFIR` | TC-I19 | Tutar 0 |
| 2 | B4 `HATA_AYNI_HESAP` | TC-I14 | Kaynak = hedef |
| 3 | B6 `return hata` | TC-I50 | Kaynak başkasının hesabı |
| 4 | B8 `HATA_HESAP_YOK` | TC-I16 | Hedef yok |
| 5 | B10 `HATA_YENI_HESAP` | TC-I53 | Hedef bu oturumda açıldı |
| 6 | B12 `HATA_PASIF` | TC-I15 | Hedef pasif |
| 7 | B14 `HATA_SAYAC_DOLU` | TC-I57 | Hedefin işlem sayacı dolu |
| 8 | B16 `return hata` | TC-I51 | Limit aşılıyor |
| 9 | B18 `HATA_BAKIYE_YETERSIZ` | TC-I52 | 0.01 TL eksik |
| 10 | B20 `HATA_BAKIYE_UST` | TC-I17 | Hedef 100000.00 olurdu |
| 11 | B22 `HATA_BELLEK` | TC-I61 | Geçmiş dizisi büyütülemiyor |
| 12 | B23 `TAMAM` | TC-I10 | Transfer yapılır |

Sonuç: **23 / 23 blok**, 34 / 34 kenar, **12 / 12** bağımsız yol. Gidilemeyen yol yok. Fonksiyonda döngü yok.

11\. yol normal girdiyle oluşmaz. TC-I61, `test_hata.c` içindeki sahte `realloc` ile bellek hatası oluşturur.

## Veri akışı

**Def** değişkene değer verilen, **C-Use** hesapta veya `return` içinde kullanılan, **P-Use** bir koşulda kullanılan yerdir.

Seçilen değişkenler: `hata` (iki tanımı var), `kaynak_bakiye`, `hedef_bakiye`.

| Tanım | Yer |
|---|---|
| D1 | B5: `hata = aktif_hesaba_eris(...)` |
| D2 | B15: `hata = limit_kontrol(...)` |
| D3 | B17: `kaynak_bakiye = ...` |
| D4 | B17: `hedef_bakiye = ...` |

Başlangıçtaki `Hata hata;` satırı değer vermediği için tanım sayılmadı.

### Tanım – kullanım çiftleri

| Çift | Tanım | Kullanım | Tür | Tanımı bozmayan yol | Test |
|---|---|---|---|---|---|
| 1 | D1 | B5 `hata != TAMAM` evet | P | B5 → B6 | TC-I50 |
| 2 | D1 | B5 `hata != TAMAM` hayır | P | B5 → B7 | TC-I10 |
| 3 | D1 | B6 `return hata` | C | B5 → B6 | TC-I50 |
| 4 | D2 | B15 `hata != TAMAM` evet | P | B15 → B16 | TC-I51 |
| 5 | D2 | B15 `hata != TAMAM` hayır | P | B15 → B17 | TC-I10 |
| 6 | D2 | B16 `return hata` | C | B15 → B16 | TC-I51 |
| 7 | D3 | B17 `kaynak_bakiye < 0` evet | P | B17 → B18 | TC-I52 |
| 8 | D3 | B17 `kaynak_bakiye < 0` hayır | P | B17 → B19 | TC-I10 |
| 9 | D3 | B23 `kaynak->bakiye = kaynak_bakiye` | C | B17 → B19 → B21 → B23 | TC-I10 |
| 10 | D4 | B19 `hedef_bakiye > üst sınır` evet | P | B17 → B19 → B20 | TC-I17 |
| 11 | D4 | B19 `hedef_bakiye > üst sınır` hayır | P | B17 → B19 → B21 | TC-I10 |
| 12 | D4 | B23 `hedef->bakiye = hedef_bakiye` | C | B17 → B19 → B21 → B23 | TC-I10 |

D1, B15 ve B16'daki kullanımlara **ulaşamaz**: B15'te `hata` yeniden tanımlanıyor (D2). Bu çiftler gidilemez olduğu için sayıma alınmadı.

### Beş kriter

| Kriter | Gereken çiftler | Yeterli testler | Sonuç |
|---|---|---|---|
| All-Defs | Her tanım için en az bir kullanım: 2, 5, 8, 11 | TC-I10 | 4 / 4 tanım |
| All-Uses | 1 – 12 | TC-I10, I17, I50, I51, I52 | 12 / 12 |
| All C-Uses / Some P-Uses | 3, 6, 9, 12 | TC-I10, I50, I51 | 4 / 4 |
| All P-Uses / Some C-Uses | 1, 2, 4, 5, 7, 8, 10, 11 | TC-I10, I17, I50, I51, I52 | 8 / 8 |
| All P-Uses | 1, 2, 4, 5, 7, 8, 10, 11 | TC-I10, I17, I50, I51, I52 | 8 / 8 |

Her tanımın hem C-Use hem P-Use kullanımı olduğu için "Some" kısımları ek çift gerektirmedi.
