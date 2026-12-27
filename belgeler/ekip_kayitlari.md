# Ekip çalışması kayıtları

Kaynak: [GitHub SQA-Project](https://github.com/BedirhanDincer1/SQA-Project), main, `f5c2e85` (son belge düzenlemesi öncesindeki Git anlık görüntüsü) (27.12.2026). Tam commit listesi ve değişen dosyalar: [git_gecmisi.txt](git_gecmisi.txt).

## Üye katkıları (Git ile doğrulanabilen)

| Üye | Programlama | Test ve analiz | Commit örnekleri |
|---|---|---|---|
| Bedirhan Dinçer (Bedirhan/Bedo) | Ortak veri yapıları, girdi doğrulama, CSV okuma/yazma ve yedekleme | Doğrulama, dosya ve kontrollü hata testleri; kapsama/iz/hata kanıtı araçları; tutar_coz analizi; final rapor ve teslim kanıtlarının eklenmesi | 00a9f64, 0894b77, f7771e1, 670d800, c2752f0, 47d07a9, 6e9ec95, f5c2e85 |
| Yusuf Kodaz (kodaz31) | Oturum, yetki, limit ve hesap yönetimi | Oturum/hesap testleri; sistem senaryoları, RTM, mutasyon betiği, komut_izni_kontrol analizi | 53f454a, 492b3dd, fc47b06, 96d764b, 9c65f39, 05ca6e4, 7e2ed35, b7eea32, ae2c178 |
| Kerem Karaca | Para işlemleri ve ana konsol | İşlem testleri, otomasyon, rastgele test, regresyon; transfer_yap analizi ve test planı; README ve örnek veriler | a910a05, efb1217, 42e7e2f, 8a2bfe3, c8a023b, 0cb4728, 06c9c0f |

Commit sayısı: Bedirhan 8, Yusuf 9, Kerem 7 (toplam 24; f5c2e85 itibarıyla, son belge düzenleme commitinden önce). Bu tablo Git commitlerinde görülen değişiklikleri özetler; tek başına her satırın kim tarafından yazıldığını veya kimin bir etkinliğe katıldığını kanıtlamaz.

## Mutasyon katkıları

| Üye | Value | Decision | Statement |
|---|---|---|---|
| Bedirhan | M01 | M02 | M03 |
| Yusuf | M04 | M05 | M06 |
| Kerem | M07 | M08 | M09 |

Yazar bilgileri `testler/mutasyon.py` içindeki atamalardır. M10 eşdeğer mutantı ae2c178 commitinde çıkarıldı. Son sürümde dokuz eşdeğer olmayan mutant bulunuyor. Bu atamalar betikteki yazar bilgilerini yansıtır.

## Ortak çalışma (pair programming bağlamı)

Ekip üyelerinin aktardığı çalışma biçimine göre proje geliştirilirken üç üye fiziksel olarak yan yana çalışmıştır. Her üye kendi yüklediği kod, test ve belgelerden sorumludur. Ortak çalışma sırasında üyeler birbirlerinin çalışmalarına da bakmıştır. Yapay zekâ araçlarından geliştirme ve kod kontrolü sırasında yardım alınmıştır.

Resmî driver/navigator görev değişimleri, oturum tarihleri ve süreleri ayrı ayrı kaydedilmediği için bu çalışma biçimi, ayrıntılı oturum kayıtları bulunan resmî pair programming uygulaması olarak sunulmamaktadır.

## Karşılıklı kod kontrolü (code review)

Ekip beyanına göre üyeler yüz yüze çalışırken birbirlerinin kodlarını yapay zekâ desteğiyle gözden geçirmiştir. Modüllerin sorumluları yukarıdaki katkı tablosunda belirtilmiştir. İncelemelerin dosya bazında kimin tarafından hangi tarihte yapıldığı ve münferit bulgular için ayrı bir inceleme günlüğü tutulmamıştır. Bu nedenle belirli bir kişiye, tarihe veya dosyaya ait doğrulanamayan review kaydı ya da PR onayı ileri sürülmemektedir.

## Doğrulama ve kanıtlar

- Git geçmişi, görev sahipliğini ve depoya eklenen değişiklikleri gösterir.
- Linux ortamında 252/252 otomatik test başarılıdır.
- Ekip tarafından paylaşılan Windows PowerShell çalıştırmasında da 252/252 test başarılıdır; kural kapsamı 96/96, çıktı kapsamı 53/54'tür. Paylaşılan çıktı: [windows_test_paylasilan_cikti.txt](../sonuclar/windows_test_paylasilan_cikti.txt).
- Ekip çalışma biçimi, ekip beyanına dayanır; Git veya test çıktıları tek başına bireysel inceleme oturumlarını kanıtlamaz.
