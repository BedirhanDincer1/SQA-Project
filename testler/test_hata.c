#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int realloc_engelli = 0;
static int okuma_engelli = 0;
static int kapatma_engelli = 0;
static const char *silinemeyen = "";
static const char *yedeklenemeyen = "";
static const char *degistirilemeyen = "";

static void *sahte_realloc(void *eski, size_t boyut)
{
    return realloc_engelli ? NULL : realloc(eski, boyut);
}

static int sahte_ferror(FILE *dosya)
{
    return okuma_engelli ? 1 : ferror(dosya);
}

static int sahte_fclose(FILE *dosya)
{
    int sonuc = fclose(dosya);
    return kapatma_engelli ? EOF : sonuc;
}

static int sahte_remove(const char *yol)
{
    if (strcmp(yol, silinemeyen) == 0) {
        errno = EACCES;
        return -1;
    }
    return remove(yol);
}

static int sahte_rename(const char *eski, const char *yeni)
{
    if (strcmp(yeni, yedeklenemeyen) == 0 ||
        (strcmp(yeni, degistirilemeyen) == 0 && strstr(eski, ".tmp") != NULL)) {
        errno = EACCES;
        return -1;
    }
    return rename(eski, yeni);
}

#undef ferror
#define realloc sahte_realloc
#define ferror sahte_ferror
#define fclose sahte_fclose
#define remove sahte_remove
#define rename sahte_rename
#include "../src/dosya.c"
#undef realloc
#undef ferror
#undef fclose
#undef remove
#undef rename

#include "../src/hesap.h"
#include "../src/islem.h"
#include "../src/oturum.h"
#include "test_araci.h"

#define BASLIK "account_id,owner,status,balance,plan,transaction_count\n"
#define ESKI_HESAP BASLIK "00001,Ahmet,A,1500.00,SP,0\n00002,Mehmet,A,300.00,NP,0\n"
#define ESKI_GECMIS "eski gecmis\n"
#define BAYAT "bayat yedek\n"

static Sistem s;

static void dosya_yaz(const char *yol, const char *icerik)
{
    FILE *dosya = fopen(yol, "wb");
    fputs(icerik, dosya);
    fclose(dosya);
}

static int dosya_esit(const char *yol, const char *beklenen)
{
    char okunan[1024] = {0};
    size_t adet;
    FILE *dosya = fopen(yol, "rb");
    if (dosya == NULL) {
        return 0;
    }
    adet = fread(okunan, 1, sizeof(okunan) - 1, dosya);
    fclose(dosya);
    return adet == strlen(beklenen) && strcmp(okunan, beklenen) == 0;
}

static int dosya_var(const char *yol)
{
    FILE *dosya = fopen(yol, "rb");
    if (dosya == NULL) {
        return 0;
    }
    fclose(dosya);
    return 1;
}

static void temizle(void)
{
    remove("h.csv");
    remove("g.csv");
    remove("h.csv.bak");
    remove("g.csv.bak");
}

static void hazirla(const char *aciklama)
{
    realloc_engelli = 0;
    okuma_engelli = 0;
    kapatma_engelli = 0;
    silinemeyen = "";
    yedeklenemeyen = "";
    degistirilemeyen = "";
    temizle();
    dosya_yaz("h.csv", ESKI_HESAP);
    dosya_yaz("g.csv", ESKI_GECMIS);
    hesaplari_oku(&s, "h.csv");
    snprintf(onkosul, sizeof(onkosul), "Ahmet 00001 SP 1500.00 TL, Mehmet 00002 NP 300.00 TL; %s", aciklama);
}

static void bellek_testleri(void)
{
    hazirla("realloc her zaman basarisiz");
    admin_oturumu_ac(&s);
    realloc_engelli = 1;
    kontrol("TC-H30", "GR-06", "Yol", "bellek yoksa create red", HATA_BELLEK, hesap_olustur(&s, 10, "Can", 0));
    kontrol("TC-H31", "GR-06", "Yol", "bellek yoksa delete red", HATA_BELLEK, hesap_sil(&s, 1, "Ahmet"));
    kontrol("TC-H32", "GR-06", "Yol", "bellek yoksa disable red", HATA_BELLEK, hesap_pasiflestir(&s, 1, "Ahmet"));
    kontrol("TC-H33", "GR-06", "Yol", "bellek yoksa changeplan red", HATA_BELLEK, plan_degistir(&s, 1, "Ahmet"));
    kontrol("TC-H39", "GR-06", "Yol", "bellek hatasinda hesap degismez", DURUM_AKTIF, s.hesaplar[1].durum);
    kontrol("TC-I60", "GR-06", "Yol", "bellek yoksa cekim red", HATA_BELLEK, para_cek(&s, 1, "Ahmet", 100));
    kontrol("TC-I61", "GR-06", "Yol", "bellek yoksa transfer red", HATA_BELLEK,
            transfer_yap(&s, 1, "Ahmet", 2, 100));
    kontrol("TC-I62", "GR-06", "Yol", "bellek yoksa yatirma red", HATA_BELLEK, para_yatir(&s, 1, "Ahmet", 100));
    kontrol("TC-I63", "GR-06", "Yol", "bellek hatasinda bakiye ayni", 150000, s.hesaplar[1].bakiye);
}

static void disk_testleri(void)
{
    hazirla("okuma sirasinda disk hatasi");
    okuma_engelli = 1;
    kontrol("TC-F60", "FS-01", "Yol", "disk okuma hatasi bildirilir", 0, hesaplari_oku(&s, "h.csv"));
    hazirla("yazma sirasinda disk hatasi");
    okuma_engelli = 1;
    kontrol("TC-F61", "FR-10", "Yol", "disk yazma hatasi bildirilir", 0, oturumu_kaydet(&s, "h.csv", "g.csv"));
    kontrol("TC-F62", "FR-10", "Yol", "yazma hatasinda hesap dosyasi ayni", 1, dosya_esit("h.csv", ESKI_HESAP));
    hazirla("dosya kapatilirken hata");
    kapatma_engelli = 1;
    kontrol("TC-F63", "FR-10", "Yol", "kapatma hatasi bildirilir", 0, oturumu_kaydet(&s, "h.csv", "g.csv"));
    kontrol("TC-F64", "FR-10", "Yol", "kapatma hatasinda hesap dosyasi ayni", 1, dosya_esit("h.csv", ESKI_HESAP));
}

static void degistirme_testleri(void)
{
    hazirla("h.csv yenisiyle degistirilemez");
    degistirilemeyen = "h.csv";
    kontrol("TC-F50", "FR-10", "Hata testi", "hesaplar degisemezse kayit basarisiz", 0,
            oturumu_kaydet(&s, "h.csv", "g.csv"));
    kontrol("TC-F51", "FR-10", "Hata testi", "eski gecmis geri gelir", 1, dosya_esit("g.csv", ESKI_GECMIS));
    kontrol("TC-F54", "FR-10", "Hata testi", "eski hesaplar geri gelir", 1, dosya_esit("h.csv", ESKI_HESAP));
    hazirla("g.csv yenisiyle degistirilemez");
    degistirilemeyen = "g.csv";
    kontrol("TC-F52", "FR-10", "Hata testi", "gecmis degisemezse kayit basarisiz", 0,
            oturumu_kaydet(&s, "h.csv", "g.csv"));
    kontrol("TC-F53", "FR-10", "Hata testi", "hesap dosyasi eski haliyle kalir", 1, dosya_esit("h.csv", ESKI_HESAP));
}

static void yedekleme_testleri(void)
{
    hazirla("bayat h.csv.bak silinemez, h.csv yedeklenemez ve degistirilemez");
    dosya_yaz("h.csv.bak", BAYAT);
    silinemeyen = "h.csv.bak";
    yedeklenemeyen = "h.csv.bak";
    degistirilemeyen = "h.csv";
    kontrol("TC-F55", "FR-10", "Hata testi", "hesaplar yedeklenemezse kayit basarisiz", 0,
            oturumu_kaydet(&s, "h.csv", "g.csv"));
    kontrol("TC-F56", "FR-10", "Hata testi", "bayat yedek hesaplarin yerine gecmez", 1,
            dosya_esit("h.csv", ESKI_HESAP));
    kontrol("TC-F57", "FR-10", "Hata testi", "gecmis geri gelir", 1, dosya_esit("g.csv", ESKI_GECMIS));
    hazirla("g.csv yedeklenemez, h.csv degistirilemez");
    yedeklenemeyen = "g.csv.bak";
    degistirilemeyen = "h.csv";
    kontrol("TC-F58", "FR-10", "Hata testi", "gecmis yedeklenemezse kayit basarisiz", 0,
            oturumu_kaydet(&s, "h.csv", "g.csv"));
    kontrol("TC-F59", "FR-10", "Hata testi", "yedeksiz gecmis kaybolmaz", 1, dosya_esit("g.csv", ESKI_GECMIS));
    hazirla("bayat h.csv.bak var, engel yok, g.csv yok");
    dosya_yaz("h.csv.bak", BAYAT);
    remove("g.csv");
    kontrol("TC-F65", "FR-10", "EP", "gecmis dosyasi yokken kayit basarili", 1,
            oturumu_kaydet(&s, "h.csv", "g.csv"));
    kontrol("TC-F66", "FR-10", "EP", "gecmis dosyasi olusur", 1, dosya_var("g.csv"));
    kontrol("TC-F67", "FR-10", "EP", "basarili kayitta yedek kalmaz", 0,
            dosya_var("h.csv.bak") || dosya_var("g.csv.bak"));
}

int main(void)
{
    bellek_testleri();
    disk_testleri();
    degistirme_testleri();
    yedekleme_testleri();
    sistem_temizle(&s);
    temizle();
    return kalan_test > 0;
}
