#include "../src/oturum.h"
#include "test_araci.h"

static Sistem s;

static void hazirla(void)
{
    memset(&s, 0, sizeof(s));
    strcpy(onkosul, "Ahmet 00001 aktif, Ayse 00003 pasif; gruptaki onceki adimlar uygulanmis");
    strcpy(s.hesaplar[1].sahip, "Ahmet");
    s.hesaplar[1].durum = DURUM_AKTIF;
    strcpy(s.hesaplar[3].sahip, "Ayse");
    s.hesaplar[3].durum = DURUM_PASIF;
}

static void giris_testleri(void)
{
    hazirla();
    kontrol("TC-O01", "FR-01", "EP", "aktif hesabi olan girer", TAMAM, standart_oturum_ac(&s, "Ahmet"));
    kontrol("TC-O02", "FR-01", "EP", "oturum acik isaretlenir", 1, s.oturum.acik);
    kontrol("TC-O03", "FR-01", "EP", "standart oturum admin degil", 0, s.oturum.admin);
    hazirla();
    kontrol("TC-O04", "FR-01", "EP", "sadece pasif hesabi olan giremez", HATA_MUSTERI_YOK,
            standart_oturum_ac(&s, "Ayse"));
    kontrol("TC-O05", "FR-01", "EP", "basarisiz giriste oturum kapali", 0, s.oturum.acik);
    kontrol("TC-O06", "GR-01", "EP", "buyuk kucuk harf duyarli", HATA_MUSTERI_YOK,
            standart_oturum_ac(&s, "ahmet"));
}

static void izin_testleri(void)
{
    hazirla();
    kontrol("TC-O10", "FR-01", "Karar", "giris oncesi login serbest", TAMAM,
            komut_izni_kontrol(&s.oturum, KOMUT_LOGIN));
    kontrol("TC-O11", "FR-01", "Karar", "giris oncesi logout yasak", HATA_GIRIS_GEREKLI,
            komut_izni_kontrol(&s.oturum, KOMUT_LOGOUT));
    kontrol("TC-O12", "GR-06", "Karar", "bilinmeyen komut once gelir", HATA_KOMUT,
            komut_izni_kontrol(&s.oturum, KOMUT_YOK));
    standart_oturum_ac(&s, "Ahmet");
    kontrol("TC-O13", "FR-01", "Karar", "ikinci login yasak", HATA_OTURUM_ACIK,
            komut_izni_kontrol(&s.oturum, KOMUT_LOGIN));
    kontrol("TC-O14", "FR-05", "BVA", "standart deposit yapabilir", TAMAM,
            komut_izni_kontrol(&s.oturum, KOMUT_DEPOSIT));
    kontrol("TC-O15", "FR-06", "BVA", "standart create yapamaz", HATA_YETKI,
            komut_izni_kontrol(&s.oturum, KOMUT_CREATE));
    kontrol("TC-O16", "FR-09", "EP", "standart changeplan yapamaz", HATA_YETKI,
            komut_izni_kontrol(&s.oturum, KOMUT_CHANGEPLAN));
    admin_oturumu_ac(&s);
    kontrol("TC-O17", "FR-06", "EP", "admin create yapabilir", TAMAM,
            komut_izni_kontrol(&s.oturum, KOMUT_CREATE));
}

static void limit_testleri(void)
{
    hazirla();
    standart_oturum_ac(&s, "Ahmet");
    limit_ekle(&s.oturum, KOMUT_WITHDRAWAL, 0, 20000);
    kontrol("TC-O20", "GR-04", "BVA", "cekim toplami 499.99", TAMAM,
            limit_kontrol(&s.oturum, KOMUT_WITHDRAWAL, 0, 29999));
    kontrol("TC-O21", "GR-04", "BVA", "cekim toplami 500.00", TAMAM,
            limit_kontrol(&s.oturum, KOMUT_WITHDRAWAL, 0, 30000));
    kontrol("TC-O22", "GR-04", "BVA", "cekim toplami 500.01", HATA_LIMIT,
            limit_kontrol(&s.oturum, KOMUT_WITHDRAWAL, 0, 30001));
    limit_ekle(&s.oturum, KOMUT_TRANSFER, 0, 60000);
    kontrol("TC-O23", "GR-04", "BVA", "transfer toplami 1000.00", TAMAM,
            limit_kontrol(&s.oturum, KOMUT_TRANSFER, 0, 40000));
    kontrol("TC-O24", "GR-04", "BVA", "transfer toplami 1000.01", HATA_LIMIT,
            limit_kontrol(&s.oturum, KOMUT_TRANSFER, 0, 40001));
    limit_ekle(&s.oturum, KOMUT_PAYBILL, 0, 200000);
    kontrol("TC-O25", "GR-04", "BVA", "EC toplami 2000.01", HATA_LIMIT,
            limit_kontrol(&s.oturum, KOMUT_PAYBILL, 0, 1));
    kontrol("TC-O32", "GR-04", "BVA", "CQ toplami 1999.99", TAMAM,
            limit_kontrol(&s.oturum, KOMUT_PAYBILL, 1, 199999));
    kontrol("TC-O26", "GR-04", "BVA", "CQ ayri sayilir", TAMAM,
            limit_kontrol(&s.oturum, KOMUT_PAYBILL, 1, 200000));
    kontrol("TC-O27", "GR-04", "EP", "deposit limitsiz", TAMAM,
            limit_kontrol(&s.oturum, KOMUT_DEPOSIT, 0, 9999999));
    limit_ekle(&s.oturum, KOMUT_DEPOSIT, 0, 5000);
    kontrol("TC-O31", "GR-04", "Karar", "deposit hicbir toplami artirmaz", 280000,
            s.oturum.cekim_toplami + s.oturum.transfer_toplami + s.oturum.fatura_toplami[0]);
    oturum_kapat(&s);
    kontrol("TC-O28", "FR-10", "EP", "logout sayaclari sifirlar", 0,
            s.oturum.cekim_toplami + s.oturum.transfer_toplami + s.oturum.fatura_toplami[0]);
    admin_oturumu_ac(&s);
    limit_ekle(&s.oturum, KOMUT_WITHDRAWAL, 0, 60000);
    kontrol("TC-O29", "GR-04", "EP", "admin limitten muaf", TAMAM,
            limit_kontrol(&s.oturum, KOMUT_WITHDRAWAL, 0, 60000));
}

int main(void)
{
    giris_testleri();
    izin_testleri();
    limit_testleri();
    return kalan_test > 0;
}
