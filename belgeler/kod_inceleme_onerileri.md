# Kod inceleme kontrol noktaları ve yorum taslakları

Bunlar depo ve testler üzerinden belirlenen **inceleme önerileridir**, ekip üyeleri tarafından yapılmış review veya GitHub'da gönderilmiş yorum değildir. Her üye önerilen dosyayı bizzat inceleyip yalnız kendi gözlemlediği sonucu `ekip_kayitlari.md` dosyasına yazmalıdır.

| Önerilen inceleyen | Kod sahibi | İncelenecek yer / commit | Kontrol sorusu | İlgili test |
|---|---|---|---|---|
| Bedirhan | Yusuf | `src/hesap.c`, 492b3dd | Yeni hesap aynı oturumda kullanılamıyor mu, silinen numara yeniden alınamıyor mu? Reddedilen işlem sayaç ve geçmişi değiştiriyor mu? | TC-A03, TC-A04 |
| Yusuf | Kerem | `src/islem.c`, 42e7e2f | Transferde kaynak ve hedef güncellemesi ancak tüm kontroller ve geçmiş için bellek ayırma başarılı olduktan sonra mı gerçekleşiyor? | TC-I10, TC-I51, TC-I52, TC-I61 |
| Kerem | Bedirhan | `src/dosya.c`, f7771e1 | Yazma veya yeniden adlandırma başarısız olduğunda iki CSV dosyası birlikte korunuyor mu? Eski yedek varsa durum doğru mu? | TC-F51, TC-F54, TC-F56, TC-F59; TC-X09 |

Yorum biçimi: "[Dosya/satır] [İncelenen kural] [Gözlem veya soru] [Çalıştırılan test ve gerçek sonuç]". Üyelerin kendi doğrulanmış yorumlarını GitHub PR/commit üzerinde veya yüz yüze inceleme kaydında belirtmeleri gerekir.
