# Kanban görev panosu

27.12.2026 tarihli durum. Bu pano Git geçmişinden ve temiz kopyadaki testlerden **geriye dönük olarak oluşturulmuştur**; geliştirme sırasında canlı Scrum/Kanban kullanımını tek başına kanıtlamaz. Mevcut gerçek panonuz varsa onu ve ekran görüntüsünü ekleyin. Aşağıdaki görevleri ekip teyit ederek güncelleyebilir.

Tamamlanma kuralı: kod + test + belge + ekip üyesi incelemesi. İnceleme kanıtı olmayan işler Done olarak işaretlenmemiştir.

| Yapılacak / teyit bekliyor | Üzerinde çalışılacak | İnceleme bekliyor | Tamamlandı (kanıtlı) |
|---|---|---|---|
| Gerçek pair programming kayıtları (üç üye) | Ekip bilgilerini/kayıtları doğrulama (üç üye) | Ortak tanımlar, doğrulama: Bedirhan (00a9f64, 0894b77) | Temiz kopyada otomasyon çalıştırıldı: 252/252 |
| Üç üyenin kod incelemesi | Final raporu son kontrolü (üç üye) | CSV ve hata testleri: Bedirhan (f7771e1, 670d800) | Kural kapsamı: 96/96 |
| Ekip üyelerinin son onayı | Pano durumlarını gerçek review kanıtıyla güncelleme | Oturum, hesap: Yusuf (53f454a, 492b3dd) | Kapsama ölçümü: 602/602 satır, 407/407 dal |
| İlk test planının zamanına ilişkin varsa gerçek kanıt |  | Para işlemleri ve konsol: Kerem (42e7e2f, 8a2bfe3) | Regresyon senaryosu tekrarlandı |
| Teslim paketini üç üyenin son onayı |  | Sistem senaryoları/RTM: Yusuf (fc47b06) | Dört hata için yeniden üretim kanıtı |
|  |  | White-box ve data flow: üç üye (47d07a9, 9c65f39, 06c9c0f) | Git geçmişi dışa aktarıldı |
|  |  | Mutasyon ve regresyon: Yusuf, Kerem, ekip (96d764b, 0cb4728, 7e2ed35, b7eea32, ae2c178) |  |
|  |  | README ve örnek veriler: Kerem (efb1217, a910a05) |  |

## Pano güncelleme biçimi

Her görev için gerçek sahip, tarih, test ID'si, review yapan kişi, ilgili commit ve belge bağlantısı girilir. Uygulama, review, test ve belgelendirme tamamlanmadan görev Done olarak işaretlenmez.
