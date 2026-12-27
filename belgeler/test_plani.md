# Test planı

## 1. Kapsam

FR-01 – FR-10, GR-01 – GR-06 ve FS-01 – FS-03 gereksinimleri 96 test edilebilir kurala bölündü. Kurallar ve testleri `testler/kurallar.py` dosyasında, sonuçları `sonuclar/izlenebilirlik.csv` dosyasında.

## 2. Riskler

| Risk | Etki | Nasıl test ediliyor |
|---|---|---|
| Limit veya bakiye sınırında bir kuruş hata | Yanlış kabul veya ret | Sınır değer testleri, M04, M05, M08 |
| Reddedilen işlemin veriyi değiştirmesi | Para kaybı | Ret sonrası bakiye, sayaç, geçmiş ve dosya karşılaştırması |
| Transferin yarım kalması | İki hesap tutarsız | `transfer_yap` yol analizi, TC-I51 – TC-I61 |
| Bozuk girdide çökme | Oturum kaybı | TC-G01, TC-G02, 100 rastgele bayt girdisi |
| Kayıt sırasında hata | Dosya kaybı veya tutarsızlık | TC-F50 – TC-F67, TC-X09 |
| Programın kendi yazdığı dosyayı okuyamaması | Sonraki oturum açılmaz | TC-C04, TC-F24, TC-D60 – TC-D67 |

## 3. Test seviyeleri

| Seviye | Dosyalar | Ne deniyor |
|---|---|---|
| Birim | `test_dogrulama.c`, `test_oturum.c` | Tek modül, başka iş modülüne bağlı değil |
| Entegrasyon | `test_dosya.c`, `test_hesap.c`, `test_islem.c`, `test_hata.c` | Modüllerin birlikte çalışması: dosya + doğrulama, hesap + dosya + oturum, işlem + hesap + oturum + dosya |
| Sistem | `senaryolar.py`, `rastgele.py` | Derlenmiş program, konsol ve CSV dosyaları |

### Gray box testler

Modülün içini bilmek aşağıdaki testlerin seçilmesini sağladı:

| Bilinen ayrıntı | Seçilen test |
|---|---|
| `satir_oku` sabit boyutlu tampon kullanıyor | Tam sığan ve bir karakter uzun satır: TC-F30, TC-F31 |
| Geçmiş dizisi 16 kayıtta büyüyor | 41 kayıt: TC-F43 |
| `lira` 10.000.000 değerinde sabitleniyor | 26 haneli tutar: TC-D42 |
| Yetki kontrolü enum sırasına dayanıyor | Sınırdaki iki komut, deposit ve create: TC-O14, TC-O15 |
| Kayıt önce `.tmp`, sonra `.bak` kullanıyor | Yedekleme veya değiştirme engellenince geri alma: TC-F50 – TC-F59 |
| İşlem kaydı için `realloc` kullanılıyor | `realloc` başarısız olunca ret: TC-H30 – H33, TC-I60 – I62 |

### Kontrollü hata oluşturma

Bellek ve disk hataları normal girdiyle oluşmaz. `test_hata.c`, `dosya.c` içindeki `realloc`, `ferror`, `fclose`, `remove` ve `rename` çağrılarını kendi sahte sürümleriyle değiştirir. Sahte sürüm istenen testte hata döndürür, diğerlerinde gerçek fonksiyonu çağırır. Program kodunda test için eklenmiş satır yoktur ve sonuç işletim sistemine bağlı değildir.

## 4. Test verisi

Bütün müşteriler hayalidir. Temel dosya `ornek/accounts.csv`. Her sistem testi kendi geçici klasöründe, sıfırdan yazılan dosyalarla çalışır.

## 5. Beklenen sonuçlar

- Birim ve entegrasyon testlerinde beklenen değer elle yazılmıştır.
- Sistem testlerinde beklenen konsol sonucu, çıkış kodu ve iki CSV dosyasının tam içeriği elle yazılmıştır.
- Rastgele testlerde beklenen sonuç, kuralların Python ile ayrı yazılmış modelinden gelir.

## 6. Girdi kapsamı

### Denklik sınıfları

| Girdi | Geçerli sınıflar | Geçersiz sınıflar | Testler |
|---|---|---|---|
| Komut | 10 komut | Bilinmeyen, boş, büyük harfli, çok uzun | TC-D55 – D58, TC-G02 |
| Oturum türü | `standard`, `admin` | Başka metin | TC-S01, A01, L02 |
| İsim | 1–20 karakter, iç boşluk, Türkçe karakter | Boş, sadece boşluk, uzun, yasak karakter, bozuk UTF-8 | TC-D10 – D26, D60 – D67 |
| Hesap no | 00001 – 99999 | 00000, kısa, uzun, harfli, işaretli | TC-D01 – D09 |
| Tutar | Tam sayı, bir hane, iki hane | Harf, negatif, virgül, üç hane, eksik kısım, boş | TC-D30 – D45 |
| Kurum | EC, CQ, FI | Küçük harf, bilinmeyen | TC-D50 – D54 |
| `accounts.csv` | Kayıtlı, sadece başlık, Windows satır sonu | Yok, boş, yanlış başlık, eksik veya fazla alan, tekrar, hatalı değer | TC-F01 – F25, C01, C02 |

Her sınıftan, o sınıfı tek başına temsil eden en kısa değer seçildi. Böylece ret, denenen kuraldan başka bir nedenle oluşmaz.

### Sınır değerler

| Sınır | Altı | Kendisi | Üstü |
|---|---|---|---|
| İsim alt sınırı | 0: TC-D10 | 1: TC-D11 | 2: TC-D27 |
| İsim üst sınırı | 19: TC-D12 | 20: TC-D13 | 21: TC-D14 |
| Hesap no alt sınırı | 00000: TC-D01 | 00001: TC-D02 | 00002: TC-D03 |
| Çekim toplamı | 499.99: TC-O20 | 500.00: TC-O21 | 500.01: TC-O22 |
| Transfer toplamı | 999.99: TC-T01 | 1000.00: TC-O23 | 1000.01: TC-O24 |
| Fatura toplamı | 1999.99: TC-O32 | 2000.00: TC-O26 | 2000.01: TC-O25 |
| Ücret sonrası bakiye altı | −0.01: TC-I03 | 0.00: TC-I01 | 0.01: TC-I26 |
| Ücret sonrası bakiye üstü | 99999.98: TC-I25 | 99999.99: TC-I23 | 100000.00: TC-I22 |
| İşlem sayacı | 999999998: TC-I55 | 999999999: TC-I56 | 10 hane: TC-F19 |

## 7. Tamamlanma ölçütleri

| Teknik | Ölçüt | Sonuç |
|---|---|---|
| Kural kapsamı | Her kuralda en az bir test, boşluklar gerekçeli | 96 / 96 |
| Statement | Ulaşılabilir her satır | 602 / 602 |
| Decision | Her karar sonucu, boşluklar gerekçeli | 407 / 407 dal |
| Basic block, path | Seçilen fonksiyonlarda bütün bloklar ve gidilebilir bağımsız yollar | Tamamlandı |
| Condition | Seçilen kararlarda her koşul doğru ve yanlış | Tamamlandı |
| Loop | 0, 1, 2 ve çok tekrar, imkansız olan gerekçeli | Tamamlandı |
| Data flow | Beş kriter | Tamamlandı |
| Mutasyon | Eşdeğer olmayan her mutant ölür | 9 / 9 |
| Rastgele | 100'den fazla girdi, sabit tohum | 300 girdi, tohum 2026 |

Bütün satırların ve dalların çalışması hata olmadığını kanıtlamaz. Kapsama, yalnız hangi kodun denendiğini gösterir.

## 8. Çalıştırma

`python testler/calistir.py` girdileri hazırlar, testleri çalıştırır, konsol ve CSV çıktılarını karşılaştırır ve sonuçları `sonuclar/` klasörüne yazar.
