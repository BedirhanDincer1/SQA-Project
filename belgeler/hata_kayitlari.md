# Hata kayıtları

Bu sorunlar, ilk sürüm tamamlandıktan sonra yapılan ek kod incelemelerinde (ChatGPT) bulundu ve düzeltilmeden önce çalıştırılarak doğrulandı. H-04, H-03 düzeltmesinin içindeki bir eksikti.

| No | Sorun | Neden | Düzeltme | Yakalayan testler |
|---|---|---|---|---|
| H-01 | İşlem sayısı 999999999 değerini geçince program kendi yazdığı dosyayı okuyamıyordu | Okumada 9 hane sınırı vardı, artırmada yoktu | Sayaç üst sınırdaysa sayacı artıracak işlem `SAYAC_DOLU` ile reddedilir. Silme sayacı artırmadığı için serbesttir | TC-H34, TC-I56, TC-I57, TC-C04 |
| H-02 | Bazı geçersiz UTF-8 dizileri isim olarak kabul ediliyordu | Yalnız devam baytlarının biçimine bakılıyordu, ikinci baytın aralığına bakılmıyordu | `ikinci_bayt_gecerli` eklendi | TC-D60, TC-D62, TC-D64, TC-D66 |
| H-03 | Kayıt yarıda kalırsa eski dosya kaybolabiliyor veya iki dosya uyumsuz kalabiliyordu | Eski dosya, yenisi yerine konmadan siliniyordu | Eski dosya `.bak` olarak saklanır, hata olursa ikisi de geri alınır | TC-F51, TC-F54, TC-F56, TC-F57, TC-F59 |
| H-04 | Yedek alınamadığında eski bir yedek geçerli dosyanın yerine geçebiliyor veya geçmiş silinebiliyordu | `remove` ve `rename` sonuçları kontrol edilmiyordu | `yedekle` eklendi. Yedek alınamazsa hiçbir dosya değişmeden kayıt durur | TC-F56, TC-F59 |

Kanıt: `python testler/hata_kaniti.py` her düzeltmeyi geçici bir kopyada geri alır ve testlerin yeniden kaldığını gösterir. Çıktı `sonuclar/hata_kaniti.txt` dosyasında.

## Tasarım kararı: işlem sayacı sınırı

Ödev işlem sayacı için bir üst sınır vermiyor. Ama her sayı tipinin bir sınırı vardır: `long`, Windows'ta en fazla 2.147.483.647 tutar ve aşılırsa davranış tanımsızdır. Bu yüzden bir sınır zaten gerekliydi. Seçenekler:

| Seçenek | Sonuç |
|---|---|
| Sınır koymamak | Sayaç taşar, dosya bozulur |
| Sayacı son değerde dondurmak | FS-02 bozulur: başarılı işlem sayılmaz |
| İşlemi reddetmek | Veri doğru kalır, kullanıcı nedenini görür |

Üçüncüsü seçildi. Sınır 999.999.999, dosyada okunan 9 hane ile aynıdır. Bu, ekibin eklediği bir kuraldır ve ödevin gereksinimi değildir.

## Test açığı

M01 mutantı ilk pakette yaşadı: 9 haneli işlem sayacı denenmemişti. Bu bir program hatası değil, test eksiğiydi. TC-F24 eklendi.

## Regresyon

Kontrollü değişiklik: çekim limiti 500.00 TL'den 600.00 TL'ye çıkarıldı. `python testler/regresyon.py` ayrı bir kopyada şu adımları yapar:

| Adım | Sonuç |
|---|---|
| 1. Limit 500, mevcut testler | 252 / 252 |
| 2. Limit 600, eski testler | 5 test kalır: TC-O22, S01, W02, W03, R01 |
| 3. Limit 600, güncellenmiş testler | 252 / 252 |
| 4. Limit yeniden 500, eski testler | 252 / 252 |

2\. adımda yalnız çekim limitine bağlı testlerin kalması, diğer davranışların etkilenmediğini gösterir. Değişen satırlar `sonuclar/regresyon.txt` dosyasında.
