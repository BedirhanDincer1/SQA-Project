HESAPLAR = """\
00001,Ahmet,A,1500.00,SP,0
00002,Mehmet,A,300.00,NP,0
00003,Ayse,D,50.00,SP,0
"""

ZENGIN = """\
00001,Ahmet,A,5000.00,SP,0
00002,Mehmet,A,300.00,NP,0
00004,Ahmet,A,5000.00,NP,0
00005,Ahmet,D,100.00,SP,0
"""

AHMET = ["login", "standard", "Ahmet"]
ADMIN = ["login", "admin"]
CIK = ["logout"]

SENARYOLAR = []


def senaryo(id, gereksinim, teknik, amac, girdi, sonuclar, hesaplar=None, islemler="",
            baslangic=HESAPLAR, cikis_kodu=0, dosyalar_degismez=False,
            kayit_engelli=False):
    SENARYOLAR.append({
        "id": id, "gereksinim": gereksinim, "teknik": teknik, "amac": amac,
        "girdi": girdi, "sonuclar": sonuclar, "hesaplar": hesaplar,
        "islemler": islemler, "baslangic": baslangic, "cikis_kodu": cikis_kodu,
        "dosyalar_degismez": dosyalar_degismez, "kayit_engelli": kayit_engelli,
    })


senaryo("TC-S01", "FR-01,FR-02,FR-03,FR-04,FR-10,GR-04,GR-05,FS-01,FS-02,FS-03", "Ornek oturum",
        "Odevdeki 4.3 ornegi birebir calisir",
        AHMET + ["withdrawal", "00001", "200.00", "withdrawal", "00001", "300.01",
                 "transfer", "00001", "00002", "100.00", "paybill", "00001", "EC", "50.00"] + CIK,
        ["OK", "OK", "LIMIT_ASILDI", "OK", "OK", "OK"],
        "00001,Ahmet,A,1149.85,SP,3\n00002,Mehmet,A,400.00,NP,1\n00003,Ayse,D,50.00,SP,0\n",
        "withdrawal,00001,,,200.00,\ntransfer,00001,00002,,100.00,\npaybill,00001,,,50.00,EC\n")

senaryo("TC-W02", "FR-02,GR-04,GR-05,GR-06", "BVA", "Toplam cekim limitinin ilk kurus ustu",
        AHMET + ["withdrawal", "00001", "200.00", "withdrawal", "00001", "300.01"] + CIK,
        ["OK", "OK", "LIMIT_ASILDI", "OK"],
        "00001,Ahmet,A,1299.95,SP,1\n00002,Mehmet,A,300.00,NP,0\n00003,Ayse,D,50.00,SP,0\n",
        "withdrawal,00001,,,200.00,\n")

senaryo("TC-W03", "FR-02,GR-04", "BVA", "Cekim limiti tum hesaplarda ortak ve dahil",
        AHMET + ["withdrawal", "00001", "200", "withdrawal", "00004", "300",
                 "withdrawal", "00001", "0.01"] + CIK,
        ["OK", "OK", "OK", "LIMIT_ASILDI", "OK"],
        "00001,Ahmet,A,4799.95,SP,1\n00002,Mehmet,A,300.00,NP,0\n"
        "00004,Ahmet,A,4699.90,NP,1\n00005,Ahmet,D,100.00,SP,0\n",
        "withdrawal,00001,,,200.00,\nwithdrawal,00004,,,300.00,\n", baslangic=ZENGIN)

senaryo("TC-T01", "FR-03,GR-04", "BVA", "Transfer limiti 1000.00 dahil",
        AHMET + ["transfer", "00001", "00002", "999.99", "transfer", "00001", "00002", "0.02",
                 "transfer", "00001", "00002", "0.01"] + CIK,
        ["OK", "OK", "LIMIT_ASILDI", "OK", "OK"],
        "00001,Ahmet,A,3999.90,SP,2\n00002,Mehmet,A,1300.00,NP,2\n"
        "00004,Ahmet,A,5000.00,NP,0\n00005,Ahmet,D,100.00,SP,0\n",
        "transfer,00001,00002,,999.99,\ntransfer,00001,00002,,0.01,\n", baslangic=ZENGIN)

senaryo("TC-T02", "FR-03,GR-03,GR-06", "EP", "Gecersiz hedefler reddedilir",
        AHMET + ["transfer", "00001", "00001", "1", "transfer", "00001", "00005", "1",
                 "transfer", "00001", "00077", "1", "transfer", "00001", "7", "1"] + CIK,
        ["OK", "AYNI_HESAP", "HESAP_PASIF", "HESAP_YOK", "GECERSIZ_HESAP_NO", "OK"],
        ZENGIN, "", baslangic=ZENGIN)

senaryo("TC-T03", "FR-03,GR-03", "EP", "Gelen transfer ayni oturumda kullanilir",
        AHMET + ["withdrawal", "00004", "100", "transfer", "00001", "00004", "100",
                 "withdrawal", "00004", "100"] + CIK,
        ["OK", "BAKIYE_YETERSIZ", "OK", "OK", "OK"],
        "00001,Ahmet,A,99.95,SP,1\n00004,Ahmet,A,0.40,NP,2\n",
        "transfer,00001,00004,,100.00,\nwithdrawal,00004,,,100.00,\n",
        baslangic="00001,Ahmet,A,200.00,SP,0\n00004,Ahmet,A,0.50,NP,0\n")

senaryo("TC-P01", "FR-04,GR-04", "BVA", "Fatura limiti kurum basina ayri",
        AHMET + ["paybill", "00001", "EC", "2000", "paybill", "00001", "EC", "0.01",
                 "paybill", "00001", "CQ", "2000", "paybill", "00004", "FI", "2000"] + CIK,
        ["OK", "OK", "LIMIT_ASILDI", "OK", "OK", "OK"],
        "00001,Ahmet,A,999.90,SP,2\n00002,Mehmet,A,300.00,NP,0\n"
        "00004,Ahmet,A,2999.90,NP,1\n00005,Ahmet,D,100.00,SP,0\n",
        "paybill,00001,,,2000.00,EC\npaybill,00001,,,2000.00,CQ\npaybill,00004,,,2000.00,FI\n",
        baslangic=ZENGIN)

senaryo("TC-P02", "FR-04,GR-06", "EP", "Gecersiz kurum kodu",
        AHMET + ["paybill", "00001", "XX", "10"] + CIK,
        ["OK", "GECERSIZ_KURUM", "OK"], HESAPLAR)

senaryo("TC-Y01", "FR-05,GR-05", "EP", "Yatirilan para ayni oturumda kullanilir",
        AHMET + ["deposit", "00001", "100.5", "withdrawal", "00001", "100.45"] + CIK,
        ["OK", "OK", "OK", "OK"],
        "00001,Ahmet,A,99.95,SP,2\n",
        "deposit,00001,,,100.50,\nwithdrawal,00001,,,100.45,\n",
        baslangic="00001,Ahmet,A,100.00,SP,0\n")

senaryo("TC-L01", "FR-01", "EP", "Login oncesi her komut reddedilir",
        ["logout", "withdrawal", "create"] + AHMET + CIK,
        ["GIRIS_GEREKLI", "GIRIS_GEREKLI", "GIRIS_GEREKLI", "OK", "OK"], HESAPLAR)

senaryo("TC-L02", "FR-01", "EP", "Basarisiz login sonrasi yeniden denenir",
        ["login", "misafir", "login", "standard", "Zeki", "login", "standard", "", "logout"] + AHMET + CIK,
        ["GECERSIZ_OTURUM_TURU", "MUSTERI_YOK", "GECERSIZ_SAHIP", "GIRIS_GEREKLI", "OK", "OK"], HESAPLAR)

senaryo("TC-L03", "FR-01", "EP", "Ikinci login oturumu bozmaz",
        AHMET + ["login", "withdrawal", "00001", "10"] + CIK,
        ["OK", "OTURUM_ACIK", "OK", "OK"],
        "00001,Ahmet,A,1489.95,SP,1\n00002,Mehmet,A,300.00,NP,0\n00003,Ayse,D,50.00,SP,0\n",
        "withdrawal,00001,,,10.00,\n")

senaryo("TC-L04", "FR-01,FR-06,FR-07,FR-08,FR-09", "EP", "Standart oturumda yonetim komutlari yasak",
        AHMET + ["create", "delete", "disable", "changeplan"] + CIK,
        ["OK", "YETKI_YOK", "YETKI_YOK", "YETKI_YOK", "YETKI_YOK", "OK"], HESAPLAR)

senaryo("TC-L05", "FR-01", "EP", "Standart kullanici baskasinin ve kendi pasif hesabini kullanamaz",
        AHMET + ["withdrawal", "00002", "1", "withdrawal", "00005", "1"] + CIK,
        ["OK", "SAHIP_UYUSMUYOR", "HESAP_PASIF", "OK"], ZENGIN, baslangic=ZENGIN)

senaryo("TC-A01", "FR-01,GR-04,GR-05", "EP", "Admin limitten muaf ama ucret oder",
        ADMIN + ["withdrawal", "00001", "Ahmet", "600", "transfer", "00004", "Ahmet", "00002", "1500",
                 "paybill", "00001", "Ahmet", "EC", "2500"] + CIK,
        ["OK", "OK", "OK", "OK", "OK"],
        "00001,Ahmet,A,1899.90,SP,2\n00002,Mehmet,A,1800.00,NP,1\n"
        "00004,Ahmet,A,3499.90,NP,1\n00005,Ahmet,D,100.00,SP,0\n",
        "withdrawal,00001,,,600.00,\ntransfer,00004,00002,,1500.00,\npaybill,00001,,,2500.00,EC\n",
        baslangic=ZENGIN)

senaryo("TC-A02", "FR-01,GR-06", "EP", "Admin yanlis sahip adi girer",
        ADMIN + ["deposit", "00001", "Mehmet", "10", "deposit", "00001", "a,b", "10"] + CIK,
        ["OK", "SAHIP_UYUSMUYOR", "GECERSIZ_SAHIP", "OK"], HESAPLAR)

senaryo("TC-A03", "FR-06,FS-02,FS-03", "EP", "Acilan hesap ayni oturumda kullanilamaz",
        ADMIN + ["create", "00010", "Can Er", "0", "deposit", "00010", "Can Er", "5",
                 "transfer", "00001", "Ahmet", "00010", "5", "delete", "00010", "Can Er",
                 "create", "00010", "Baska", "0"] + CIK,
        ["OK", "OK", "YENI_HESAP", "YENI_HESAP", "YENI_HESAP", "HESAP_VAR", "OK"],
        HESAPLAR + "00010,Can Er,A,0.00,SP,1\n", "create,00010,,Can Er,0.00,\n")

senaryo("TC-A04", "FR-07,FR-08,FS-03", "EP", "Pasiflestir sonra sil, no tekrar kullanilmaz",
        ADMIN + ["disable", "00001", "Ahmet", "withdrawal", "00001", "Ahmet", "1",
                 "delete", "00001", "Ahmet", "create", "00001", "Can", "0",
                 "delete", "00001", "Ahmet"] + CIK,
        ["OK", "OK", "HESAP_PASIF", "OK", "NO_SILINMIS", "HESAP_YOK", "OK"],
        "00002,Mehmet,A,300.00,NP,0\n00003,Ayse,D,50.00,SP,0\n",
        "disable,00001,,,,\ndelete,00001,,,,\n")

senaryo("TC-A05", "FR-09,GR-05", "EP", "Plan degisince ucret 0.10 olur",
        ADMIN + ["changeplan", "00001", "Ahmet", "withdrawal", "00001", "Ahmet", "100",
                 "changeplan", "00001", "Ahmet", "changeplan", "00003", "Ayse"] + CIK,
        ["OK", "OK", "OK", "ZATEN_NP", "HESAP_PASIF", "OK"],
        "00001,Ahmet,A,1399.90,NP,2\n00002,Mehmet,A,300.00,NP,0\n00003,Ayse,D,50.00,SP,0\n",
        "changeplan,00001,,,,\nwithdrawal,00001,,,100.00,\n")

senaryo("TC-A06", "FR-06,GR-03", "BVA", "Baslangic bakiyesi sinirlari",
        ADMIN + ["create", "99999", "Son", "99999.99", "create", "00020", "Fazla", "100000"] + CIK,
        ["OK", "OK", "BAKIYE_UST_SINIR", "OK"],
        HESAPLAR + "99999,Son,A,99999.99,SP,1\n", "create,99999,,Son,99999.99,\n")

senaryo("TC-X01", "FR-10", "EP", "Logout oncesi girdi biterse dosyalar degismez",
        AHMET + ["withdrawal", "00001", "10"], ["OK", "OK", "EKSIK_OTURUM"],
        cikis_kodu=1, dosyalar_degismez=True)

senaryo("TC-X02", "FR-10", "EP", "Parametre ortasinda girdi biter",
        AHMET + ["withdrawal", "00001"], ["OK", "EKSIK_OTURUM"], cikis_kodu=1, dosyalar_degismez=True)

senaryo("TC-X03", "FR-10", "Dongu-0", "Tamamen bos girdi",
        [], ["EKSIK_OTURUM"], cikis_kodu=1, dosyalar_degismez=True)

senaryo("TC-X04", "FR-10,FS-03", "EP", "Islemsiz oturum gecmisi sadece baslikla degistirir",
        AHMET + CIK, ["OK", "OK"], HESAPLAR)

senaryo("TC-X05", "FR-10", "EP", "Her soruda girdi bitebilir",
        ADMIN + ["paybill", "00001", "Ahmet"], ["OK", "EKSIK_OTURUM"], cikis_kodu=1, dosyalar_degismez=True)

senaryo("TC-X06", "FR-10", "EP", "Login sorusunda girdi biter",
        ["login"], ["EKSIK_OTURUM"], cikis_kodu=1, dosyalar_degismez=True)

senaryo("TC-X07", "FR-10", "EP", "Isim sorusunda girdi biter",
        ["login", "standard"], ["EKSIK_OTURUM"], cikis_kodu=1, dosyalar_degismez=True)

senaryo("TC-X08", "FR-10", "EP", "Admin sahip sorusunda girdi biter",
        ADMIN + ["delete", "00001"], ["OK", "EKSIK_OTURUM"], cikis_kodu=1, dosyalar_degismez=True)

senaryo("TC-X09", "FR-10", "Saglamlik", "Kayit yapilamazsa bildirilir ve dosyalar korunur",
        AHMET + ["withdrawal", "00001", "10"] + CIK, ["OK", "OK", "DOSYA_YAZILAMADI"],
        cikis_kodu=2, dosyalar_degismez=True, kayit_engelli=True)

senaryo("TC-C01", "FS-01", "EP", "accounts.csv yoksa program durur",
        AHMET + CIK, ["DOSYA_OKUNAMADI"], baslangic=None, cikis_kodu=2, dosyalar_degismez=True)

senaryo("TC-C02", "FS-01", "EP", "Bozuk kayit varsa program durur ve dosya degismez",
        ADMIN + CIK, ["DOSYA_OKUNAMADI"], baslangic=HESAPLAR + "bozuk satir\n",
        cikis_kodu=2, dosyalar_degismez=True)

senaryo("TC-C03", "FS-01", "EP", "Sirasiz dosya artan no ile kaydedilir",
        ADMIN + CIK, ["OK", "OK"],
        "00002,Mehmet,A,300.00,NP,0\n00009,Can,A,1.00,SP,4\n",
        baslangic="00009,Can,A,1.00,SP,4\n00002,Mehmet,A,300.00,NP,0\n")

senaryo("TC-C04", "FS-01,FS-02", "Hata testi", "Sayac ust sinirda durur, kaydedilen dosya okunabilir kalir",
        AHMET + ["deposit", "00001", "10", "deposit", "00001", "10"] + CIK,
        ["OK", "OK", "SAYAC_DOLU", "OK"],
        "00001,Ahmet,A,109.95,SP,999999999\n", "deposit,00001,,,10.00,\n",
        baslangic="00001,Ahmet,A,100.00,SP,999999998\n")

senaryo("TC-G01", "GR-02,GR-06", "Saglamlik", "Bozuk tutarlar",
        AHMET + ["withdrawal", "00001", "abc", "withdrawal", "00001", "-5",
                 "withdrawal", "00001", "1.234", "withdrawal", "00001", "0",
                 "withdrawal", "12X45", "10", "deposit", "00001", "9" * 40] + CIK,
        ["OK", "GECERSIZ_TUTAR", "GECERSIZ_TUTAR", "GECERSIZ_TUTAR", "TUTAR_SIFIR",
         "GECERSIZ_HESAP_NO", "BAKIYE_UST_SINIR", "OK"], HESAPLAR)

senaryo("TC-G02", "GR-06", "Saglamlik", "Bilinmeyen, bos ve cok uzun komut",
        ["", "x" * 5000] + AHMET + ["para_cek", "WITHDRAWAL", "withdrawal", "00001", "0" * 300 + "1"] + CIK,
        ["GECERSIZ_KOMUT", "GECERSIZ_KOMUT", "OK", "GECERSIZ_KOMUT", "GECERSIZ_KOMUT",
         "GECERSIZ_TUTAR", "OK"], HESAPLAR)

senaryo("TC-G03", "GR-06", "Karar", "Bicim hatasi is kuralindan once bildirilir",
        AHMET + ["withdrawal", "00077", "abc", "withdrawal", "00077", "0",
                 "withdrawal", "00001", "9000"] + CIK,
        ["OK", "GECERSIZ_TUTAR", "TUTAR_SIFIR", "LIMIT_ASILDI", "OK"], HESAPLAR)
