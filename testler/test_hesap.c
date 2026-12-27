#include "../src/dosya.h"
#include "../src/hesap.h"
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

static void hazirla(void)
{
    sistem_temizle(&s);
    strcpy(onkosul, "Ahmet 00001 SP, Mehmet 00002 NP, Ayse 00003 pasif; admin oturumu; gruptaki onceki adimlar uygulanmis");
    hesap_koy(1, "Ahmet", DURUM_AKTIF, 150000, "SP");
    hesap_koy(2, "Mehmet", DURUM_AKTIF, 30000, "NP");
    hesap_koy(3, "Ayse", DURUM_PASIF, 5000, "SP");
    admin_oturumu_ac(&s);
}

static void olusturma_testleri(void)
{
    hazirla();
    kontrol("TC-H01", "FR-06", "BVA", "sifir bakiyeyle acilir", TAMAM, hesap_olustur(&s, 10, "Can", 0));
    kontrol("TC-H02", "FS-02", "EP", "yeni hesabin sayaci 1", 1, s.hesaplar[10].islem_sayisi);
    kontrol("TC-H03", "FR-06", "EP", "yeni hesap SP planinda", 0, strcmp(s.hesaplar[10].plan, "SP"));
    kontrol("TC-H04", "FR-06", "EP", "ayni no tekrar acilmaz", HATA_HESAP_VAR,
            hesap_olustur(&s, 1, "Can", 0));
    kontrol("TC-H05", "GR-03", "BVA", "99999.99 baslangic kabul", TAMAM,
            hesap_olustur(&s, 11, "Can", 9999999));
    kontrol("TC-H06", "GR-03", "BVA", "100000.00 baslangic red", HATA_BAKIYE_UST,
            hesap_olustur(&s, 12, "Can", 10000000));
    kontrol("TC-H07", "FR-06", "EP", "yeni hesap silinemez", HATA_YENI_HESAP, hesap_sil(&s, 10, "Can"));
    kontrol("TC-H08", "FR-06", "EP", "pasif hesabin nosu da dolu", HATA_HESAP_VAR,
            hesap_olustur(&s, 3, "Can", 0));
}

static void silme_testleri(void)
{
    hazirla();
    kontrol("TC-H10", "FR-07", "EP", "aktif hesap silinir", TAMAM, hesap_sil(&s, 1, "Ahmet"));
    kontrol("TC-H11", "FR-07", "EP", "silinen hesap bulunmaz", 1, hesap_bul(&s, 1) == NULL);
    kontrol("TC-H12", "FR-07", "EP", "silinen no tekrar kullanilmaz", HATA_NO_SILINMIS,
            hesap_olustur(&s, 1, "Can", 0));
    kontrol("TC-H13", "FR-07", "EP", "pasif hesap silinir", TAMAM, hesap_sil(&s, 3, "Ayse"));
    kontrol("TC-H14", "FR-07", "EP", "yanlis sahip", HATA_SAHIP_UYUSMUYOR, hesap_sil(&s, 2, "Ahmet"));
    kontrol("TC-H15", "FR-07", "EP", "olmayan hesap", HATA_HESAP_YOK, hesap_sil(&s, 50, "Ahmet"));
}

static void pasif_ve_plan_testleri(void)
{
    hazirla();
    kontrol("TC-H20", "FR-08", "EP", "aktif hesap pasiflesir", TAMAM, hesap_pasiflestir(&s, 1, "Ahmet"));
    kontrol("TC-H21", "FR-08", "Cikti", "durum D olur", DURUM_PASIF, s.hesaplar[1].durum);
    kontrol("TC-H22", "FS-02", "EP", "disable sayaci artirir", 1, s.hesaplar[1].islem_sayisi);
    kontrol("TC-H23", "FR-08", "EP", "pasif hesap tekrar pasiflesmez", HATA_PASIF,
            hesap_pasiflestir(&s, 1, "Ahmet"));
    hazirla();
    kontrol("TC-H24", "FR-09", "EP", "SP plani NP olur", TAMAM, plan_degistir(&s, 1, "Ahmet"));
    kontrol("TC-H25", "FR-09", "Cikti", "plan NP yazilir", 0, strcmp(s.hesaplar[1].plan, "NP"));
    kontrol("TC-H26", "FS-02", "EP", "changeplan sayaci artirir", 1, s.hesaplar[1].islem_sayisi);
    kontrol("TC-H27", "FR-09", "EP", "tekrar degisim red", HATA_ZATEN_NP, plan_degistir(&s, 1, "Ahmet"));
    kontrol("TC-H28", "FR-09", "EP", "pasif hesabin plani degismez", HATA_PASIF, plan_degistir(&s, 3, "Ayse"));
    kontrol("TC-H29", "GR-06", "EP", "red sonrasi gecmis ayni", 1, s.gecmis.adet);
}

static void sahip_ve_sinir_testleri(void)
{
    hazirla();
    kontrol("TC-H36", "FR-08", "EP", "disable yanlis sahip red", HATA_SAHIP_UYUSMUYOR,
            hesap_pasiflestir(&s, 1, "Mehmet"));
    kontrol("TC-H37", "FR-09", "EP", "changeplan yanlis sahip red", HATA_SAHIP_UYUSMUYOR,
            plan_degistir(&s, 1, "Mehmet"));
    s.hesaplar[1].islem_sayisi = SAYAC_UST_SINIR;
    kontrol("TC-H34", "FS-02", "Hata testi", "sayac doluysa disable red", HATA_SAYAC_DOLU,
            hesap_pasiflestir(&s, 1, "Ahmet"));
    kontrol("TC-H38", "FS-02,FR-07", "BVA", "sayac doluysa da silinebilir", TAMAM, hesap_sil(&s, 1, "Ahmet"));
}

static void sonraki_oturum_testi(void)
{
    hazirla();
    hesap_olustur(&s, 10, "Can", 500);
    hesaplari_yaz(&s, "birim_test.csv");
    hesaplari_oku(&s, "birim_test.csv");
    remove("birim_test.csv");
    admin_oturumu_ac(&s);
    kontrol("TC-H35", "FR-06", "EP", "acilan hesap sonraki oturumda kullanilir", TAMAM,
            hesap_pasiflestir(&s, 10, "Can"));
}

int main(void)
{
    olusturma_testleri();
    silme_testleri();
    pasif_ve_plan_testleri();
    sahip_ve_sinir_testleri();
    sonraki_oturum_testi();
    sistem_temizle(&s);
    return kalan_test > 0;
}
