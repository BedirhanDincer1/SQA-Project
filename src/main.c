#include <stdio.h>
#include <string.h>

#include "dogrulama.h"
#include "dosya.h"
#include "hesap.h"
#include "islem.h"
#include "oturum.h"

#define HESAP_DOSYASI "accounts.csv"
#define GECMIS_DOSYASI "transactions.csv"

#define CIKIS_BASARILI 0
#define CIKIS_EKSIK_OTURUM 1
#define CIKIS_DOSYA_HATASI 2

typedef struct {
    char hesap_no[SATIR_BOYU];
    char sahip[SATIR_BOYU];
    char hedef_no[SATIR_BOYU];
    char kurum[SATIR_BOYU];
    char tutar[SATIR_BOYU];
} Girdi;

typedef struct {
    const char *kod;
    const char *aciklama;
} HataBilgisi;

static const HataBilgisi HATALAR[HATA_SAYISI] = {
    {"TAMAM", ""},
    {"GECERSIZ_KOMUT", "Bilinmeyen komut."},
    {"GIRIS_GEREKLI", "Once login yapmalisiniz."},
    {"OTURUM_ACIK", "Zaten acik bir oturum var."},
    {"YETKI_YOK", "Bu komut sadece admin oturumunda kullanilir."},
    {"GECERSIZ_OTURUM_TURU", "Oturum turu standard veya admin olmali."},
    {"GECERSIZ_HESAP_NO", "Hesap numarasi 00001-99999 arasinda 5 rakam olmali."},
    {"GECERSIZ_SAHIP", "Isim 1-20 karakter olmali, virgul ve cift tirnak icermemeli."},
    {"GECERSIZ_KURUM", "Kurum kodu EC, CQ veya FI olmali."},
    {"GECERSIZ_TUTAR", "Tutar rakam ve en fazla iki ondalik hane icermeli."},
    {"TUTAR_SIFIR", "Tutar sifirdan buyuk olmali."},
    {"AYNI_HESAP", "Kaynak ve hedef hesap farkli olmali."},
    {"MUSTERI_YOK", "Bu isimle aktif hesap bulunamadi."},
    {"HESAP_YOK", "Hesap bulunamadi."},
    {"SAHIP_UYUSMUYOR", "Hesap bu musteriye ait degil."},
    {"YENI_HESAP", "Bu oturumda acilan hesap sonraki oturuma kadar kullanilamaz."},
    {"HESAP_PASIF", "Hesap pasif durumda."},
    {"LIMIT_ASILDI", "Oturum limiti asiliyor."},
    {"BAKIYE_YETERSIZ", "Bakiye tutar ve ucret icin yetersiz."},
    {"BAKIYE_UST_SINIR", "Bakiye 99999.99 TL sinirini asiyor."},
    {"HESAP_VAR", "Bu hesap numarasi zaten kullaniliyor."},
    {"NO_SILINMIS", "Bu oturumda silinen numara tekrar kullanilamaz."},
    {"ZATEN_NP", "Hesap zaten NP planinda."},
    {"SAYAC_DOLU", "Hesabin islem sayaci ust sinira ulasti."},
    {"BELLEK_HATASI", "Bellek yetersiz."}
};

static Sistem sistem;

static void hata_yaz(Hata hata)
{
    printf("HATA [%s]: %s\n", HATALAR[hata].kod, HATALAR[hata].aciklama);
}

static int soru_sor(const char *soru, char *cevap)
{
    SatirDurumu durum;
    printf("%s", soru);
    fflush(stdout);
    durum = satir_oku(stdin, cevap, SATIR_BOYU);
    if (durum == SATIR_BOZUK) {
        cevap[0] = '\0';
    }
    return durum != SATIR_BITTI;
}

static int girdileri_al(Komut komut, Girdi *g)
{
    int sahip_gerekli = sistem.oturum.admin;
    int tutar_gerekli = komut <= KOMUT_CREATE;
    if (!soru_sor("Hesap no: ", g->hesap_no)) {
        return 0;
    }
    if (sahip_gerekli && !soru_sor("Hesap sahibi: ", g->sahip)) {
        return 0;
    }
    if (komut == KOMUT_TRANSFER && !soru_sor("Hedef hesap no: ", g->hedef_no)) {
        return 0;
    }
    if (komut == KOMUT_PAYBILL && !soru_sor("Kurum (EC/CQ/FI): ", g->kurum)) {
        return 0;
    }
    if (tutar_gerekli && !soru_sor("Tutar (TL): ", g->tutar)) {
        return 0;
    }
    return 1;
}

static Hata komutu_uygula(Komut komut, const Girdi *g, int *no)
{
    int hedef_no = 0;
    int kurum = 0;
    long tutar = 0;
    Hata hata = hesap_no_coz(g->hesap_no, no);
    if (hata == TAMAM && sistem.oturum.admin) {
        hata = sahip_dogrula(g->sahip);
    }
    if (hata == TAMAM && komut == KOMUT_TRANSFER) {
        hata = hesap_no_coz(g->hedef_no, &hedef_no);
    }
    if (hata == TAMAM && komut == KOMUT_PAYBILL) {
        hata = kurum_coz(g->kurum, &kurum);
    }
    if (hata == TAMAM && komut <= KOMUT_CREATE) {
        hata = tutar_coz(g->tutar, &tutar);
    }
    if (hata != TAMAM) {
        return hata;
    }
    switch (komut) {
    case KOMUT_WITHDRAWAL:
        return para_cek(&sistem, *no, g->sahip, tutar);
    case KOMUT_TRANSFER:
        return transfer_yap(&sistem, *no, g->sahip, hedef_no, tutar);
    case KOMUT_PAYBILL:
        return fatura_ode(&sistem, *no, g->sahip, kurum, tutar);
    case KOMUT_DEPOSIT:
        return para_yatir(&sistem, *no, g->sahip, tutar);
    case KOMUT_CREATE:
        return hesap_olustur(&sistem, *no, g->sahip, tutar);
    case KOMUT_DELETE:
        return hesap_sil(&sistem, *no, g->sahip);
    case KOMUT_DISABLE:
        return hesap_pasiflestir(&sistem, *no, g->sahip);
    default:
        return plan_degistir(&sistem, *no, g->sahip);
    }
}

static void basari_yaz(Komut komut, int no)
{
    const Hesap *h = hesap_bul(&sistem, no);
    printf("OK: %s tamamlandi. Hesap %05d", komut_adi(komut), no);
    if (h != NULL) {
        printf(" bakiye %ld.%02ld TL", h->bakiye / 100, h->bakiye % 100);
    }
    printf("\n");
}

static int eksik_oturum(void)
{
    printf("\nHATA [EKSIK_OTURUM]: Girdi logout oncesi bitti, degisiklikler kaydedilmedi.\n");
    return CIKIS_EKSIK_OTURUM;
}

static int giris_yap(void)
{
    char tur[SATIR_BOYU];
    char sahip[SATIR_BOYU];
    int admin;
    Hata hata = TAMAM;
    if (!soru_sor("Oturum turu (standard/admin): ", tur)) {
        return eksik_oturum();
    }
    admin = strcmp(tur, "admin") == 0;
    if (!admin && strcmp(tur, "standard") != 0) {
        hata_yaz(HATA_OTURUM_TURU);
        return CIKIS_BASARILI;
    }
    if (!admin) {
        if (!soru_sor("Hesap sahibi: ", sahip)) {
            return eksik_oturum();
        }
        hata = sahip_dogrula(sahip);
    }
    if (hata != TAMAM) {
        hata_yaz(hata);
        return CIKIS_BASARILI;
    }
    if (!hesaplari_oku(&sistem, HESAP_DOSYASI)) {
        printf("HATA [DOSYA_OKUNAMADI]: accounts.csv yok veya gecersiz kayit iceriyor.\n");
        return CIKIS_DOSYA_HATASI;
    }
    if (admin) {
        admin_oturumu_ac(&sistem);
    } else {
        hata = standart_oturum_ac(&sistem, sahip);
    }
    if (hata != TAMAM) {
        hata_yaz(hata);
        return CIKIS_BASARILI;
    }
    printf("OK: %s oturumu acildi.\n", tur);
    return CIKIS_BASARILI;
}

static int cikis_yap(void)
{
    if (!oturumu_kaydet(&sistem, HESAP_DOSYASI, GECMIS_DOSYASI)) {
        printf("HATA [DOSYA_YAZILAMADI]: Oturum kaydedilemedi. Dosya eksikse .bak yedegini kullanin.\n");
        return CIKIS_DOSYA_HATASI;
    }
    oturum_kapat(&sistem);
    printf("OK: logout tamamlandi. Dosyalar kaydedildi.\n");
    return CIKIS_BASARILI;
}

static int programi_calistir(void)
{
    char satir[SATIR_BOYU];
    Komut komut;
    Hata hata;
    int no;
    int sonuc;
    while (soru_sor("Komut> ", satir)) {
        Girdi girdi = {0};
        komut = komut_coz(satir);
        hata = komut_izni_kontrol(&sistem.oturum, komut);
        if (hata != TAMAM) {
            hata_yaz(hata);
            continue;
        }
        if (komut == KOMUT_LOGOUT) {
            return cikis_yap();
        }
        if (komut == KOMUT_LOGIN) {
            sonuc = giris_yap();
            if (sonuc != CIKIS_BASARILI) {
                return sonuc;
            }
            continue;
        }
        if (!girdileri_al(komut, &girdi)) {
            return eksik_oturum();
        }
        hata = komutu_uygula(komut, &girdi, &no);
        if (hata != TAMAM) {
            hata_yaz(hata);
        } else {
            basari_yaz(komut, no);
        }
    }
    return eksik_oturum();
}

int main(void)
{
    int sonuc = programi_calistir();
    sistem_temizle(&sistem);
    return sonuc;
}
