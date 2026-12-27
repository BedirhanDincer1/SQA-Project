#include "hesap.h"

#include <string.h>

#include "dosya.h"

Hesap *hesap_bul(Sistem *s, int no)
{
    Hesap *h = &s->hesaplar[no];
    if (h->durum == DURUM_AKTIF || h->durum == DURUM_PASIF) {
        return h;
    }
    return NULL;
}

Hata hesaba_eris(Sistem *s, int no, const char *sahip, Hesap **sonuc)
{
    const char *beklenen_sahip = s->oturum.admin ? sahip : s->oturum.sahip;
    Hesap *h = hesap_bul(s, no);
    if (h == NULL) {
        return HATA_HESAP_YOK;
    }
    if (strcmp(h->sahip, beklenen_sahip) != 0) {
        return HATA_SAHIP_UYUSMUYOR;
    }
    if (h->yeni) {
        return HATA_YENI_HESAP;
    }
    *sonuc = h;
    return TAMAM;
}

Hata aktif_hesaba_eris(Sistem *s, int no, const char *sahip, Hesap **sonuc)
{
    Hata hata = hesaba_eris(s, no, sahip, sonuc);
    if (hata != TAMAM) {
        return hata;
    }
    if ((*sonuc)->durum != DURUM_AKTIF) {
        return HATA_PASIF;
    }
    if ((*sonuc)->islem_sayisi >= SAYAC_UST_SINIR) {
        return HATA_SAYAC_DOLU;
    }
    return TAMAM;
}

static void yonetim_kaydi_ekle(Sistem *s, Komut komut, int no)
{
    Kayit kayit = {0};
    kayit.komut = komut;
    kayit.hesap_no = no;
    gecmis_ekle(&s->gecmis, kayit);
}

Hata hesap_olustur(Sistem *s, int no, const char *sahip, long bakiye)
{
    Kayit kayit = {0};
    Hesap *h = &s->hesaplar[no];
    if (h->durum == DURUM_SILINDI) {
        return HATA_NO_SILINMIS;
    }
    if (h->durum != DURUM_YOK) {
        return HATA_HESAP_VAR;
    }
    if (bakiye > BAKIYE_UST_SINIR) {
        return HATA_BAKIYE_UST;
    }
    if (!gecmis_yer_ac(&s->gecmis)) {
        return HATA_BELLEK;
    }
    strcpy(h->sahip, sahip);
    strcpy(h->plan, "SP");
    h->durum = DURUM_AKTIF;
    h->bakiye = bakiye;
    h->islem_sayisi = 1;
    h->yeni = 1;
    kayit.komut = KOMUT_CREATE;
    kayit.hesap_no = no;
    kayit.tutar = bakiye;
    strcpy(kayit.sahip, sahip);
    gecmis_ekle(&s->gecmis, kayit);
    return TAMAM;
}

Hata hesap_sil(Sistem *s, int no, const char *sahip)
{
    Hesap *h;
    Hata hata = hesaba_eris(s, no, sahip, &h);
    if (hata != TAMAM) {
        return hata;
    }
    if (!gecmis_yer_ac(&s->gecmis)) {
        return HATA_BELLEK;
    }
    h->durum = DURUM_SILINDI;
    yonetim_kaydi_ekle(s, KOMUT_DELETE, no);
    return TAMAM;
}

Hata hesap_pasiflestir(Sistem *s, int no, const char *sahip)
{
    Hesap *h;
    Hata hata = aktif_hesaba_eris(s, no, sahip, &h);
    if (hata != TAMAM) {
        return hata;
    }
    if (!gecmis_yer_ac(&s->gecmis)) {
        return HATA_BELLEK;
    }
    h->durum = DURUM_PASIF;
    h->islem_sayisi++;
    yonetim_kaydi_ekle(s, KOMUT_DISABLE, no);
    return TAMAM;
}

Hata plan_degistir(Sistem *s, int no, const char *sahip)
{
    Hesap *h;
    Hata hata = aktif_hesaba_eris(s, no, sahip, &h);
    if (hata != TAMAM) {
        return hata;
    }
    if (strcmp(h->plan, "NP") == 0) {
        return HATA_ZATEN_NP;
    }
    if (!gecmis_yer_ac(&s->gecmis)) {
        return HATA_BELLEK;
    }
    strcpy(h->plan, "NP");
    h->islem_sayisi++;
    yonetim_kaydi_ekle(s, KOMUT_CHANGEPLAN, no);
    return TAMAM;
}
