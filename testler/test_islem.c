#include "../src/dosya.h"
#include "../src/islem.h"
#include "../src/oturum.h"
#include "test_araci.h"

static Sistem s;

static void hesap_koy(int no, const char *sahip, char durum, long bakiye, const char *plan)
{
    Hesap *h = &s.hesaplar[no];
    strcpy(h->sahip, sahip);
    strcpy(h->plan, plan);
    h->durum = durum;
    h->bakiye = bakiye;
}

static void hazirla(long ahmet_bakiyesi)
{
    sistem_temizle(&s);
    snprintf(onkosul, sizeof(onkosul),
             "Ahmet 00001 SP %ld.%02ld TL, Mehmet 00002 NP 300.00 TL, Ayse 00003 pasif; Ahmet oturumu; "
             "gruptaki onceki adimlar uygulanmis",
             ahmet_bakiyesi / 100, ahmet_bakiyesi % 100);
    hesap_koy(1, "Ahmet", DURUM_AKTIF, ahmet_bakiyesi, "SP");
    hesap_koy(2, "Mehmet", DURUM_AKTIF, 30000, "NP");
    hesap_koy(3, "Ayse", DURUM_PASIF, 5000, "SP");
    standart_oturum_ac(&s, "Ahmet");
}

static void cekim_testleri(void)
{
    hazirla(50005);
    kontrol("TC-I01", "FR-02,GR-05", "BVA", "500.05 bakiyeden 500 cekilir", TAMAM,
            para_cek(&s, 1, "", 50000));
    kontrol("TC-I02", "GR-05", "BVA", "bakiye tam sifir kalir", 0, s.hesaplar[1].bakiye);
    hazirla(50006);
    kontrol("TC-I26", "GR-05", "BVA", "500.06 bakiyeden 500 cekilir", TAMAM, para_cek(&s, 1, "", 50000));
    hazirla(50004);
    kontrol("TC-I03", "GR-05", "BVA", "500.04 bakiyeden 500 cekilmez", HATA_BAKIYE_YETERSIZ,
            para_cek(&s, 1, "", 50000));
    kontrol("TC-I04", "GR-06", "BVA", "red sonrasi bakiye ayni", 50004, s.hesaplar[1].bakiye);
    kontrol("TC-I05", "GR-06", "EP", "red sonrasi limit sayaci ayni", 0, s.oturum.cekim_toplami);
    kontrol("TC-I06", "GR-02", "BVA", "sifir tutar red", HATA_TUTAR_SIFIR, para_cek(&s, 1, "", 0));
    kontrol("TC-I07", "FR-01", "EP", "baskasinin hesabi red", HATA_SAHIP_UYUSMUYOR,
            para_cek(&s, 2, "Mehmet", 100));
    kontrol("TC-I08", "FR-02", "EP", "olmayan hesap red", HATA_HESAP_YOK, para_cek(&s, 9, "", 100));
}

static void transfer_testleri(void)
{
    hazirla(10005);
    kontrol("TC-I09", "FR-03,GR-05", "BVA", "transfer bakiyeyi sifira indirebilir", TAMAM,
            transfer_yap(&s, 1, "", 2, 10000));
    hazirla(150000);
    kontrol("TC-I10", "FR-03", "EP", "transfer kabul", TAMAM, transfer_yap(&s, 1, "", 2, 10000));
    kontrol("TC-I11", "FR-03,GR-05", "EP", "kaynaktan tutar ve ucret duser", 139995, s.hesaplar[1].bakiye);
    kontrol("TC-I12", "FR-03", "EP", "hedefe tam tutar gecer", 40000, s.hesaplar[2].bakiye);
    kontrol("TC-I13", "FS-02", "EP", "iki hesabin sayaci da artar", 2,
            s.hesaplar[1].islem_sayisi + s.hesaplar[2].islem_sayisi);
    kontrol("TC-I14", "FR-03", "EP", "ayni hesaba transfer red", HATA_AYNI_HESAP,
            transfer_yap(&s, 1, "", 1, 100));
    kontrol("TC-I15", "GR-03", "EP", "pasif hedef red", HATA_PASIF, transfer_yap(&s, 1, "", 3, 100));
    kontrol("TC-I16", "FR-03", "EP", "olmayan hedef red", HATA_HESAP_YOK, transfer_yap(&s, 1, "", 9, 100));
    s.hesaplar[2].bakiye = 9999900;
    kontrol("TC-I17", "GR-03", "BVA", "hedef 100000.00 olamaz", HATA_BAKIYE_UST,
            transfer_yap(&s, 1, "", 2, 100));
    kontrol("TC-I18", "GR-03", "BVA", "hedef 99999.99 olabilir", TAMAM, transfer_yap(&s, 1, "", 2, 99));
    kontrol("TC-I19", "GR-02", "BVA", "sifir transfer red", HATA_TUTAR_SIFIR, transfer_yap(&s, 1, "", 2, 0));
}

static void yatirma_testleri(void)
{
    hazirla(0);
    kontrol("TC-I20", "FR-05,GR-05", "BVA", "0.04 yatirma ucreti karsilamaz", HATA_BAKIYE_YETERSIZ,
            para_yatir(&s, 1, "", 4));
    kontrol("TC-I21", "FR-05,GR-05", "BVA", "0.05 yatirma bakiyeyi 0 birakir", TAMAM,
            para_yatir(&s, 1, "", 5));
    hazirla(9999900);
    kontrol("TC-I22", "FR-05,GR-03", "BVA", "ucret sonrasi 100000.00 red", HATA_BAKIYE_UST,
            para_yatir(&s, 1, "", 105));
    kontrol("TC-I25", "FR-05,GR-03", "BVA", "ucret sonrasi 99999.98 kabul edilir", TAMAM,
            para_yatir(&s, 1, "", 103));
    hazirla(9999900);
    kontrol("TC-I23", "FR-05,GR-03", "BVA", "ucret sonrasi 99999.99 kabul", TAMAM,
            para_yatir(&s, 1, "", 104));
    kontrol("TC-I24", "GR-02", "BVA", "sifir yatirma red", HATA_TUTAR_SIFIR, para_yatir(&s, 1, "", 0));
}

static void fatura_testleri(void)
{
    hazirla(500000);
    kontrol("TC-I30", "FR-04", "EP", "fatura odenir", TAMAM, fatura_ode(&s, 1, "", 0, 200000));
    kontrol("TC-I31", "GR-04", "BVA", "ayni kurumda limit dolu", HATA_LIMIT, fatura_ode(&s, 1, "", 0, 1));
    kontrol("TC-I32", "GR-04", "EP", "diger kurumun limiti ayri", TAMAM, fatura_ode(&s, 1, "", 2, 200000));
    kontrol("TC-I33", "GR-05", "EP", "iki fatura ucreti toplam 0.10", 99990, s.hesaplar[1].bakiye);
    kontrol("TC-I34", "GR-05", "EP", "NP ucreti 0.10", UCRET_NP, ucret_bul(&s.hesaplar[2]));
}

static void transfer_yol_testleri(void)
{
    hazirla(150000);
    kontrol("TC-I50", "FR-01,FR-03", "Yol", "baskasinin hesabindan transfer red", HATA_SAHIP_UYUSMUYOR,
            transfer_yap(&s, 2, "", 1, 100));
    kontrol("TC-I51", "FR-03,GR-04", "Yol", "transfer limiti asilir", HATA_LIMIT, transfer_yap(&s, 1, "", 2, 100001));
    s.hesaplar[2].yeni = 1;
    kontrol("TC-I53", "FR-06", "Yol", "yeni hesaba transfer red", HATA_YENI_HESAP, transfer_yap(&s, 1, "", 2, 100));
    hazirla(10004);
    kontrol("TC-I52", "FR-03,GR-05", "BVA", "transfer icin 0.01 eksik", HATA_BAKIYE_YETERSIZ,
            transfer_yap(&s, 1, "", 2, 10000));
    kontrol("TC-I54", "GR-06", "EP", "red sonrasi hedef bakiye ayni", 30000, s.hesaplar[2].bakiye);
}

static void sayac_testleri(void)
{
    hazirla(150000);
    s.hesaplar[1].islem_sayisi = SAYAC_UST_SINIR - 1;
    kontrol("TC-I55", "FS-02", "BVA", "sayac 999999998 iken islem kabul", TAMAM, para_yatir(&s, 1, "", 100));
    kontrol("TC-I56", "FS-02", "Hata testi", "sayac 999999999 iken islem red", HATA_SAYAC_DOLU,
            para_yatir(&s, 1, "", 100));
    hazirla(150000);
    s.hesaplar[2].islem_sayisi = SAYAC_UST_SINIR;
    kontrol("TC-I57", "FS-02", "Hata testi", "hedef sayaci doluysa transfer red", HATA_SAYAC_DOLU,
            transfer_yap(&s, 1, "", 2, 100));
}

int main(void)
{
    cekim_testleri();
    transfer_testleri();
    yatirma_testleri();
    fatura_testleri();
    transfer_yol_testleri();
    sayac_testleri();
    sistem_temizle(&s);
    return kalan_test > 0;
}
