# `komut_izni_kontrol` analizi: koşul kapsamı

Sorumlu: Yusuf. Kaynak: `src/oturum.c`. Koşul değerleri `sonuclar/iz.txt` dosyasında.

## Kısa devre nedir?

C dilinde `A && B` yazıldığında `A` yanlışsa `B` hiç hesaplanmaz. Sonuç zaten yanlıştır. Tablolarda bu durum **atlandı** olarak gösterildi ve kapsanmış sayılmadı.

## Karar 1: `!oturum->acik && komut != KOMUT_LOGIN`

Giriş yapılmadan login dışında bir komut mu geldi?

| Test | A: `!oturum->acik` | B: `komut != KOMUT_LOGIN` | Karar |
|---|---|---|---|
| TC-O11, giriş yok, `logout` | Doğru | Doğru | Doğru, ret |
| TC-O10, giriş yok, `login` | Doğru | Yanlış | Yanlış |
| TC-O14, oturum açık, `deposit` | Yanlış | atlandı | Yanlış |

## Karar 2: `oturum->acik && komut == KOMUT_LOGIN`

Oturum açıkken ikinci login mi geldi?

| Test | A: `oturum->acik` | B: `komut == KOMUT_LOGIN` | Karar |
|---|---|---|---|
| TC-O13, oturum açık, `login` | Doğru | Doğru | Doğru, ret |
| TC-O14, oturum açık, `deposit` | Doğru | Yanlış | Yanlış |
| TC-O10, giriş yok, `login` | Yanlış | atlandı | Yanlış |

## Karar 3: `!oturum->admin && komut >= KOMUT_CREATE`

Standart kullanıcı yönetim komutu mu istedi?

| Test | A: `!oturum->admin` | B: `komut >= KOMUT_CREATE` | Karar |
|---|---|---|---|
| TC-O15, standart, `create` | Doğru | Doğru | Doğru, ret |
| TC-O14, standart, `deposit` | Doğru | Yanlış | Yanlış |
| TC-O17, admin, `create` | Yanlış | atlandı | Yanlış |

## Sonuç

- Ölçüt: her koşul en az bir kez doğru ve bir kez yanlış **hesaplanmalı**.
- 3 karar, 6 koşul, **12 / 12** koşul sonucu görüldü.
- Her tabloda her koşul kararı tek başına değiştiriyor. Örneğin Karar 1'de TC-O11 ile TC-O10 arasında yalnız B değişiyor ve karar da değişiyor.
- Gidilemeyen koşul değeri yok. Atlanan her B değeri başka bir testte iki yönde de hesaplandı.
