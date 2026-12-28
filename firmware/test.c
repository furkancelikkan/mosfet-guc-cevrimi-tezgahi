#include "saglik.h"
#include "tezgah.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static int hata, sayi;
#define BEKLE(x) do { sayi++; if (!(x)) { hata++; printf("HATA %s:%d %s\n", __func__, __LINE__, #x); } } while (0)

static const saglik_ayar_t SA = { 2.2f, 2.0f, 0.0f, 80.0f, 5, 20, 5, 0.10f, 0.20f };
static const tz_ayar_t TA = { 30000, 2, 3, 100, 11.0f, 5.0f, 0.5f, 90.0f, 10 };

static float gurultu(void) { return 2.0f * (float)rand() / (float)RAND_MAX - 1.0f; }
static float vds(float r25, float i, float t) { return r25 * powf((t + 273.15f) / 298.15f, 2.2f) * i; }

static void saglik_sabit_parca_uyari_vermez(void)
{   /* sıcaklık 25-50 C gezinir, okuma +-1 K ve +-%0.5 hatalı: 20 000 çevrimde yanlış uyarı olmamalı */
    saglik_t s; saglik_baslat(&s, &SA);
    for (int k = 0; k < 20000; k++) {
        float t = 37.0f + 12.0f * sinf(k * 0.001f);
        saglik_guncelle(&s, vds(0.18f, 8.0f, t) * (1 + 0.005f * gurultu()), 8.0f, t + gurultu());
    }
    BEKLE(s.durum == SAGLIK_NORMAL);
    BEKLE(fabsf(s.kayma) < 0.02f);
}

static void saglik_yavas_artisi_sirayla_bildirir(void)
{
    saglik_t s; saglik_baslat(&s, &SA);
    int uy = -1, son = -1;
    for (int k = 0; k < 4000; k++) {
        float r = 0.18f * (1.0f + (k > 500 ? 0.0001f * (k - 500) : 0.0f));
        saglik_durum_t d = saglik_guncelle(&s, vds(r, 8, 35) * (1 + 0.005f * gurultu()), 8, 35 + gurultu());
        if (d == SAGLIK_UYARI && uy < 0) uy = k;
        if (d == SAGLIK_OMUR_SONU && son < 0) son = k;
    }
    BEKLE(uy > 1400 && uy < 1600);   /* %10: k = 1500 */
    BEKLE(son > 2400 && son < 2600); /* %20: k = 2500 */
}

static void saglik_seri_direnci_gorur(void)
{   /* laboratuvar doğrulaması: 180 mOhm parçaya 22 ve 47 mOhm seri direnç */
    const float ek[2] = { 0.022f, 0.047f };
    const saglik_durum_t bek[2] = { SAGLIK_UYARI, SAGLIK_OMUR_SONU };
    for (int j = 0; j < 2; j++) {
        saglik_t s; saglik_baslat(&s, &SA);
        for (int k = 0; k < 50; k++) saglik_guncelle(&s, vds(0.18f, 8, 35), 8, 35);
        for (int k = 0; k < 50; k++) saglik_guncelle(&s, vds(0.18f, 8, 35) + ek[j] * 8, 8, 35);
        BEKLE(s.durum == bek[j]);
    }
}

static void saglik_bozuk_olcumu_saymaz(void)
{
    saglik_t s; saglik_baslat(&s, &SA);
    for (int k = 0; k < 50; k++) saglik_guncelle(&s, vds(0.18f, 8, 35), 8, 35);
    for (int k = 0; k < 100; k++) {
        saglik_guncelle(&s, NAN, 8, 35);
        saglik_guncelle(&s, 2, 0.1f, 35);
        saglik_guncelle(&s, 2, 8, 300);
    }
    BEKLE(s.durum == SAGLIK_NORMAL && s.gecersiz == 300);
    for (int k = 0; k < 40; k++) /* onda bir aykırı değer */
        saglik_guncelle(&s, vds(0.18f, 8, 35) * (k % 10 == 0 ? 3.0f : 1.0f), 8, 35);
    BEKLE(s.durum == SAGLIK_NORMAL);
}

static tz_giris_t ideal(const tz_cikis_t *c)
{
    tz_giris_t g = { { 0, 0 }, { 40, 40 }, true, false };
    int n = c->kol[0] + c->kol[1];
    for (int k = 0; k < 2; k++) if (c->kol[k]) g.i[k] = 8.0f / (float)n;
    return g;
}

static void tezgah_sirasi_ve_akim_yolu(void)
{
    tezgah_t z; tezgah_baslat(&z, &TA);
    tz_cikis_t c = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    long ikisi_kapali = 0, soguk[2] = { 0, 0 }, sicak[2] = { 0, 0 }, diyot[2] = { 0, 0 }, n = 0;
    do {
        tz_giris_t g = ideal(&c);
        c = tezgah_adim(&z, &g);
        if (z.durum >= TZ_ON_AKIM && z.durum <= TZ_ORTAK10 && !c.kol[0] && !c.kol[1]) ikisi_kapali++;
        for (int k = 0; k < 2; k++) {
            soguk[k] += c.olc_soguk[k]; sicak[k] += c.olc_sicak[k]; diyot[k] += c.olc_diyot[k];
            if (c.olc_diyot[k]) BEKLE(!c.kol[k]);
            if (c.olc_soguk[k]) BEKLE(c.kol[k]);
        }
    } while (z.durum != TZ_BITTI && z.durum != TZ_ARIZA && ++n < 2000000);
    BEKLE(z.durum == TZ_BITTI && z.cevrim == 10);
    BEKLE(ikisi_kapali == 0);
    for (int k = 0; k < 2; k++) BEKLE(soguk[k] == 10 && sicak[k] == 10 && diyot[k] == 10);
    BEKLE(!c.kol[0] && !c.kol[1]);
}

static tz_ariza_t bozarak_calistir(void (*boz)(tz_giris_t *, const tezgah_t *), long *gecikme)
{
    tezgah_t z; tezgah_baslat(&z, &TA);
    tz_cikis_t c = { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } };
    long t0 = -1;
    for (long n = 0; n < 200000; n++) {
        tz_giris_t g = ideal(&c);
        if (n > 1000) { boz(&g, &z); if (t0 < 0) t0 = n; }
        c = tezgah_adim(&z, &g);
        if (z.durum == TZ_ARIZA) {
            *gecikme = n - t0;
            BEKLE(!c.kol[0] && !c.kol[1]);
            tz_giris_t t = { { 0, 0 }, { 25, 25 }, true, false };
            for (int k = 0; k < 100; k++) c = tezgah_adim(&z, &t);
            BEKLE(z.durum == TZ_ARIZA && !c.kol[0] && !c.kol[1]); /* kendiliğinden kalkmaz */
            return z.ariza;
        }
    }
    return TZ_YOK;
}
static void b_akim(tz_giris_t *g, const tezgah_t *z) { (void)z; g->i[0] = 12; }
static void b_isi(tz_giris_t *g, const tezgah_t *z) { (void)z; g->t_kilif[1] = 95; }
static void b_ntc(tz_giris_t *g, const tezgah_t *z) { (void)z; g->t_kilif[0] = NAN; }
static void b_acik(tz_giris_t *g, const tezgah_t *z) { if (z->durum == TZ_KOL0) g->i[0] = 0; }
static void b_kisa(tz_giris_t *g, const tezgah_t *z) { if (z->durum == TZ_KOL0) g->i[0] = g->i[1] = 4; }
static void b_dur(tz_giris_t *g, const tezgah_t *z) { (void)z; g->dur = true; }

static void tezgah_arizalari_yakalar(void)
{
    long d;
    BEKLE(bozarak_calistir(b_akim, &d) == TZ_ASIRI_AKIM && d == 0);
    BEKLE(bozarak_calistir(b_isi, &d) == TZ_ASIRI_SICAKLIK && d == 0);
    BEKLE(bozarak_calistir(b_ntc, &d) == TZ_ALGILAYICI && d == 2);
    BEKLE(bozarak_calistir(b_acik, &d) == TZ_KOL_ACIK);
    BEKLE(bozarak_calistir(b_kisa, &d) == TZ_KOL_KISA);
    BEKLE(bozarak_calistir(b_dur, &d) == TZ_DURDURMA && d == 0);
}

int main(void)
{
    srand(1);
    saglik_sabit_parca_uyari_vermez();
    saglik_yavas_artisi_sirayla_bildirir();
    saglik_seri_direnci_gorur();
    saglik_bozuk_olcumu_saymaz();
    tezgah_sirasi_ve_akim_yolu();
    tezgah_arizalari_yakalar();
    printf("%d kontrol, %d hata\n", sayi, hata);
    return hata != 0;
}
