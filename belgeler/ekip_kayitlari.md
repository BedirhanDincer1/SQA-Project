# Ekip çalışması kayıtları

Kaynak: [GitHub SQA-Project](https://github.com/BedirhanDincer1/SQA-Project), main, `ae2c178` (27.12.2026). Tam commit listesi ve değişen dosyalar: [git_gecmisi.txt](git_gecmisi.txt).

## Üye katkıları (Git ile doğrulanabilen)

| Üye | Programlama | Test ve analiz | Commit örnekleri |
|---|---|---|---|
| Bedirhan Dinçer (Bedirhan/Bedo) | Ortak veri yapıları, girdi doğrulama, CSV okuma/yazma ve yedekleme | Doğrulama, dosya ve kontrollü hata testleri; kapsama/iz/hata kanıtı araçları; tutar_coz analizi | 00a9f64, 0894b77, f7771e1, 670d800, c2752f0, 47d07a9 |
| Yusuf Kodaz (kodaz31) | Oturum, yetki, limit ve hesap yönetimi | Oturum/hesap testleri; sistem senaryoları, RTM, mutasyon betiği, komut_izni_kontrol analizi | 53f454a, 492b3dd, fc47b06, 96d764b, 9c65f39, 05ca6e4, 7e2ed35, b7eea32, ae2c178 |
| Kerem Karaca | Para işlemleri ve ana konsol | İşlem testleri, otomasyon, rastgele test, regresyon; transfer_yap analizi ve test planı; README ve örnek veriler | a910a05, efb1217, 42e7e2f, 8a2bfe3, c8a023b, 0cb4728, 06c9c0f |

Commit sayısı: Bedirhan 6, Yusuf 9, Kerem 7 (toplam 22). Bu tablo Git commitlerinde görülen değişiklikleri özetler; tek başına her satırın kim tarafından yazıldığını veya kimin bir etkinliğe katıldığını kanıtlamaz.

## Mutasyon katkıları

| Üye | Value | Decision | Statement |
|---|---|---|---|
| Bedirhan | M01 | M02 | M03 |
| Yusuf | M04 | M05 | M06 |
| Kerem | M07 | M08 | M09 |

Yazar bilgileri `testler/mutasyon.py` içindeki atamalardır. M10 eşdeğer mutantı ae2c178 commitinde çıkarıldı. Son sürümde dokuz eşdeğer olmayan mutant bulunuyor. M01–M09 için de her üye kendi gerçek katkısını doğrulamalıdır.

## Pair programming: ekip tarafından doldurulacak

Git geçmişinden eşli programlama oturumu doğrulanamadı. Aşağıdaki satırlar gerçek bir oturum gerçekleştiğinde/gerçekleştiyse doldurulur; örnek tarih veya yapılmış gibi kayıt eklenmemiştir.

| Tarih ve süre | Driver (yazan) | Navigator (yönlendiren) | Dosya / görev | Sonuç ve kanıt (commit, dosya veya not) |
|---|---|---|---|---|
| [Gerçek tarih/süre] | [Üye] | [Üye] | [Görev] | [Kanıt] |
| [Gerçek tarih/süre] | [Üye] | [Üye] | [Görev] | [Kanıt] |
| [Gerçek tarih/süre] | [Üye] | [Üye] | [Görev] | [Kanıt] |

## Code review: ekip tarafından doldurulacak

Depoda açık/kapalı PR kaydı bulunmamıştır. Yüz yüze yapılan gerçek incelemeler varsa kaydedin; yapılmamışsa şimdi birbirinizin kodunu inceleyip gerçek bulguyu ve sonucu yazın. Önerilen kontrol noktaları için [kod_inceleme_onerileri.md](kod_inceleme_onerileri.md).

| Tarih | İnceleyen | Kod sahibi | Dosya / commit | Gerçek bulgu veya onay gerekçesi | Sonuç / kanıt |
|---|---|---|---|---|---|
| [Tarih] | [Üye] | [Üye] | [Dosya] | [Bulgu] | [Kanıt] |
| [Tarih] | [Üye] | [Üye] | [Dosya] | [Bulgu] | [Kanıt] |
| [Tarih] | [Üye] | [Üye] | [Dosya] | [Bulgu] | [Kanıt] |

## Ekip teyidi

- [ ] Üç üye kendi kod, test ve analiz katkısını kontrol etti.
- [ ] Üç üyenin katılımını gösteren gerçek pair programming ve kod inceleme kayıtları eklendi.
- [x] Eşdeğer M10 çıkarıldı; M01–M09 yazarları kayıtlı.
- [ ] Görev panosundaki görevler review ve test tamamlandıktan sonra Done durumuna alındı.
- [ ] Her üye temiz kopyadaki testleri yeniden çalıştırıp sonucu doğruladı.
