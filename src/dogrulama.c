#include "dogrulama.h"

#include <string.h>

#define LIRA_TAVANI 10000000L

static const char *KOMUT_ADLARI[] = {
    "", "login", "logout", "withdrawal", "transfer", "paybill",
    "deposit", "create", "delete", "disable", "changeplan"
};

static const char *KURUM_ADLARI[KURUM_SAYISI] = {"EC", "CQ", "FI"};

static int rakam_mi(char c)
{
    return c >= '0' && c <= '9';
}

Komut komut_coz(const char *metin)
{
    int i;
    for (i = KOMUT_LOGIN; i <= KOMUT_CHANGEPLAN; i++) {
        if (strcmp(metin, KOMUT_ADLARI[i]) == 0) {
            return (Komut)i;
        }
    }
    return KOMUT_YOK;
}

const char *komut_adi(Komut komut)
{
    return KOMUT_ADLARI[komut];
}

Hata hesap_no_coz(const char *metin, int *hesap_no)
{
    int i;
    int sayi = 0;
    if (strlen(metin) != 5) {
        return HATA_HESAP_NO;
    }
    for (i = 0; i < 5; i++) {
        if (!rakam_mi(metin[i])) {
            return HATA_HESAP_NO;
        }
        sayi = sayi * 10 + (metin[i] - '0');
    }
    if (sayi == 0) {
        return HATA_HESAP_NO;
    }
    *hesap_no = sayi;
    return TAMAM;
}

static int utf8_uzunluk(unsigned char ilk)
{
    if (ilk < 0x80) {
        return 1;
    }
    if (ilk >= 0xC2 && ilk <= 0xDF) {
        return 2;
    }
    if (ilk >= 0xE0 && ilk <= 0xEF) {
        return 3;
    }
    if (ilk >= 0xF0 && ilk <= 0xF4) {
        return 4;
    }
    return 0;
}

static int ikinci_bayt_gecerli(unsigned char ilk, unsigned char ikinci)
{
    switch (ilk) {
    case 0xE0:
        return ikinci >= 0xA0;
    case 0xED:
        return ikinci <= 0x9F;
    case 0xF0:
        return ikinci >= 0x90;
    case 0xF4:
        return ikinci <= 0x8F;
    default:
        return 1;
    }
}

Hata sahip_dogrula(const char *metin)
{
    int i = 0;
    int j;
    int uzunluk;
    int karakter_sayisi = 0;
    int dolu_karakter = 0;
    while (metin[i] != '\0') {
        if (metin[i] == ',' || metin[i] == '"' || metin[i] == '\n' || metin[i] == '\r') {
            return HATA_SAHIP;
        }
        uzunluk = utf8_uzunluk((unsigned char)metin[i]);
        if (uzunluk == 0) {
            return HATA_SAHIP;
        }
        for (j = 1; j < uzunluk; j++) {
            if (((unsigned char)metin[i + j] & 0xC0) != 0x80) {
                return HATA_SAHIP;
            }
        }
        if (!ikinci_bayt_gecerli((unsigned char)metin[i], (unsigned char)metin[i + 1])) {
            return HATA_SAHIP;
        }
        if (metin[i] != ' ') {
            dolu_karakter = 1;
        }
        karakter_sayisi++;
        i += uzunluk;
    }
    if (!dolu_karakter || karakter_sayisi > SAHIP_EN_FAZLA) {
        return HATA_SAHIP;
    }
    return TAMAM;
}

Hata tutar_coz(const char *metin, long *kurus)
{
    int i = 0;
    int hane = 0;
    long lira = 0;
    long kesir = 0;
    while (rakam_mi(metin[i])) {
        lira = lira * 10 + (metin[i] - '0');
        if (lira > LIRA_TAVANI) {
            lira = LIRA_TAVANI;
        }
        i++;
    }
    if (i == 0) {
        return HATA_TUTAR;
    }
    if (metin[i] == '.') {
        i++;
        while (hane < 2 && rakam_mi(metin[i])) {
            kesir = kesir * 10 + (metin[i] - '0');
            hane++;
            i++;
        }
        if (hane == 0) {
            return HATA_TUTAR;
        }
        if (hane == 1) {
            kesir = kesir * 10;
        }
    }
    if (metin[i] != '\0') {
        return HATA_TUTAR;
    }
    *kurus = lira * 100 + kesir;
    return TAMAM;
}

Hata kurum_coz(const char *metin, int *kurum)
{
    int i;
    for (i = 0; i < KURUM_SAYISI; i++) {
        if (strcmp(metin, KURUM_ADLARI[i]) == 0) {
            *kurum = i;
            return TAMAM;
        }
    }
    return HATA_KURUM;
}

const char *kurum_adi(int kurum)
{
    return KURUM_ADLARI[kurum];
}
