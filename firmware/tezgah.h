/* İki kollu güç çevrimi sırası ve yazılım koruması. 100 us'lik sabit adımda çağrılır.
 * Donanımsal aşırı akım ve termostat kesmesi bundan bağımsız çalışır; bu katman yedektir. */
#ifndef TEZGAH_H
#define TEZGAH_H
#include <stdbool.h>
#include <stdint.h>

typedef enum { TZ_BEKLE, TZ_ON_AKIM, TZ_KOL0, TZ_ORTAK01, TZ_KOL1, TZ_ORTAK10, TZ_BITTI, TZ_ARIZA } tz_durum_t;
typedef enum { TZ_YOK, TZ_ASIRI_AKIM, TZ_ASIRI_SICAKLIK, TZ_ALGILAYICI, TZ_KOL_ACIK, TZ_KOL_KISA, TZ_DURDURMA } tz_ariza_t;

typedef struct {
    uint32_t t_kol, t_ortak, t_otur, t_on_akim;  /* 100 us adım */
    float i_maks_a, i_min_a, i_kacak_a, t_maks_c;
    uint32_t cevrim_hedef;
} tz_ayar_t;

typedef struct { float i[2]; float t_kilif[2]; bool basla, dur; } tz_giris_t;

typedef struct {
    bool kol[2];         /* kol MOSFET'leri (numune + kesme anahtarı) */
    bool olc_soguk[2];   /* kol yeni devraldı: soğuk RDS(on) */
    bool olc_sicak[2];   /* ısıtma sonu */
    bool olc_diyot[2];   /* kol yeni kesildi: gövde diyodu Vf */
} tz_cikis_t;

typedef struct {
    tz_ayar_t a; tz_durum_t durum; tz_ariza_t ariza;
    uint32_t t, cevrim; uint8_t bozuk;
} tezgah_t;

void tezgah_baslat(tezgah_t *z, const tz_ayar_t *a);
tz_cikis_t tezgah_adim(tezgah_t *z, const tz_giris_t *g);
#endif
