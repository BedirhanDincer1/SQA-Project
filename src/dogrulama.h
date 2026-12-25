#ifndef DOGRULAMA_H
#define DOGRULAMA_H

#include "ortak.h"

Komut komut_coz(const char *metin);
const char *komut_adi(Komut komut);
Hata hesap_no_coz(const char *metin, int *hesap_no);
Hata sahip_dogrula(const char *metin);
Hata tutar_coz(const char *metin, long *kurus);
Hata kurum_coz(const char *metin, int *kurum);
const char *kurum_adi(int kurum);

#endif
