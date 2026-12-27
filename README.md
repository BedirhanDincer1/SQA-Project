# Bankacılık Sistemi

Software Quality Assurance dersi final projesi. C ile yazılmış, tek oturumluk komut satırı bankacılık simülatörü.

Ekip: Bedirhan Dinçer, Yusuf Kodaz, Kerem Karaca

## Gereksinimler

- C99 destekleyen `gcc` (Windows'ta MinGW-w64)
- Testler için Python 3.8 veya üstü, ek paket gerekmez
- Kapsama ölçümü için `gcov` (gcc ile birlikte gelir)

## Derleme ve çalıştırma

Linux / macOS:

```
gcc -std=c99 -Wall -Wextra src/*.c -o banka
cp ornek/accounts.csv .
./banka
```

Windows (PowerShell):

```
gcc -std=c99 -Wall -Wextra src/main.c src/dogrulama.c src/dosya.c src/oturum.c src/hesap.c src/islem.c -o banka.exe
copy ornek\accounts.csv .
.\banka.exe
```

Program `accounts.csv` dosyasını çalıştığı klasörden okur, `logout` sırasında `accounts.csv` ve `transactions.csv` dosyalarını aynı klasöre yazar.

## Testler

| Komut | Ne yapar |
|---|---|
| `python testler/calistir.py` | Derler, bütün testleri çalıştırır, konsol ve CSV çıktılarını karşılaştırır |
| `python testler/calistir.py -a` | Aynısı, her testi ekrana yazar |
| `python testler/kapsama.py` | Satır ve dal kapsamasını ölçer |
| `python testler/mutasyon.py` | 9 mutantı çalıştırır, ilk ve son skoru hesaplar |
| `python testler/iz.py` | Seçilen fonksiyonlarda her testin geçtiği blokları ve koşul değerlerini yazar |
| `python testler/hata_kaniti.py` | Düzeltilen hataları geçici kopyada geri getirir, testlerin yakaladığını gösterir |
| `python testler/regresyon.py` | Çekim limitini kopyada 600 TL yapar, regresyon adımlarını çalıştırır |

Linux'ta `python` yerine `python3` yazılır. Çıktılar `sonuclar/` klasörüne kaydedilir. Her sistem testi kendi geçici klasöründe, sıfırdan oluşturulan dosyalarla çalışır.

## Soruların sırası

| Komut | Standart oturum | Admin oturumu |
|---|---|---|
| `login` | oturum türü, sahip | oturum türü |
| `withdrawal` | hesap no, tutar | hesap no, sahip, tutar |
| `deposit` | hesap no, tutar | hesap no, sahip, tutar |
| `transfer` | kaynak no, hedef no, tutar | kaynak no, sahip, hedef no, tutar |
| `paybill` | hesap no, kurum, tutar | hesap no, sahip, kurum, tutar |
| `create` | yasak | hesap no, sahip, başlangıç bakiyesi |
| `delete`, `disable`, `changeplan` | yasak | hesap no, sahip |
| `logout` | soru yok | soru yok |

- Komutlar, oturum türü (`standard` / `admin`) ve kurum kodları büyük-küçük harfe duyarlıdır. Baştaki ve sondaki boşluklar silinmez.
- Komut reddedilirse (bilinmeyen komut, giriş yok, yetki yok) parametre sorulmaz.
- Parametrelerin hepsi alındıktan sonra kontrol yapılır. Hatalı bir parametre, sonraki soruları atlatmaz.
- 255 bayttan uzun veya NUL baytı içeren satır boş girdi gibi değerlendirilir ve reddedilir.
- İsimler UTF-8 olmalıdır. Uzunluk bayt olarak değil karakter olarak sayılır.

## Mesajlar

Başarılı işlem `OK: ...`, reddedilen işlem `HATA [KOD]: açıklama` yazar.

| Çıkış kodu | Anlamı |
|---|---|
| 0 | Oturum `logout` ile bitti |
| 1 | Girdi `logout` öncesi bitti, dosyalar değişmedi |
| 2 | Dosya okunamadı veya yazılamadı |

## Hata önceliği

Birden fazla kural bozulursa listedeki ilk hata bildirilir.

1. `GECERSIZ_KOMUT`
2. `GIRIS_GEREKLI`, `OTURUM_ACIK`
3. `YETKI_YOK`
4. Biçim hataları, sırayla: `GECERSIZ_HESAP_NO`, `GECERSIZ_SAHIP`, hedef için `GECERSIZ_HESAP_NO`, `GECERSIZ_KURUM`, `GECERSIZ_TUTAR`
5. `TUTAR_SIFIR`
6. `AYNI_HESAP`
7. Başlatan hesap: `HESAP_YOK`, `SAHIP_UYUSMUYOR`, `YENI_HESAP`, `HESAP_PASIF`, `SAYAC_DOLU`
8. Hedef hesap: `HESAP_YOK`, `YENI_HESAP`, `HESAP_PASIF`, `SAYAC_DOLU`
9. `LIMIT_ASILDI`
10. `BAKIYE_YETERSIZ`, `BAKIYE_UST_SINIR`

`create` için 4. adımdan sonraki sıra: `NO_SILINMIS`, `HESAP_VAR`, `BAKIYE_UST_SINIR`. `changeplan` için `ZATEN_NP`, 7. adımdan sonra gelir.

## Modüller

| Dosya | Görev |
|---|---|
| `ortak.h` | Sabitler, veri yapıları, hata kodları |
| `dogrulama.c` | Komut, hesap no, isim, tutar ve kurum kontrolü |
| `dosya.c` | CSV okuma ve yazma, oturum geçmişi |
| `oturum.c` | Giriş, komut izinleri, oturum limitleri |
| `hesap.c` | Hesap bulma, açma, silme, pasifleştirme, plan değiştirme |
| `islem.c` | Para çekme, transfer, fatura, para yatırma, ücret |
| `main.c` | Konsol: soruları sorar, modülleri çağırır, mesaj yazar |

## Belgeler

| Dosya | İçerik |
|---|---|
| `belgeler/test_plani.md` | Riskler, seviyeler, girdi sınıfları, sınır değerler, ölçütler |
| `belgeler/analiz_tutar_coz.md` | Akış grafiği, basic block, yol ve döngü analizi |
| `belgeler/analiz_komut_izni.md` | Koşul analizi |
| `belgeler/analiz_transfer_yap.md` | Akış grafiği, basic block, yol ve veri akışı analizi |
| `belgeler/kapsama_ve_cikti.md` | Statement, decision ve output coverage |
| `belgeler/hata_kayitlari.md` | Bulunan hatalar, düzeltmeler ve regresyon |
| `belgeler/ekip_kayitlari.md` | Pair programming, inceleme ve katkılar |
| `belgeler/gorev_panosu.md` | Git ve testlerden derlenen Kanban durum panosu |
| `belgeler/git_gecmisi.txt` | Git geçmişi, commit açıklamaları ve değişen dosyalar |
| `belgeler/kabul_testleri.md` | Kabul kriterleri ve tekrar kullanılan sistem testleri |
| `belgeler/FINAL_REPORT.docx` | İngilizce final proje raporu |

## Teslim kanıtları

`sonuclar/` klasörü, temiz kopyada çalıştırılan otomasyon, RTM, coverage, mutation, regresyon, hata ve iz sonuçlarını; her sistem senaryosunun girdi, konsol ve gerçekleşen CSV dosyalarını içerir. Windows PowerShell ortamında ekip tarafından paylaşılan sonuç da 252/252 başarılı test, 96/96 kural ve 53/54 çıktı kapsamıdır: [Windows test çıktısı](sonuclar/windows_test_paylasilan_cikti.txt). Ekip kayıtları, yüz yüze ortak çalışma ve yapay zekâ destekli karşılıklı kod kontrolüne ilişkin ekip beyanını, Git geçmişinden doğrulanabilen katkılardan ayırır.

## Bilinen sınırlamalar

- `logout` sırasında eski dosyalar `.bak` olarak saklanır ve kayıt başarısız olursa geri alınır. Program tam bu sırada zorla kapatılırsa veya geri alma da başarısız olursa `.bak` dosyasının adını elle geri değiştirmek gerekir.
- Bir hesabın işlem sayısı 999999999 olunca hesapta yeni işlem yapılamaz, yalnız silinebilir. Gerekçesi `belgeler/hata_kayitlari.md` dosyasında.
