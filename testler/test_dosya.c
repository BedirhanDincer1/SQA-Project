#include "../src/dosya.h"
#include "test_araci.h"

#define BASLIK "account_id,owner,status,balance,plan,transaction_count\n"
#define YOL "birim_test.csv"

static Sistem s;

static void dosya_olustur(const char *icerik)
{
    FILE *dosya = fopen(YOL, "wb");
    fputs(icerik, dosya);
    fclose(dosya);
}

static int oku(const char *icerik)
{
    strcpy(onkosul, "birim_test.csv verilen icerikle olusturulur");
    dosya_olustur(icerik);
    return hesaplari_oku(&s, YOL);
}

static int dosya_esit(const char *beklenen)
{
    char okunan[1024] = {0};
    FILE *dosya = fopen(YOL, "rb");
    if (dosya == NULL) {
        return 0;
    }
    if (fread(okunan, 1, sizeof(okunan) - 1, dosya) == 0) {
        okunan[0] = '\0';
    }
    fclose(dosya);
    return strcmp(okunan, beklenen) == 0;
}

static void okuma_testleri(void)
{
    kontrol("TC-F01", "FS-01", "EP", "gecerli kayit okunur", 1,
            oku(BASLIK "00001,Ahmet,A,1500.00,SP,7\n"));
    kontrol("TC-F02", "FS-01", "EP", "bakiye kurusa cevrilir", 150000, s.hesaplar[1].bakiye);
    kontrol("TC-F03", "FS-02", "EP", "islem sayisi okunur", 7, s.hesaplar[1].islem_sayisi);
    kontrol("TC-F04", "FS-01", "Dongu-0", "kayitsiz dosya gecerli", 1, oku(BASLIK));
    kontrol("TC-F05", "FS-01", "EP", "bos dosya reddedilir", 0, oku(""));
    kontrol("TC-F06", "FS-01", "EP", "yanlis baslik", 0, oku("id,owner\n"));
    kontrol("TC-F07", "FS-01", "EP", "eksik alan", 0, oku(BASLIK "00001,Ahmet,A,1500.00,SP\n"));
    kontrol("TC-F08", "FS-01", "EP", "fazla alan", 0, oku(BASLIK "00001,Ahmet,A,1500.00,SP,0,9\n"));
    kontrol("TC-F09", "FS-01", "EP", "gecersiz durum", 0, oku(BASLIK "00001,Ahmet,X,1500.00,SP,0\n"));
    kontrol("TC-F10", "FS-01", "EP", "gecersiz plan", 0, oku(BASLIK "00001,Ahmet,A,1500.00,XX,0\n"));
    kontrol("TC-F11", "FS-01", "EP", "tekrarlanan hesap no", 0,
            oku(BASLIK "00001,Ahmet,A,1.00,SP,0\n00001,Ayse,A,1.00,SP,0\n"));
    kontrol("TC-F12", "GR-03", "BVA", "bakiye 99999.99 kabul", 1,
            oku(BASLIK "00001,Ahmet,A,99999.99,SP,0\n"));
    kontrol("TC-F13", "GR-03", "BVA", "bakiye 100000.00 red", 0,
            oku(BASLIK "00001,Ahmet,A,100000.00,SP,0\n"));
    kontrol("TC-F14", "FS-01", "EP", "tek ondalikli bakiye red", 0,
            oku(BASLIK "00001,Ahmet,A,1500.0,SP,0\n"));
    kontrol("TC-F15", "FS-01", "EP", "kisa bakiye red", 0, oku(BASLIK "00001,Ahmet,A,15,SP,0\n"));
    kontrol("TC-F16", "FS-01", "EP", "harfli bakiye red", 0, oku(BASLIK "00001,Ahmet,A,1a.00,SP,0\n"));
    kontrol("TC-F17", "FS-02", "EP", "negatif sayac red", 0, oku(BASLIK "00001,Ahmet,A,1.00,SP,-1\n"));
    kontrol("TC-F18", "FS-02", "EP", "bos sayac red", 0, oku(BASLIK "00001,Ahmet,A,1.00,SP,\n"));
    kontrol("TC-F19", "FS-02", "BVA", "10 haneli sayac red", 0,
            oku(BASLIK "00001,Ahmet,A,1.00,SP,1234567890\n"));
    kontrol("TC-F24", "FS-02", "BVA", "9 haneli sayac kabul", 1,
            oku(BASLIK "00001,Ahmet,A,1.00,SP,123456789\n"));
    kontrol("TC-F20", "FS-01", "EP", "gecersiz hesap no", 0, oku(BASLIK "1,Ahmet,A,1.00,SP,0\n"));
    kontrol("TC-F21", "FS-01", "EP", "gecersiz sahip", 0, oku(BASLIK "00001,,A,1.00,SP,0\n"));
    kontrol("TC-F22", "FS-01", "EP", "Windows satir sonu kabul", 1,
            oku("account_id,owner,status,balance,plan,transaction_count\r\n00001,Ahmet,A,1.00,SP,0\r\n"));
    kontrol("TC-F25", "FS-01", "Saglamlik", "cok uzun kayit satiri", 0,
            oku(BASLIK "00001,Ahmet,A,1.00,SP,0" "0000000000000000000000000000000000000000000000000000000000000000"
                "0000000000000000000000000000000000000000000000000000000000000000"
                "0000000000000000000000000000000000000000000000000000000000000000"
                "0000000000000000000000000000000000000000000000000000000000000000\n"));
    kontrol("TC-F23", "FS-01", "EP", "olmayan dosya", 0, hesaplari_oku(&s, "yok.csv"));
}

static void satir_testleri(void)
{
    char satir[6];
    FILE *dosya;
    dosya_olustur("12345\n123456\n");
    dosya = fopen(YOL, "rb");
    kontrol("TC-F30", "GR-06", "BVA", "tampona tam sigan satir", SATIR_TAMAM, satir_oku(dosya, satir, 6));
    kontrol("TC-F31", "GR-06", "BVA", "bir karakter uzun satir", SATIR_BOZUK, satir_oku(dosya, satir, 6));
    kontrol("TC-F32", "GR-06", "BVA", "dosya sonu", SATIR_BITTI, satir_oku(dosya, satir, 6));
    fclose(dosya);
}

static void yazma_testleri(void)
{
    Kayit kayit = {0};
    int i;
    oku(BASLIK "00007,Ayse,D,0.05,NP,2\n00002,Ali,A,10.00,SP,0\n");
    hesaplari_yaz(&s, YOL);
    kontrol("TC-F40", "FS-01", "EP", "hesaplar no sirasiyla yazilir", 1,
            dosya_esit(BASLIK "00002,Ali,A,10.00,SP,0\n00007,Ayse,D,0.05,NP,2\n"));
    gecmisi_yaz(&s.gecmis, YOL);
    kontrol("TC-F41", "FS-03", "Dongu-0", "islem yoksa sadece baslik", 1,
            dosya_esit("command,account_id,target_id,owner,amount,company\n"));
    kayit.komut = KOMUT_DISABLE;
    kayit.hesap_no = 2;
    gecmis_yer_ac(&s.gecmis);
    gecmis_ekle(&s.gecmis, kayit);
    gecmisi_yaz(&s.gecmis, YOL);
    kontrol("TC-F42", "FS-03", "Dongu-1", "disable alanlari bos kalir", 1,
            dosya_esit("command,account_id,target_id,owner,amount,company\ndisable,00002,,,,\n"));
    for (i = 0; i < 40; i++) {
        gecmis_yer_ac(&s.gecmis);
        gecmis_ekle(&s.gecmis, kayit);
    }
    kontrol("TC-F43", "FS-03", "Dongu-cok", "gecmis dizisi buyur", 41, s.gecmis.adet);
    kontrol("TC-F44", "FS-01", "Saglamlik", "yazilamayan yol bildirilir", 0,
            oturumu_kaydet(&s, "yok_klasor/a.csv", "yok_klasor/b.csv"));
    kontrol("TC-F45", "FS-03", "Saglamlik", "gecmis yazilamazsa bildirilir", 0,
            oturumu_kaydet(&s, YOL, "yok_klasor/b.csv"));
}

int main(void)
{
    okuma_testleri();
    satir_testleri();
    yazma_testleri();
    sistem_temizle(&s);
    remove(YOL);
    return kalan_test > 0;
}
