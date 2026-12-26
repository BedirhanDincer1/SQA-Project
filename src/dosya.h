#ifndef DOSYA_H
#define DOSYA_H

#include <stdio.h>

#include "ortak.h"

typedef enum {
    SATIR_TAMAM,
    SATIR_BOZUK,
    SATIR_BITTI
} SatirDurumu;

SatirDurumu satir_oku(FILE *dosya, char *satir, int boy);
void sistem_temizle(Sistem *s);
int hesaplari_oku(Sistem *s, const char *yol);
int gecmis_yer_ac(Gecmis *gecmis);
void gecmis_ekle(Gecmis *gecmis, Kayit kayit);
int hesaplari_yaz(const Sistem *s, const char *yol);
int gecmisi_yaz(const Gecmis *gecmis, const char *yol);
int oturumu_kaydet(const Sistem *s, const char *hesap_yolu, const char *gecmis_yolu);

#endif
