#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* Ortak Fonksiyon Bildirimleri */
void temizleTampon(void);
double pozitifYap(double deger);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void tutanakBasligiYazdir(const char *muhendis, const char *sicilNo, int deneyNo, const char *deneyAdi, const char *parametreBilgisi);
void sonuclariYazdir(const char *const *malzemeler, const double *sonuclar, const char *sembol, const char *birim, int ondalik);

/* 9 Deney Fonksiyonu Bildirimleri */
void deney1_IsiMiktari(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo);
void deney2_SicaklikDegisimi(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo);
void deney3_KutleOlcumu(const char *const *malzemeler, const double *rho, const char *muhendis, const char *sicilNo);
void deney4_IsiSigasi(const char *const *malzemeler, const double *rho, const double *c, const char *muhendis, const char *sicilNo);
void deney5_BoycaUzama(const char *const *malzemeler, const double *alpha, const char *muhendis, const char *sicilNo);
void deney6_HacimceGenlesme(const char *const *malzemeler, const double *alpha, const char *muhendis, const char *sicilNo);
void deney7_IsiIletimi(const char *const *malzemeler, const double *k, const char *muhendis, const char *sicilNo);
void deney8_IsiticiSuresi(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo);
void deney9_IsilDenge(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo);

int main(void) {
    /* Bölüm 2.0 ve 3.1: Paralel diziler (struct yasak) */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    const double c[MALZEME_SAYISI]     = { 900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0 };
    const double rho[MALZEME_SAYISI]   = { 2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0 };
    const double alpha[MALZEME_SAYISI] = { 23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6 };
    const double k[MALZEME_SAYISI]     = { 237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0 };

    char muhendis[100];
    char sicilNo[50];
    int secim = -1;
    int yapilanDeneySayisi = 0;

    printf("============================================================\n");
    printf("   MALZEME BILIMI VE ISIL DENEY SIMULASYON SISTEMI\n");
    printf("============================================================\n");

    printf("Muhendis Adi Soyadi : ");
    if (fgets(muhendis, sizeof(muhendis), stdin) != NULL) {
        *(muhendis + strcspn(muhendis, "\r\n")) = '\0';
    }

    printf(" Sicil No: ");
    if (fgets(sicilNo, sizeof(sicilNo), stdin) != NULL) {
        *(sicilNo + strcspn(sicilNo, "\r\n")) = '\0';
    }

    while (1) {
        printf("\n------------------------------------------------------------\n");
        printf("                     DENEY MENUSU\n");
        printf("------------------------------------------------------------\n");
        printf(" 1. Isi Miktari Deneyi\n");
        printf(" 2. Sicaklik Degisimi Deneyi\n");
        printf(" 3. Kutle Olcum Deneyi\n");
        printf(" 4. Isi Sigasi Deneyi\n");
        printf(" 5. Boyca Uzama Deneyi\n");
        printf(" 6. Hacimce Genlesme Deneyi\n");
        printf(" 7. Isi Iletimi Deneyi\n");
        printf(" 8. Isitici Suresi Deneyi\n");
        printf(" 9. Isil Denge (Kalorimetre) Deneyi\n");
        printf(" 0. Cikis ve Oturum Ozeti\n");
        printf("------------------------------------------------------------\n");
        printf("Seciminiz (0-9): ");

        if (scanf("%d", &secim) != 1) {
            printf("[UYARI] Gecersiz giris! Lutfen 0 ile 9 arasinda bir tam sayi giriniz.\n");
            temizleTampon();
            continue;
        }
        temizleTampon();

        if (secim == 0) {
            printf("\n============================================================\n");
            printf("OTURUM OZETI\n");
            printf("Muhendis        : %s (Sicil No: %s)\n", muhendis, sicilNo);
            printf("Yapilan Deney   : %d adet deney tamamlandi.\n", yapilanDeneySayisi);
            printf("Program sonlandirildi. Iyi calismalar.\n");
            printf("============================================================\n");
            break;
        }

        switch (secim) {
            case 1:
                deney1_IsiMiktari(malzemeler, c, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 2:
                deney2_SicaklikDegisimi(malzemeler, c, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 3:
                deney3_KutleOlcumu(malzemeler, rho, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 4:
                deney4_IsiSigasi(malzemeler, rho, c, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 5:
                deney5_BoycaUzama(malzemeler, alpha, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 6:
                deney6_HacimceGenlesme(malzemeler, alpha, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 7:
                deney7_IsiIletimi(malzemeler, k, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 8:
                deney8_IsiticiSuresi(malzemeler, c, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            case 9:
                deney9_IsilDenge(malzemeler, c, muhendis, sicilNo);
                yapilanDeneySayisi++;
                break;
            default:
                printf("[UYARI] Hatali menu secimi (%d)! Lutfen 0-9 arasinda secim yapiniz.\n", secim);
                break;
        }
    }

    return 0;
}

void temizleTampon(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

/* Bölüm 3.3: Ternary operator ile mutlak deger (if ve fabs yasak) */
double pozitifYap(double deger) {
    return (deger < 0.0) ? -deger : deger;
}

/* Bölüm 3.2: Isaretli en buyuk ve en kucuk bulma (esitlikte kucuk indis) */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* Bölüm 3.5: Örnek Deney Tutanağı düzeni */
void tutanakBasligiYazdir(const char *muhendis, const char *sicilNo, int deneyNo, const char *deneyAdi, const char *parametreBilgisi) {
    printf("\nDENEY TUTANAGI\n");
    printf("Muhendis : %s\n", muhendis);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney %d  : %s (%s)\n", deneyNo, deneyAdi, parametreBilgisi);
    printf("------------------------------------------------------------\n");
}

void sonuclariYazdir(const char *const *malzemeler, const double *sonuclar, const char *sembol, const char *birim, int ondalik) {
    int maxIndis = 0, minIndis = 0;
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: %s = %.*f %s\n", *(malzemeler + i), sembol, ondalik, *(sonuclar + i), birim);
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %s (%.*f %s)\n", *(malzemeler + maxIndis), ondalik, *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %s (%.*f %s)\n", *(malzemeler + minIndis), ondalik, *(sonuclar + minIndis), birim);
}

/* 2.1. Isı Miktarı Deneyi: Q = m * c * dT */
void deney1_IsiMiktari(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo) {
    double m, dT;
    printf("Cismin kutlesi m (kg)           : ");
    scanf("%lf", &m);
    printf("Sicaklik degisimi deltaT (C)    : ");
    scanf("%lf", &dT);
    temizleTampon();

    m = pozitifYap(m);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i)) * dT;
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "m = %.2f kg, dT = %.2f C", m, dT);
    tutanakBasligiYazdir(muhendis, sicilNo, 1, "Isi Miktari", bilgi);
    sonuclariYazdir(malzemeler, sonuclar, "Q", "J", 2);

    if (dT < 0.0) {
        printf("Yorum     : deltaT negatif oldugu icin cisim isi verdi.\n");
    } else if (dT > 0.0) {
        printf("Yorum     : deltaT pozitif oldugu icin cisim isi aldi.\n");
    } else {
        printf("Yorum     : Sicaklik degisimi olmadigi icin isi alisverisi yok.\n");
    }

    free(sonuclar);
}

/* 2.2. Sıcaklık Değişimi Deneyi: dT = Q / (m * c) */
void deney2_SicaklikDegisimi(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo) {
    double Q, m;
    printf("Cisme verilen/alinan isi Q (J)  : ");
    scanf("%lf", &Q);

    do {
        printf("Cismin kutlesi m (kg) [m != 0]  : ");
        scanf("%lf", &m);
        m = pozitifYap(m);
        if (m == 0.0) {
            printf("[UYARI] Kutle sifir olamaz! Sifira bolme hatasini onlemek icin yeniden giriniz.\n");
        }
    } while (m == 0.0);
    temizleTampon();

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = Q / (m * (*(c + i)));
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "Q = %.2f J, m = %.2f kg", Q, m);
    tutanakBasligiYazdir(muhendis, sicilNo, 2, "Sicaklik Degisimi", bilgi);
    sonuclariYazdir(malzemeler, sonuclar, "dT", "C", 2);
    printf("Yorum     : Ozgul isisi en dusuk olan Kursun en fazla isinirken, Aluminyum en az isinir.\n");

    free(sonuclar);
}

/* 2.3. Kütle Ölçüm Deneyi: m = rho * V */
void deney3_KutleOlcumu(const char *const *malzemeler, const double *rho, const char *muhendis, const char *sicilNo) {
    double V;
    printf("Numunenin hacmi V (m^3)         : ");
    scanf("%lf", &V);
    temizleTampon();

    V = pozitifYap(V);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * V;
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "V = %.4f m^3", V);
    tutanakBasligiYazdir(muhendis, sicilNo, 3, "Kutle Olcumu", bilgi);
    sonuclariYazdir(malzemeler, sonuclar, "m", "kg", 2);
    printf("Yorum     : Esit hacimde ozkutlesi en buyuk Altin en agir, Cam ise en hafif numunedir.\n");

    free(sonuclar);
}

/* 2.4. Isı Sığası Deneyi: C = rho * V * c (Iki malzeme dizisi birlikte kullanilir) */
void deney4_IsiSigasi(const char *const *malzemeler, const double *rho, const double *c, const char *muhendis, const char *sicilNo) {
    double V;
    printf("Numunenin hacmi V (m^3)         : ");
    scanf("%lf", &V);
    temizleTampon();

    V = pozitifYap(V);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * V;
        *(sonuclar + i) = kutle * (*(c + i));
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "V = %.4f m^3", V);
    tutanakBasligiYazdir(muhendis, sicilNo, 4, "Isi Sigasi", bilgi);
    sonuclariYazdir(malzemeler, sonuclar, "C", "J/K", 2);
    printf("Yorum     : Hacim bazli isi depolama kapasitesi ozkutle ve ozgul isi carpimina baglidir.\n");

    free(sonuclar);
}

/* 2.5. Boyca Uzama Deneyi: dL (mm, 2 basamak), L (m, 6 basamak) */
void deney5_BoycaUzama(const char *const *malzemeler, const double *alpha, const char *muhendis, const char *sicilNo) {
    double L0, dT;
    printf("Cubugun ilk boyu L0 (m)         : ");
    scanf("%lf", &L0);
    printf("Sicaklik degisimi deltaT (C)    : ");
    scanf("%lf", &dT);
    temizleTampon();

    L0 = pozitifYap(L0);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "L0 = %.2f m, dT = %.2f C", L0, dT);
    tutanakBasligiYazdir(muhendis, sicilNo, 5, "Boyca Uzama", bilgi);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double dL_metre = L0 * (*(alpha + i)) * dT;
        double dL_mm    = dL_metre * 1000.0;
        double L_son    = L0 + dL_metre;
        *(sonuclar + i) = dL_mm;

        printf("%-10s: dL = %.2f mm | L = %.6f m\n", *(malzemeler + i), dL_mm, L_son);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %s (%.2f mm)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %s (%.2f mm)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum     : Genlesme katsayisi yuksek olan Kursun boyca en fazla degisimi gosterir.\n");

    free(sonuclar);
}

/* 2.6. Hacimce Genleşme Deneyi: dV = V0 * (3 * alpha) * dT (cm^3) */
void deney6_HacimceGenlesme(const char *const *malzemeler, const double *alpha, const char *muhendis, const char *sicilNo) {
    double V0, dT;
    printf("Cismin ilk hacmi V0 (m^3)       : ");
    scanf("%lf", &V0);
    printf("Sicaklik degisimi deltaT (C)    : ");
    scanf("%lf", &dT);
    temizleTampon();

    V0 = pozitifYap(V0);

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double dV_m3 = V0 * (3.0 * (*(alpha + i))) * dT;
        *(sonuclar + i) = dV_m3 * 1e6; /* m^3 -> cm^3 donusumu */
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "V0 = %.4f m^3, dT = %.2f C", V0, dT);
    tutanakBasligiYazdir(muhendis, sicilNo, 6, "Hacimce Genlesme", bilgi);
    sonuclariYazdir(malzemeler, sonuclar, "dV", "cm^3", 2);
    printf("Yorum     : Izotrop katilarda hacimce genlesme katsayisi 3*alpha olarak hesaplanmistir.\n");

    free(sonuclar);
}

/* 2.7. Isı İletimi Deneyi: P = k * A * (T1 - T2) / d */
void deney7_IsiIletimi(const char *const *malzemeler, const double *k, const char *muhendis, const char *sicilNo) {
    double A, d, T1, T2;
    printf("Levhanin alani A (m^2)          : ");
    scanf("%lf", &A);
    A = pozitifYap(A);

    do {
        printf("Levhanin kalinligi d (m) [d!=0] : ");
        scanf("%lf", &d);
        d = pozitifYap(d);
        if (d == 0.0) {
            printf("[UYARI] Kalinlik sifir olamaz! Yeniden giriniz.\n");
        }
    } while (d == 0.0);

    printf("Sicak taraf sicakligi T1 (C)    : ");
    scanf("%lf", &T1);
    printf("Soguk taraf sicakligi T2 (C)    : ");
    scanf("%lf", &T2);
    temizleTampon();

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * A * (T1 - T2)) / d;
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "A = %.2f m^2, d = %.3f m, T1 = %.2f C, T2 = %.2f C", A, d, T1, T2);
    tutanakBasligiYazdir(muhendis, sicilNo, 7, "Isi Iletimi", bilgi);
    sonuclariYazdir(malzemeler, sonuclar, "P", "W", 2);
    printf("Yorum     : Gumus en iyi isi iletkeni iken Cam en iyi isi yalitkani olarak davranir.\n");

    free(sonuclar);
}

/* 2.8. Isıtıcı Süresi Deneyi: t = (m * c * dT) / P */
void deney8_IsiticiSuresi(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo) {
    double m, dT, P;
    printf("Cismin kutlesi m (kg)           : ");
    scanf("%lf", &m);
    m = pozitifYap(m);

    do {
        printf("Istenen sicaklik artisi dT (C)  : ");
        scanf("%lf", &dT);
        if (dT < 0.0) {
            printf("[UYARI] Isitici sogutma yapamaz! deltaT negatif olamaz, yeniden giriniz.\n");
        }
    } while (dT < 0.0);

    do {
        printf("Isitici gucu P (W) [P != 0]     : ");
        scanf("%lf", &P);
        P = pozitifYap(P);
        if (P == 0.0) {
            printf("[UYARI] Isitici gucu sifir olamaz! Yeniden giriniz.\n");
        }
    } while (P == 0.0);
    temizleTampon();

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "m = %.2f kg, dT = %.2f C, P = %.2f W", m, dT, P);
    tutanakBasligiYazdir(muhendis, sicilNo, 8, "Isitici Suresi", bilgi);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sureSn = (m * (*(c + i)) * dT) / P;
        *(sonuclar + i) = sureSn;

        int dakika = (int)(sureSn / 60.0);
        double kalanSn = sureSn - (dakika * 60.0);
        printf("%-10s: t = %.2f s (%02d:%05.2f dk:sn)\n", *(malzemeler + i), sureSn, dakika, kalanSn);
    }

    int maxIndis = 0, minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("------------------------------------------------------------\n");
    printf("En yuksek : %s (%.2f s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis));
    printf("En dusuk  : %s (%.2f s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis));
    printf("Yorum     : Ozgul isisi yuksek olan Aluminyum hedef sicakliga en gec ulasir.\n");

    free(sonuclar);
}

/* 2.9. Isıl Denge (Kalorimetre) Deneyi */
void deney9_IsilDenge(const char *const *malzemeler, const double *c, const char *muhendis, const char *sicilNo) {
    double m1, T1, m2, T2;
    do {
        printf("Malzeme kutlesi m1 (kg)         : ");
        scanf("%lf", &m1);
        m1 = pozitifYap(m1);

        printf("Su kutlesi m2 (kg)              : ");
        scanf("%lf", &m2);
        m2 = pozitifYap(m2);

        if (m1 == 0.0 && m2 == 0.0) {
            printf("[UYARI] m1 ve m2 ayni anda sifir olamaz! Iki degeri yeniden giriniz.\n");
        }
    } while (m1 == 0.0 && m2 == 0.0);

    printf("Malzeme ilk sicakligi T1 (C)    : ");
    scanf("%lf", &T1);
    printf("Su ilk sicakligi T2 (C)         : ");
    scanf("%lf", &T2);
    temizleTampon();

    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = (m1 * (*(c + i)) * T1) + (m2 * C_SU * T2);
        double payda = (m1 * (*(c + i))) + (m2 * C_SU);
        *(sonuclar + i) = pay / payda;
    }

    char bilgi[128];
    snprintf(bilgi, sizeof(bilgi), "m1=%.2f kg, T1=%.2f C | m2=%.2f kg, T2=%.2f C", m1, T1, m2, T2);
    tutanakBasligiYazdir(muhendis, sicilNo, 9, "Isil Denge (Kalorimetre)", bilgi);
    sonuclariYazdir(malzemeler, sonuclar, "T_son", "C", 2);

    if (T1 > T2) {
        printf("Yorum     : Malzeme isi verdi, su isi aldi.\n");
    } else if (T1 < T2) {
        printf("Yorum     : Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum     : Isi alisverisi olmadi.\n");
    }

    free(sonuclar);
}