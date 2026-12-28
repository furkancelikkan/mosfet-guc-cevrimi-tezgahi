#include "tezgah.h"
#include <math.h>
#include <string.h>

void tezgah_baslat(tezgah_t *z, const tz_ayar_t *a)
{
    memset(z, 0, sizeof *z);
    z->a = *a;
}

static void gec(tezgah_t *z, tz_durum_t d) { z->durum = d; z->t = 0; }
static void ariza(tezgah_t *z, tz_ariza_t a) { z->ariza = a; gec(z, TZ_ARIZA); }

static bool calisiyor(tz_durum_t d) { return d >= TZ_ON_AKIM && d <= TZ_ORTAK10; }

static void koru(tezgah_t *z, const tz_giris_t *g)
{
    const tz_ayar_t *a = &z->a;
    if (g->dur) { ariza(z, TZ_DURDURMA); return; }

    bool bozuk = false;
    for (int k = 0; k < 2; k++)
        if (!isfinite(g->i[k]) || !isfinite(g->t_kilif[k]) || g->t_kilif[k] < -20.0f) bozuk = true;
    if (bozuk) {
        if (++z->bozuk >= 3) ariza(z, TZ_ALGILAYICI);
        return;
    }
    z->bozuk = 0;

    if (g->i[0] + g->i[1] > a->i_maks_a) { ariza(z, TZ_ASIRI_AKIM); return; }
    if (g->t_kilif[0] > a->t_maks_c || g->t_kilif[1] > a->t_maks_c) { ariza(z, TZ_ASIRI_SICAKLIK); return; }

    if ((z->durum == TZ_KOL0 || z->durum == TZ_KOL1) && z->t >= a->t_otur) {
        int k = z->durum == TZ_KOL1;
        /* önce kısa devre: akım iki kola bölününce çalışan kol da düşük görünür */
        if (g->i[!k] > a->i_kacak_a) { ariza(z, TZ_KOL_KISA); return; }
        if (g->i[k] < a->i_min_a) { ariza(z, TZ_KOL_ACIK); return; }
    }
}

tz_cikis_t tezgah_adim(tezgah_t *z, const tz_giris_t *g)
{
    const tz_ayar_t *a = &z->a;
    if (calisiyor(z->durum)) koru(z, g);

    switch (z->durum) {
    case TZ_BEKLE:    if (g->basla && !g->dur) gec(z, TZ_ON_AKIM); break;
    case TZ_ON_AKIM:  /* iki kol açık: kaynak akımı oturana kadar yolu açık tut */
        if (z->t >= a->t_on_akim) gec(z, TZ_KOL0);
        break;
    case TZ_KOL0:     if (z->t >= a->t_kol) gec(z, TZ_ORTAK01); break;
    case TZ_ORTAK01:  if (z->t >= a->t_ortak) gec(z, TZ_KOL1); break;
    case TZ_KOL1:     if (z->t >= a->t_kol) gec(z, TZ_ORTAK10); break;
    case TZ_ORTAK10:
        if (z->t >= a->t_ortak) {
            z->cevrim++;
            gec(z, z->cevrim >= a->cevrim_hedef ? TZ_BITTI : TZ_KOL0);
        }
        break;
    default: break;
    }

    tz_cikis_t c;
    memset(&c, 0, sizeof c);
    tz_durum_t d = z->durum;
    c.kol[0] = d == TZ_KOL0 || d == TZ_ON_AKIM || d == TZ_ORTAK01 || d == TZ_ORTAK10;
    c.kol[1] = d == TZ_KOL1 || d == TZ_ON_AKIM || d == TZ_ORTAK01 || d == TZ_ORTAK10;
    if (d == TZ_KOL0 || d == TZ_KOL1) {
        int k = d == TZ_KOL1;
        c.olc_soguk[k]  = z->t == a->t_otur;
        c.olc_diyot[!k] = z->t == a->t_otur;
        c.olc_sicak[k]  = z->t + 1 == a->t_kol;
    }
    z->t++;
    return c;
}
