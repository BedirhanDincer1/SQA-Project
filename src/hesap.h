#ifndef HESAP_H
#define HESAP_H

#include "ortak.h"

Hesap *hesap_bul(Sistem *s, int no);
Hata hesaba_eris(Sistem *s, int no, const char *sahip, Hesap **sonuc);
Hata aktif_hesaba_eris(Sistem *s, int no, const char *sahip, Hesap **sonuc);
Hata hesap_olustur(Sistem *s, int no, const char *sahip, long bakiye);
Hata hesap_sil(Sistem *s, int no, const char *sahip);
Hata hesap_pasiflestir(Sistem *s, int no, const char *sahip);
Hata plan_degistir(Sistem *s, int no, const char *sahip);

#endif
