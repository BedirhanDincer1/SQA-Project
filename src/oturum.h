#ifndef OTURUM_H
#define OTURUM_H

#include "ortak.h"

Hata standart_oturum_ac(Sistem *s, const char *sahip);
void admin_oturumu_ac(Sistem *s);
void oturum_kapat(Sistem *s);
Hata komut_izni_kontrol(const Oturum *oturum, Komut komut);
Hata limit_kontrol(const Oturum *oturum, Komut komut, int kurum, long tutar);
void limit_ekle(Oturum *oturum, Komut komut, int kurum, long tutar);

#endif
