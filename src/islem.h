#ifndef ISLEM_H
#define ISLEM_H

#include "ortak.h"

long ucret_bul(const Hesap *h);
Hata para_cek(Sistem *s, int no, const char *sahip, long tutar);
Hata transfer_yap(Sistem *s, int kaynak_no, const char *sahip, int hedef_no, long tutar);
Hata fatura_ode(Sistem *s, int no, const char *sahip, int kurum, long tutar);
Hata para_yatir(Sistem *s, int no, const char *sahip, long tutar);

#endif
