#include "dosya.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include "dogrulama.h"

#define ALAN_SAYISI 6
#define YOL_BOYU 512
#define HESAP_BASLIGI "account_id,owner,status,balance,plan,transaction_count"
#define GECMIS_BASLIGI "command,account_id,target_id,owner,amount,company"

SatirDurumu satir_oku(FILE *dosya, char *satir, int boy)
{
    int c;
    int n = 0;
    int bozuk = 0;
    int okunan = 0;
    while ((c = fgetc(dosya)) != EOF && c != '\n') {
        okunan = 1;
        if (c == '\0' || n >= boy - 1) {
            bozuk = 1;
        } else {
            satir[n++] = (char)c;
        }
    }
    if (n > 0 && satir[n - 1] == '\r') {
        n--;
    }
    satir[n] = '\0';
    if (c == EOF && !okunan) {
        return SATIR_BITTI;
    }
    return bozuk ? SATIR_BOZUK : SATIR_TAMAM;
}

void sistem_temizle(Sistem *s)
{
    free(s->gecmis.kayitlar);
    memset(s, 0, sizeof(*s));
}

static int alanlara_ayir(char *satir, char *alanlar[ALAN_SAYISI])
{
    int adet = 1;
    char *p;
    alanlar[0] = satir;
    for (p = satir; *p != '\0'; p++) {
        if (*p == ',') {
            *p = '\0';
            if (adet < ALAN_SAYISI) {
                alanlar[adet] = p + 1;
            }
            adet++;
        }
    }
    return adet;
}

static int bakiye_coz(const char *metin, long *bakiye)
{
    size_t uzunluk = strlen(metin);
    if (uzunluk < 4 || metin[uzunluk - 3] != '.') {
        return 0;
    }
    return tutar_coz(metin, bakiye) == TAMAM && *bakiye <= BAKIYE_UST_SINIR;
}

static int sayac_coz(const char *metin, long *sayac)
{
    size_t uzunluk = strlen(metin);
    if (uzunluk == 0 || uzunluk > 9 || strspn(metin, "0123456789") != uzunluk) {
        return 0;
    }
    *sayac = atol(metin);
    return 1;
}

static int hesap_kaydi_coz(Sistem *s, char *satir)
{
    char *alan[ALAN_SAYISI];
    int no;
    Hesap *h;
    if (alanlara_ayir(satir, alan) != ALAN_SAYISI) {
        return 0;
    }
    if (hesap_no_coz(alan[0], &no) != TAMAM || sahip_dogrula(alan[1]) != TAMAM) {
        return 0;
    }
    if (strcmp(alan[2], "A") != 0 && strcmp(alan[2], "D") != 0) {
        return 0;
    }
    if (strcmp(alan[4], "SP") != 0 && strcmp(alan[4], "NP") != 0) {
        return 0;
    }
    h = &s->hesaplar[no];
    if (h->durum != DURUM_YOK) {
        return 0;
    }
    if (!bakiye_coz(alan[3], &h->bakiye) || !sayac_coz(alan[5], &h->islem_sayisi)) {
        return 0;
    }
    strcpy(h->sahip, alan[1]);
    h->durum = alan[2][0];
    strcpy(h->plan, alan[4]);
    return 1;
}

int hesaplari_oku(Sistem *s, const char *yol)
{
    char satir[SATIR_BOYU];
    SatirDurumu durum;
    int gecerli;
    FILE *dosya = fopen(yol, "rb");
    if (dosya == NULL) {
        return 0;
    }
    sistem_temizle(s);
    durum = satir_oku(dosya, satir, SATIR_BOYU);
    gecerli = durum == SATIR_TAMAM && strcmp(satir, HESAP_BASLIGI) == 0;
    while (gecerli && (durum = satir_oku(dosya, satir, SATIR_BOYU)) != SATIR_BITTI) {
        gecerli = durum == SATIR_TAMAM && hesap_kaydi_coz(s, satir);
    }
    if (ferror(dosya)) {
        gecerli = 0;
    }
    fclose(dosya);
    return gecerli;
}

int gecmis_yer_ac(Gecmis *gecmis)
{
    int yeni_kapasite;
    Kayit *yeni;
    if (gecmis->adet < gecmis->kapasite) {
        return 1;
    }
    yeni_kapasite = gecmis->kapasite == 0 ? 16 : gecmis->kapasite * 2;
    yeni = realloc(gecmis->kayitlar, (size_t)yeni_kapasite * sizeof(Kayit));
    if (yeni == NULL) {
        return 0;
    }
    gecmis->kayitlar = yeni;
    gecmis->kapasite = yeni_kapasite;
    return 1;
}

void gecmis_ekle(Gecmis *gecmis, Kayit kayit)
{
    gecmis->kayitlar[gecmis->adet] = kayit;
    gecmis->adet++;
}

static int dosyayi_kapat(FILE *dosya)
{
    int hatali = ferror(dosya);
    return fclose(dosya) == 0 && !hatali;
}

int hesaplari_yaz(const Sistem *s, const char *yol)
{
    int no;
    const Hesap *h;
    FILE *dosya = fopen(yol, "wb");
    if (dosya == NULL) {
        return 0;
    }
    fprintf(dosya, "%s\n", HESAP_BASLIGI);
    for (no = 1; no < HESAP_DIZI_BOYU; no++) {
        h = &s->hesaplar[no];
        if (h->durum == DURUM_AKTIF || h->durum == DURUM_PASIF) {
            fprintf(dosya, "%05d,%s,%c,%ld.%02ld,%s,%ld\n", no, h->sahip, h->durum,
                    h->bakiye / 100, h->bakiye % 100, h->plan, h->islem_sayisi);
        }
    }
    return dosyayi_kapat(dosya);
}

int gecmisi_yaz(const Gecmis *gecmis, const char *yol)
{
    int i;
    const Kayit *k;
    FILE *dosya = fopen(yol, "wb");
    if (dosya == NULL) {
        return 0;
    }
    fprintf(dosya, "%s\n", GECMIS_BASLIGI);
    for (i = 0; i < gecmis->adet; i++) {
        k = &gecmis->kayitlar[i];
        fprintf(dosya, "%s,%05d,", komut_adi(k->komut), k->hesap_no);
        if (k->komut == KOMUT_TRANSFER) {
            fprintf(dosya, "%05d", k->hedef_no);
        }
        fprintf(dosya, ",%s,", k->sahip);
        if (k->komut <= KOMUT_CREATE) {
            fprintf(dosya, "%ld.%02ld", k->tutar / 100, k->tutar % 100);
        }
        fprintf(dosya, ",%s\n", k->komut == KOMUT_PAYBILL ? kurum_adi(k->kurum) : "");
    }
    return dosyayi_kapat(dosya);
}

static void yedegi_geri_al(const char *yedek, const char *asil)
{
    remove(asil);
    rename(yedek, asil);
}

static int yedekle(const char *asil, const char *yedek)
{
    if (remove(yedek) != 0 && errno != ENOENT) {
        return 0;
    }
    if (rename(asil, yedek) != 0 && errno != ENOENT) {
        return 0;
    }
    return 1;
}

static int dosyayi_degistir(const char *gecici, const char *asil, const char *yedek)
{
    if (!yedekle(asil, yedek)) {
        return 0;
    }
    if (rename(gecici, asil) != 0) {
        yedegi_geri_al(yedek, asil);
        return 0;
    }
    return 1;
}

int oturumu_kaydet(const Sistem *s, const char *hesap_yolu, const char *gecmis_yolu)
{
    char gecici_hesap[YOL_BOYU];
    char gecici_gecmis[YOL_BOYU];
    char yedek_hesap[YOL_BOYU];
    char yedek_gecmis[YOL_BOYU];
    int basarili;
    snprintf(gecici_hesap, sizeof(gecici_hesap), "%s.tmp", hesap_yolu);
    snprintf(gecici_gecmis, sizeof(gecici_gecmis), "%s.tmp", gecmis_yolu);
    snprintf(yedek_hesap, sizeof(yedek_hesap), "%s.bak", hesap_yolu);
    snprintf(yedek_gecmis, sizeof(yedek_gecmis), "%s.bak", gecmis_yolu);
    basarili = hesaplari_yaz(s, gecici_hesap) && gecmisi_yaz(&s->gecmis, gecici_gecmis);
    if (basarili) {
        basarili = dosyayi_degistir(gecici_gecmis, gecmis_yolu, yedek_gecmis);
        if (basarili && !dosyayi_degistir(gecici_hesap, hesap_yolu, yedek_hesap)) {
            yedegi_geri_al(yedek_gecmis, gecmis_yolu);
            basarili = 0;
        }
    }
    remove(gecici_hesap);
    remove(gecici_gecmis);
    if (basarili) {
        remove(yedek_hesap);
        remove(yedek_gecmis);
    }
    return basarili;
}
