#include "../src/dogrulama.h"
#include "test_araci.h"

static long tutar(const char *metin)
{
    long kurus = -1;
    return tutar_coz(metin, &kurus) == TAMAM ? kurus : -1;
}

static long hesap_no(const char *metin)
{
    int no = -1;
    return hesap_no_coz(metin, &no) == TAMAM ? no : -1;
}

static long kurum(const char *metin)
{
    int k = -1;
    return kurum_coz(metin, &k) == TAMAM ? k : -1;
}

static void hesap_no_testleri(void)
{
    kontrol("TC-D01", "GR-01", "BVA", "00000 alt sinirin altinda", -1, hesap_no("00000"));
    kontrol("TC-D02", "GR-01", "BVA", "00001 alt sinir", 1, hesap_no("00001"));
    kontrol("TC-D03", "GR-01", "BVA", "00002 alt sinirin ustunde", 2, hesap_no("00002"));
    kontrol("TC-D04", "GR-01", "BVA", "99999 ust sinir", 99999, hesap_no("99999"));
    kontrol("TC-D05", "GR-01", "BVA", "6 hane reddedilir", -1, hesap_no("100000"));
    kontrol("TC-D06", "GR-01", "BVA", "4 hane reddedilir", -1, hesap_no("0001"));
    kontrol("TC-D07", "GR-01", "EP", "12X45 harf iceriyor", -1, hesap_no("12X45"));
    kontrol("TC-D08", "GR-01", "EP", "bos metin", -1, hesap_no(""));
    kontrol("TC-D09", "GR-01", "EP", "eksi isareti", -1, hesap_no("-0001"));
}

static void sahip_testleri(void)
{
    kontrol("TC-D10", "GR-01", "BVA", "0 karakter", HATA_SAHIP, sahip_dogrula(""));
    kontrol("TC-D11", "GR-01", "BVA", "1 karakter", TAMAM, sahip_dogrula("A"));
    kontrol("TC-D27", "GR-01", "BVA", "2 karakter", TAMAM, sahip_dogrula("Al"));
    kontrol("TC-D12", "GR-01", "BVA", "19 karakter", TAMAM, sahip_dogrula("ABCDEFGHIJKLMNOPQRS"));
    kontrol("TC-D13", "GR-01", "BVA", "20 karakter", TAMAM, sahip_dogrula("ABCDEFGHIJKLMNOPQRST"));
    kontrol("TC-D14", "GR-01", "BVA", "21 karakter", HATA_SAHIP, sahip_dogrula("ABCDEFGHIJKLMNOPQRSTU"));
    kontrol("TC-D15", "GR-01", "EP", "ic bosluk serbest", TAMAM, sahip_dogrula("Ali Veli"));
    kontrol("TC-D16", "GR-01", "EP", "sadece bosluk", HATA_SAHIP, sahip_dogrula("   "));
    kontrol("TC-D17", "GR-01", "EP", "virgul yasak", HATA_SAHIP, sahip_dogrula("Ali,Veli"));
    kontrol("TC-D18", "GR-01", "EP", "cift tirnak yasak", HATA_SAHIP, sahip_dogrula("Ali\"V"));
    kontrol("TC-D19", "GR-01", "EP", "satir sonu yasak", HATA_SAHIP, sahip_dogrula("Ali\nV"));
    kontrol("TC-D20", "GR-01", "EP", "satir basi yasak", HATA_SAHIP, sahip_dogrula("Ali\rV"));
    kontrol("TC-D21", "GR-01", "BVA", "20 Turkce karakter 40 bayt", TAMAM,
            sahip_dogrula("\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC"
                          "\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC\xC3\xBC"));
    kontrol("TC-D22", "GR-01", "EP", "3 baytlik UTF-8", TAMAM, sahip_dogrula("\xE2\x82\xBA"));
    kontrol("TC-D23", "GR-01", "EP", "4 baytlik UTF-8", TAMAM, sahip_dogrula("\xF0\x9F\x98\x80"));
    kontrol("TC-D24", "GR-01", "Saglamlik", "gecersiz UTF-8 ilk bayt", HATA_SAHIP, sahip_dogrula("\xFF"));
    kontrol("TC-D25", "GR-01", "Saglamlik", "yarim UTF-8 karakter", HATA_SAHIP, sahip_dogrula("\xC3"));
    kontrol("TC-D26", "GR-01", "Saglamlik", "iki ve uc bayt araligi disi", HATA_SAHIP, sahip_dogrula("\x80"));
}

static void utf8_testleri(void)
{
    kontrol("TC-D60", "GR-01,FS-01", "Hata testi", "asiri uzun 3 bayt red", HATA_SAHIP, sahip_dogrula("\xE0\x80\x80"));
    kontrol("TC-D61", "GR-01,FS-01", "BVA", "3 bayt alt sinir kabul", TAMAM, sahip_dogrula("\xE0\xA0\x80"));
    kontrol("TC-D62", "GR-01,FS-01", "Hata testi", "vekil karakter red", HATA_SAHIP, sahip_dogrula("\xED\xA0\x80"));
    kontrol("TC-D63", "GR-01,FS-01", "BVA", "vekil araligin hemen alti kabul", TAMAM, sahip_dogrula("\xED\x9F\xBF"));
    kontrol("TC-D64", "GR-01,FS-01", "Hata testi", "asiri uzun 4 bayt red", HATA_SAHIP, sahip_dogrula("\xF0\x80\x80\x80"));
    kontrol("TC-D65", "GR-01,FS-01", "BVA", "4 bayt alt sinir kabul", TAMAM, sahip_dogrula("\xF0\x90\x80\x80"));
    kontrol("TC-D66", "GR-01,FS-01", "Hata testi", "Unicode ust siniri asilir", HATA_SAHIP, sahip_dogrula("\xF4\x90\x80\x80"));
    kontrol("TC-D67", "GR-01,FS-01", "BVA", "Unicode ust siniri kabul", TAMAM, sahip_dogrula("\xF4\x8F\xBF\xBF"));
}

static void tutar_testleri(void)
{
    kontrol("TC-D30", "GR-02", "EP", "tam sayi", 20000, tutar("200"));
    kontrol("TC-D31", "GR-02", "EP", "tek ondalik hane", 20050, tutar("200.5"));
    kontrol("TC-D32", "GR-02", "EP", "iki ondalik hane", 20005, tutar("200.05"));
    kontrol("TC-D33", "GR-02", "BVA", "uc ondalik hane", -1, tutar("200.055"));
    kontrol("TC-D34", "GR-02", "BVA", "noktadan sonra hane yok", -1, tutar("200."));
    kontrol("TC-D35", "GR-02", "EP", "noktadan once hane yok", -1, tutar(".50"));
    kontrol("TC-D36", "GR-02", "EP", "harf", -1, tutar("abc"));
    kontrol("TC-D37", "GR-02", "EP", "negatif", -1, tutar("-5"));
    kontrol("TC-D38", "GR-02", "EP", "virgul", -1, tutar("5,00"));
    kontrol("TC-D39", "GR-02", "EP", "bos metin", -1, tutar(""));
    kontrol("TC-D40", "GR-02", "BVA", "sifir bicimsel olarak gecerli", 0, tutar("0.00"));
    kontrol("TC-D41", "GR-02", "BVA", "en kucuk pozitif tutar", 1, tutar("0.01"));
    kontrol("TC-D42", "GR-02", "Saglamlik", "cok buyuk sayi tasmaz", 1000000000L,
            tutar("99999999999999999999999999"));
    kontrol("TC-D43", "GR-02", "EP", "sonda bosluk", -1, tutar("5.00 "));
    kontrol("TC-D45", "GR-02", "Dongu-2", "iki rakamli tam sayi", 1000, tutar("10"));
}

static void komut_ve_kurum_testleri(void)
{
    kontrol("TC-D50", "FR-04", "EP", "EC gecerli", 0, kurum("EC"));
    kontrol("TC-D51", "FR-04", "EP", "CQ gecerli", 1, kurum("CQ"));
    kontrol("TC-D52", "FR-04", "EP", "FI gecerli", 2, kurum("FI"));
    kontrol("TC-D53", "FR-04", "EP", "kucuk harf gecersiz", -1, kurum("ec"));
    kontrol("TC-D54", "FR-04", "EP", "bilinmeyen kurum", -1, kurum("XX"));
    kontrol("TC-D55", "FR-01", "EP", "login taninir", KOMUT_LOGIN, komut_coz("login"));
    kontrol("TC-D56", "FR-09", "EP", "changeplan taninir", KOMUT_CHANGEPLAN, komut_coz("changeplan"));
    kontrol("TC-D57", "GR-06", "EP", "bilinmeyen komut", KOMUT_YOK, komut_coz("para_cek"));
    kontrol("TC-D58", "GR-06", "EP", "bos komut", KOMUT_YOK, komut_coz(""));
}

int main(void)
{
    hesap_no_testleri();
    sahip_testleri();
    utf8_testleri();
    tutar_testleri();
    komut_ve_kurum_testleri();
    return kalan_test > 0;
}
