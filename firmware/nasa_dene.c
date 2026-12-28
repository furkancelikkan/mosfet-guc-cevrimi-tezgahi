/* stdin: "dakika v i t_c" satırları. NASA dakika özetleriyle sağlık göstergesini dener.
 * us: komut satırı. NASA verisi sıcakta ölçüldüğü için sıcaklık penceresi geniştir. */
#include "saglik.h"
#include <stdio.h>
#include <stdlib.h>
int main(int argc, char **argv)
{
    saglik_ayar_t a = { argc > 1 ? strtof(argv[1], NULL) : 2.2f, 1.0f, 150.0f, 300.0f, 5, 10, 3, 0.10f, 0.20f };
    saglik_t s; saglik_baslat(&s, &a);
    float t, v, i, c, uy = -1, son = -1, enb = 0;
    while (scanf("%f %f %f %f", &t, &v, &i, &c) == 4) {
        saglik_durum_t d = saglik_guncelle(&s, v, i, c);
        if (d == SAGLIK_UYARI && uy < 0) uy = t;
        if (d == SAGLIK_OMUR_SONU && son < 0) son = t;
        if (s.kayma > enb) enb = s.kayma;
    }
    printf("%.0f %.0f %.3f %.4f %u\n", (double)uy, (double)son, (double)enb, (double)s.r0, (unsigned)s.gecersiz);
    return 0;
}
