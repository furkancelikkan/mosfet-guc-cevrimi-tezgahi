# MOSFET güç çevrimi tezgâhı

IRF520N numunelerini kendi iletim kaybıyla ısıtıp soğutan, RDS(on) kaymasından yaşlanmayı izleyen iki kollu deney düzeneği.

**Durum: ön tasarım (v0.1).** Bütün sayılar hesap veya benzetimdir. Kart üretilmedi, ölçüm yapılmadı, yazılım gerçek karta yüklenmedi.

![Tezgâhın kesiti](3b/08_kesit.png)

| Büyüklük | Hedef |
|---|---|
| Akım | 8–10 A, iki kol sırayla |
| Yonga sıcaklık salınımı | yaklaşık 80 K |
| Çevrim | 3 s ısıtma, 3 s soğutma |
| RDS(on) kaymasında belirsizlik | bütçe ±%0,8 |

## Klasörler

- `D3_Tasarim_Raporu_v0.1.md`: tasarım kararları, hesaplar ve açık sorular
- `analiz/`: ısıl model ve hata bütçesi (Python, numpy ve scipy ister)
- `benzetim/`: tek ve iki kollu güç devresi (ngspice)
- `firmware/`: sağlık göstergesi ve durum makinesi (C11), bilgisayarda sınanır
- `3b/`: gövde ve yerleşim (STEP, 3MF)

## Çalıştırma

    cd firmware && make
    cd analiz && python3 isil_model.py

## Veri kaynağı

NASA Ames MOSFET Thermal Overstress verisi depoda yoktur. Yazılım denemesinde kullanılan dakika özetleri üçüncü bir kişinin lisanssız deposundan geldiği için dosyalar ve onlardan çizilen grafik buraya konmadı.
