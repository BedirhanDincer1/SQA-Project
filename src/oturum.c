#include "oturum.h"

#include <string.h>

Hata standart_oturum_ac(Sistem *s, const char *sahip)
{
    int no;
    for (no = 1; no < HESAP_DIZI_BOYU; no++) {
        if (s->hesaplar[no].durum == DURUM_AKTIF &&
            strcmp(s->hesaplar[no].sahip, sahip) == 0) {
            memset(&s->oturum, 0, sizeof(s->oturum));
            strcpy(s->oturum.sahip, sahip);
            s->oturum.acik = 1;
            return TAMAM;
        }
    }
    return HATA_MUSTERI_YOK;
}

void admin_oturumu_ac(Sistem *s)
{
    memset(&s->oturum, 0, sizeof(s->oturum));
    s->oturum.acik = 1;
    s->oturum.admin = 1;
}

void oturum_kapat(Sistem *s)
{
    memset(&s->oturum, 0, sizeof(s->oturum));
}

Hata komut_izni_kontrol(const Oturum *oturum, Komut komut)
{
    if (komut == KOMUT_YOK) {
        return HATA_KOMUT;
    }
    if (!oturum->acik && komut != KOMUT_LOGIN) {
        return HATA_GIRIS_GEREKLI;
    }
    if (oturum->acik && komut == KOMUT_LOGIN) {
        return HATA_OTURUM_ACIK;
    }
    if (!oturum->admin && komut >= KOMUT_CREATE) {
        return HATA_YETKI;
    }
    return TAMAM;
}

Hata limit_kontrol(const Oturum *oturum, Komut komut, int kurum, long tutar)
{
    long toplam;
    long limit;
    if (oturum->admin) {
        return TAMAM;
    }
    switch (komut) {
    case KOMUT_WITHDRAWAL:
        toplam = oturum->cekim_toplami;
        limit = CEKIM_LIMITI;
        break;
    case KOMUT_TRANSFER:
        toplam = oturum->transfer_toplami;
        limit = TRANSFER_LIMITI;
        break;
    case KOMUT_PAYBILL:
        toplam = oturum->fatura_toplami[kurum];
        limit = FATURA_LIMITI;
        break;
    default:
        return TAMAM;
    }
    if (toplam + tutar > limit) {
        return HATA_LIMIT;
    }
    return TAMAM;
}

void limit_ekle(Oturum *oturum, Komut komut, int kurum, long tutar)
{
    if (oturum->admin) {
        return;
    }
    if (komut == KOMUT_WITHDRAWAL) {
        oturum->cekim_toplami += tutar;
    } else if (komut == KOMUT_TRANSFER) {
        oturum->transfer_toplami += tutar;
    } else if (komut == KOMUT_PAYBILL) {
        oturum->fatura_toplami[kurum] += tutar;
    }
}
