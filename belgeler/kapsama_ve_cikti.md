# Kapsama ve çıktı analizi

## Statement coverage

Ölçüm: `python testler/kapsama.py`. Kapsam: `src/` altındaki altı `.c` dosyası, bütün fonksiyonlar. Sonuç: **602 / 602** satır, %100.

gcov satır sayar. Satır sayısını statement için kullanabiliyoruz, çünkü:

- Kodda her statement ayrı satırda.
- `for (başlangıç; koşul; artış)` tek satırda üç parça içerir. Bütün `for` döngüleri testlerde en az bir tam tur atıp bittiği için üç parça da çalıştı.
- `koşul ? a : b` ifadelerinde iki sonuç da ayrı dal olarak ölçüldü ve görüldü.
- İki satıra bölünmüş uzun ifadeler tek statement'tır. Bu yüzden satır sayısı statement sayısının yaklaşığıdır, birebir değildir.

Hiç çalışmayan satır yok. Bellek ve disk hatası satırları `test_hata.c` içindeki sahte fonksiyonlarla çalıştırıldı.

## Decision coverage

gcov, `a && b` içindeki her koşulu ayrı dal sayar. Bir kararın bütün koşul dalları iki yönde de çalıştıysa kararın kendisi de hem doğru hem yanlış olmuştur. Bu yüzden dal ölçümü karar kapsamasından daha sıkıdır. `switch` içindeki her `case` ayrı dal olarak sayılır.

Sonuç: **407 / 407** dal, %100. Eksik karar sonucu yok.

| Zor ulaşılan karar | Nasıl çalıştırıldı |
|---|---|
| `if (ferror(dosya))` doğru | TC-F60, sahte `ferror` |
| `!hatali` yanlış, yazma hatası | TC-F61, sahte `ferror` |
| `fclose(dosya) == 0` yanlış | TC-F63, sahte `fclose` |
| `gecmis_yer_ac` başarısız | TC-H30 – H33, TC-I60 – I62, sahte `realloc` |
| Yedek silinemez veya alınamaz | TC-F55, TC-F58, sahte `remove` ve `rename` |

## Output coverage

Ölçüm: `python testler/calistir.py`, sonuç `sonuclar/cikti_kapsami.csv`. Üç çıktı ayrı ayrı bölündü:

| Çıktı | Sınıflar | Kapsanan |
|---|---|---|
| Konsol | 27 hata kodu, 8 komut başarısı, logout, iki login türü | 37 / 38 |
| `accounts.csv` | Durum A ve D, plan SP ve NP | 4 / 4 |
| `transactions.csv` | 8 komut, 3 kurum, sadece başlık | 12 / 12 |

Eksik sınıf `BELLEK_HATASI` mesajı. Konsoldan tetiklenemiyor, fonksiyon seviyesinde TC-H30 – H33 ve TC-I60 – I62 ile test edildi.

Bakiye, isim ve tutar gibi büyük kümelerde bütün değerler denenemez. Sınır değerler ve 200 rastgele oturum örnek olarak seçildi.
