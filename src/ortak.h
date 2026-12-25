#ifndef ORTAK_H
#define ORTAK_H

#define HESAP_DIZI_BOYU 100000
#define SAHIP_BOYU 81
#define SAHIP_EN_FAZLA 20
#define SATIR_BOYU 256

#define BAKIYE_UST_SINIR 9999999L
#define SAYAC_UST_SINIR 999999999L
#define CEKIM_LIMITI 50000L
#define TRANSFER_LIMITI 100000L
#define FATURA_LIMITI 200000L
#define UCRET_SP 5L
#define UCRET_NP 10L
#define KURUM_SAYISI 3

#define DURUM_YOK 0
#define DURUM_AKTIF 'A'
#define DURUM_PASIF 'D'
#define DURUM_SILINDI 'X'

typedef enum {
    KOMUT_YOK,
    KOMUT_LOGIN,
    KOMUT_LOGOUT,
    KOMUT_WITHDRAWAL,
    KOMUT_TRANSFER,
    KOMUT_PAYBILL,
    KOMUT_DEPOSIT,
    KOMUT_CREATE,
    KOMUT_DELETE,
    KOMUT_DISABLE,
    KOMUT_CHANGEPLAN
} Komut;

typedef enum {
    TAMAM,
    HATA_KOMUT,
    HATA_GIRIS_GEREKLI,
    HATA_OTURUM_ACIK,
    HATA_YETKI,
    HATA_OTURUM_TURU,
    HATA_HESAP_NO,
    HATA_SAHIP,
    HATA_KURUM,
    HATA_TUTAR,
    HATA_TUTAR_SIFIR,
    HATA_AYNI_HESAP,
    HATA_MUSTERI_YOK,
    HATA_HESAP_YOK,
    HATA_SAHIP_UYUSMUYOR,
    HATA_YENI_HESAP,
    HATA_PASIF,
    HATA_LIMIT,
    HATA_BAKIYE_YETERSIZ,
    HATA_BAKIYE_UST,
    HATA_HESAP_VAR,
    HATA_NO_SILINMIS,
    HATA_ZATEN_NP,
    HATA_SAYAC_DOLU,
    HATA_BELLEK,
    HATA_SAYISI
} Hata;

typedef struct {
    char sahip[SAHIP_BOYU];
    char durum;
    char plan[3];
    long bakiye;
    long islem_sayisi;
    int yeni;
} Hesap;

typedef struct {
    int acik;
    int admin;
    char sahip[SAHIP_BOYU];
    long cekim_toplami;
    long transfer_toplami;
    long fatura_toplami[KURUM_SAYISI];
} Oturum;

typedef struct {
    Komut komut;
    int hesap_no;
    int hedef_no;
    char sahip[SAHIP_BOYU];
    long tutar;
    int kurum;
} Kayit;

typedef struct {
    Kayit *kayitlar;
    int adet;
    int kapasite;
} Gecmis;

typedef struct {
    Hesap hesaplar[HESAP_DIZI_BOYU];
    Oturum oturum;
    Gecmis gecmis;
} Sistem;

#endif
