/* MOSFET sağlık göstergesi: sıcaklığa göre düzeltilmiş RDS(on) kayması.
 * Donanımdan bağımsızdır; her çevrimde soğuma sonunda alınan V, I, T ile çağrılır. */
#ifndef SAGLIK_H
#define SAGLIK_H
#include <stdbool.h>
#include <stdint.h>

typedef enum { SAGLIK_REFERANS, SAGLIK_NORMAL, SAGLIK_UYARI, SAGLIK_OMUR_SONU } saglik_durum_t;

typedef struct {
    float    us;            /* RDS(on) ~ (T/298 K)^us; her numunede ölçülür */
    float    i_min_a;       /* bunun altındaki akımda ölçüm geçersiz */
    float    t_min_c, t_max_c;
    uint16_t atla;          /* ilk çevrimler: ısıl arayüz oturur */
    uint16_t referans_n;    /* referans ortalaması için çevrim sayısı */
    uint8_t  onay_n;        /* eşik üst üste kaç çevrim aşılmalı */
    float    uyari, omur_sonu; /* bağıl kayma: 0.10, 0.20 */
} saglik_ayar_t;

typedef struct {
    saglik_ayar_t  a;
    saglik_durum_t durum;
    float    r0, toplam, suzgec, kayma;
    float    pencere[5];
    uint8_t  pencere_n, pencere_i, say_uyari, say_son;
    uint32_t gecerli, gecersiz;
} saglik_t;

void  saglik_baslat(saglik_t *s, const saglik_ayar_t *a);
float saglik_r25(const saglik_ayar_t *a, float v, float i, float t_c); /* <0: geçersiz */
saglik_durum_t saglik_guncelle(saglik_t *s, float v, float i, float t_c);
#endif
