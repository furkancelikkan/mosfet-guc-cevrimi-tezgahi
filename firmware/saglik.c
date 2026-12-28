#include "saglik.h"
#include <math.h>
#include <string.h>

void saglik_baslat(saglik_t *s, const saglik_ayar_t *a)
{
    memset(s, 0, sizeof *s);
    s->a = *a;
}

float saglik_r25(const saglik_ayar_t *a, float v, float i, float t_c)
{
    if (!isfinite(v) || !isfinite(i) || !isfinite(t_c)) return -1.0f;
    if (i < a->i_min_a || v <= 0.0f || t_c < a->t_min_c || t_c > a->t_max_c) return -1.0f;
    return (v / i) / powf((t_c + 273.15f) / 298.15f, a->us);
}

static float medyan(const float *p, uint8_t n)
{
    float b[5];
    for (uint8_t k = 0; k < n; k++) {
        float x = p[k];
        uint8_t j = k;
        while (j > 0 && b[j - 1] > x) { b[j] = b[j - 1]; j--; }
        b[j] = x;
    }
    return (n & 1u) ? b[n / 2] : 0.5f * (b[n / 2 - 1] + b[n / 2]);
}

static uint8_t say(uint8_t n, bool asildi, uint8_t ust)
{
    if (!asildi) return 0;
    return n < ust ? (uint8_t)(n + 1) : n;
}

saglik_durum_t saglik_guncelle(saglik_t *s, float v, float i, float t_c)
{
    float r = saglik_r25(&s->a, v, i, t_c);
    if (r < 0.0f) { s->gecersiz++; return s->durum; } /* bozuk ölçüm sayaçları etkilemez */
    s->gecerli++;

    s->pencere[s->pencere_i] = r;
    s->pencere_i = (uint8_t)((s->pencere_i + 1) % 5);
    if (s->pencere_n < 5) s->pencere_n++;
    float m = medyan(s->pencere, s->pencere_n);

    if (s->durum == SAGLIK_REFERANS) {
        if (s->gecerli <= s->a.atla) return s->durum;
        s->toplam += m;
        if (s->gecerli >= (uint32_t)s->a.atla + s->a.referans_n) {
            s->r0 = s->toplam / (float)s->a.referans_n;
            s->suzgec = s->r0;
            s->durum = SAGLIK_NORMAL;
        }
        return s->durum;
    }

    s->suzgec += 0.25f * (m - s->suzgec);
    s->kayma = s->suzgec / s->r0 - 1.0f;
    s->say_uyari = say(s->say_uyari, s->kayma >= s->a.uyari, s->a.onay_n);
    s->say_son = say(s->say_son, s->kayma >= s->a.omur_sonu, s->a.onay_n);
    if (s->say_son >= s->a.onay_n) s->durum = SAGLIK_OMUR_SONU; /* kilitli */
    else if (s->durum == SAGLIK_NORMAL && s->say_uyari >= s->a.onay_n) s->durum = SAGLIK_UYARI;
    return s->durum;
}
