#include "islem.h"

#include <string.h>

#include "dosya.h"
#include "hesap.h"
#include "oturum.h"

long ucret_bul(const Hesap *h)
{
    if (strcmp(h->plan, "SP") == 0) {
        return UCRET_SP;
    }
    return UCRET_NP;
}

static void para_kaydi_ekle(Sistem *s, Komut komut, int no, int hedef_no, int kurum, long tutar)
{
    Kayit kayit = {0};
    kayit.komut = komut;
    kayit.hesap_no = no;
    kayit.hedef_no = hedef_no;
    kayit.kurum = kurum;
    kayit.tutar = tutar;
    gecmis_ekle(&s->gecmis, kayit);
}

static Hata hesaptan_dus(Sistem *s, Komut komut, int no, const char *sahip, int kurum, long tutar)
{
    Hesap *h;
    long yeni_bakiye;
    Hata hata;
    if (tutar <= 0) {
        return HATA_TUTAR_SIFIR;
    }
    hata = aktif_hesaba_eris(s, no, sahip, &h);
    if (hata != TAMAM) {
        return hata;
    }
    hata = limit_kontrol(&s->oturum, komut, kurum, tutar);
    if (hata != TAMAM) {
        return hata;
    }
    yeni_bakiye = h->bakiye - tutar - ucret_bul(h);
    if (yeni_bakiye < 0) {
        return HATA_BAKIYE_YETERSIZ;
    }
    if (!gecmis_yer_ac(&s->gecmis)) {
        return HATA_BELLEK;
    }
    h->bakiye = yeni_bakiye;
    h->islem_sayisi++;
    limit_ekle(&s->oturum, komut, kurum, tutar);
    para_kaydi_ekle(s, komut, no, 0, kurum, tutar);
    return TAMAM;
}

Hata para_cek(Sistem *s, int no, const char *sahip, long tutar)
{
    return hesaptan_dus(s, KOMUT_WITHDRAWAL, no, sahip, 0, tutar);
}

Hata fatura_ode(Sistem *s, int no, const char *sahip, int kurum, long tutar)
{
    return hesaptan_dus(s, KOMUT_PAYBILL, no, sahip, kurum, tutar);
}

Hata transfer_yap(Sistem *s, int kaynak_no, const char *sahip, int hedef_no, long tutar)
{
    Hesap *kaynak;
    Hesap *hedef;
    long kaynak_bakiye;
    long hedef_bakiye;
    Hata hata;
    if (tutar <= 0) {
        return HATA_TUTAR_SIFIR;
    }
    if (kaynak_no == hedef_no) {
        return HATA_AYNI_HESAP;
    }
    hata = aktif_hesaba_eris(s, kaynak_no, sahip, &kaynak);
    if (hata != TAMAM) {
        return hata;
    }
    hedef = hesap_bul(s, hedef_no);
    if (hedef == NULL) {
        return HATA_HESAP_YOK;
    }
    if (hedef->yeni) {
        return HATA_YENI_HESAP;
    }
    if (hedef->durum != DURUM_AKTIF) {
        return HATA_PASIF;
    }
    if (hedef->islem_sayisi >= SAYAC_UST_SINIR) {
        return HATA_SAYAC_DOLU;
    }
    hata = limit_kontrol(&s->oturum, KOMUT_TRANSFER, 0, tutar);
    if (hata != TAMAM) {
        return hata;
    }
    kaynak_bakiye = kaynak->bakiye - tutar - ucret_bul(kaynak);
    hedef_bakiye = hedef->bakiye + tutar;
    if (kaynak_bakiye < 0) {
        return HATA_BAKIYE_YETERSIZ;
    }
    if (hedef_bakiye > BAKIYE_UST_SINIR) {
        return HATA_BAKIYE_UST;
    }
    if (!gecmis_yer_ac(&s->gecmis)) {
        return HATA_BELLEK;
    }
    kaynak->bakiye = kaynak_bakiye;
    hedef->bakiye = hedef_bakiye;
    kaynak->islem_sayisi++;
    hedef->islem_sayisi++;
    limit_ekle(&s->oturum, KOMUT_TRANSFER, 0, tutar);
    para_kaydi_ekle(s, KOMUT_TRANSFER, kaynak_no, hedef_no, 0, tutar);
    return TAMAM;
}

Hata para_yatir(Sistem *s, int no, const char *sahip, long tutar)
{
    Hesap *h;
    long yeni_bakiye;
    Hata hata;
    if (tutar <= 0) {
        return HATA_TUTAR_SIFIR;
    }
    hata = aktif_hesaba_eris(s, no, sahip, &h);
    if (hata != TAMAM) {
        return hata;
    }
    yeni_bakiye = h->bakiye + tutar - ucret_bul(h);
    if (yeni_bakiye < 0) {
        return HATA_BAKIYE_YETERSIZ;
    }
    if (yeni_bakiye > BAKIYE_UST_SINIR) {
        return HATA_BAKIYE_UST;
    }
    if (!gecmis_yer_ac(&s->gecmis)) {
        return HATA_BELLEK;
    }
    h->bakiye = yeni_bakiye;
    h->islem_sayisi++;
    para_kaydi_ekle(s, KOMUT_DEPOSIT, no, 0, 0, tutar);
    return TAMAM;
}
