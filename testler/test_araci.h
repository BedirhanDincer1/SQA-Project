#ifndef TEST_ARACI_H
#define TEST_ARACI_H

#include <stdio.h>
#include <string.h>

#define kontrol(id, gereksinim, teknik, amac, beklenen, gercek) \
    kontrol_yaz(id, gereksinim, teknik, amac, #gercek, beklenen, gercek)

static int kalan_test = 0;
static char onkosul[256] = "Yok";

static void kontrol_yaz(const char *id, const char *gereksinim, const char *teknik,
                        const char *amac, const char *girdi, long beklenen, long gercek)
{
    int gecti = beklenen == gercek;
    if (!gecti) {
        kalan_test++;
    }
    printf("%s\t%s\t%s\t%s\t%s\t%s\t%ld\t%ld\t%s\n", id, gereksinim, teknik, amac, onkosul, girdi,
           beklenen, gercek, gecti ? "GECTI" : "KALDI");
}

#endif
