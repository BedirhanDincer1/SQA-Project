# Acceptance Testing (kabul testi)

Kabul kriterleri mevcut sistem testleri ile karşılanır. Ayrı yeni test çalıştırması veya kullanıcı tarafından imzalanmış kabul onayı iddia edilmemektedir. Mevcut testler temiz kopyada çalıştırılmış ve aşağıdaki sonuçlar gerçek kayıtlarından alınmıştır. 252 test toplamına tekrar eklenmez. Kriterler ders ödevinin FR/GR/FS kurallarından türetilmiştir.

| Kabul ID | Kullanıcı ihtiyacı | Mevcut test / kapsam | Kabul ölçütü | Gerçek sonuç | Karar |
|---|---|---|---|---|---|
| AC-01 | Standart müşteri günlük bankacılık işlemlerini yapabilir ve limit aşımı reddedilir. | TC-S01 (FR-01,FR-02,FR-03,FR-04,FR-10,GR-04,GR-05,FS-01,FS-02,FS-03) | Ödev §4.3: Ahmet 1149.85, Mehmet 400.00; yalnız üç başarılı işlem kaydedilir. | OK / OK / LIMIT_ASILDI / OK / OK / OK | GECTI |
| AC-02 | Müşteri yatırdığı parayı aynı oturumda kullanabilir. | TC-Y01 (FR-05,GR-05) | Ahmet 99.95; deposit ve withdrawal kaydı bulunur. | OK / OK / OK / OK | GECTI |
| AC-03 | Yönetici limitlerden muaf olup plan ücretlerini öder. | TC-A01 (FR-01,GR-04,GR-05) | Üç parasal işlem kabul edilir; kaynak/hedef bakiyeleri ve sayaçlar beklenen CSV ile eşleşir. | OK / OK / OK / OK / OK | GECTI |
| AC-04 | Yönetici hesap oluşturabilir; yeni hesap sonraki oturuma kadar kullanılamaz. | TC-A03 (FR-06,FS-02,FS-03) | 00010 aktif SP, 0.00, sayaç 1; diğer işlemler reddedilir. | OK / OK / YENI_HESAP / YENI_HESAP / YENI_HESAP / HESAP_VAR / OK | GECTI |
| AC-05 | Yönetici hesabı pasifleştirip silebilir ve numarayı aynı oturumda kullanamaz. | TC-A04 (FR-07,FR-08,FS-03) | 00001 silinir; sadece disable ve delete geçmişte bulunur. | OK / OK / HESAP_PASIF / OK / NO_SILINMIS / HESAP_YOK / OK | GECTI |
| AC-06 | Plan değişikliği sonraki parasal işleme uygulanır. | TC-A05 (FR-09,GR-05) | 00001 NP, 1399.90 ve sayaç 2; tekrar plan değişikliği ve pasif hesap reddedilir. | OK / OK / OK / ZATEN_NP / HESAP_PASIF / OK | GECTI |
| AC-07 | Logout öncesi girdi biterse oturum değişiklikleri kaydedilmez. | TC-X01 (FR-10) | İki dosya değişmez; eksik oturum bildirilir, çıkış kodu 1. | OK / OK / EKSIK_OTURUM | GECTI |

Her testin tam giriş verisi, konsol ve sonuç CSV dosyaları: `sonuclar/oturumlar/<test-id>/`. Beklenen durum `testler/senaryolar.py`, gerçekleşen/beklenen sonuç ve karar `sonuclar/test_sonuclari.csv` dosyasında.

Kabul ölçütü: seçilen yedi senaryonun her biri için konsol durum kodları, çıkış kodu ve iki dosyanın beklenen durumla eşleşmesi. Sonuç: **7/7 mevcut sistem testi geçti**. Dersin gerçek kullanıcı/öğretim elemanı kabulü ayrıca savunmada yapılabilir.
