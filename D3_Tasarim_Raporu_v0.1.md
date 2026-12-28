# MOSFET Güç Çevrimi Tezgâhı: Ön Tasarım Raporu v0.1

22 Aralık 2026. Bütün sayılar hesap veya benzetimdir, henüz ölçüm yoktur.

## 1. Sonuç

- **Numune IRF520N olmalı.** 10 A'lik laboratuvar kaynağıyla kendi iletim kaybıyla ısınabilen tek aday bu. İHA sürücüsü sınıfındaki düşük dirençli parçalar 10 A'de yalnız 4–8 K ısınıyor.
- **Soğutucu şart.** Çıplak TO-220'de 80 K'lik bir çevrim yaklaşık 2 dakika sürüyor. Soğutucuyla 6 saniyeye iniyor.
- **Devre iki kollu olmalı.** Tek kolda akım her çevrimde kesilir ve kaynağın çıkış kondansatörü MOSFET'e boşalır.
- **80 K'lik çevrimle ders süresinde bozulma beklemiyoruz.** Görünür yaşlanma için ayrı bir yüksek sıcaklık deneyi gerekir. Bu deney hocanın iznine bağlıdır.

## 2. Hedef değerler

| Büyüklük | Değer | Dayanak |
|---|---|---|
| Numune | IRF520N, TO-220, aynı partiden | §3 |
| Akım | Numuneye göre 8–10 A, deney boyunca sabit | §3 |
| Yonga sıcaklık salınımı | ~80 K (35 → 115 °C) | §3 |
| Çevrim | 3 s ısıtma + 3 s soğutma | §3 |
| Aynı anda numune | 2 | §4 |
| 2.000 / 20.000 çevrim | 3 saat / 33 saat | hesap |
| RDS(on) kaymasında belirsizlik | hedef ±%2, bütçe ±%0,8 | §5 |
| Uyarı / ömür sonu | +%10 / +%20 | %20: Baba 2021; %10 bizim seçimimiz |

## 3. Isıl hesap

**Kılıfın ısınma hızı.** NASA'nın açık IRF520N verisindeki üç ham koşuya tek kütleli model oturtuldu (soğutucusuz, flanş termokuplu).

| Koşu | Isı sığası | Kılıf-ortam direnci | Zaman sabiti | Model hatası (standart sapma) |
|---|---|---|---|---|
| Test 27 | 1,97 J/K | 31,0 K/W | 61 s | 2,0 °C |
| Test 28 | 2,61 J/K | 30,3 K/W | 79 s | 2,9 °C |
| Test 8 | 1,52 J/K | 36,3 K/W | 55 s | 3,0 °C |

Soğutucusuz 45 → 125 °C ısınma 14 W ile 13 s, geri soğuma 100 s sürer.

![Isıl çevrim](sekil/S1_isil_cevrim.png)

**Parça karşılaştırması.** Soğutucu 35 °C, 3 s + 3 s, datasheet'in en büyük RDS(on) ve RthJC değerleri:

| Parça | RDS(on) maks | RthJC maks | 10 A'de salınım | 80 K için gereken akım |
|---|---|---|---|---|
| IRF520N | 200 mΩ | 3,1 K/W | ısıl kaçak | 7,9 A |
| IRF540N | 44 mΩ | 1,15 K/W | 8 K | 25 A |
| AUIRFZ44N | 17,5 mΩ | 1,5 K/W | 4 K | 36 A |

IRF540N değerleri ikinci elden bir sayfadan alındı, orijinal PDF ile karşılaştırılacak.

**Gövde diyoduyla ısıtma önerisi geri çekildi.** 10 A'de IRF520N yalnız 28 K, diğerleri 13–16 K ısınıyor.

**Akım ayarı hassas.** RDS(on) ısındıkça artar, bu da kaybı artırır. Akım %5 fazla olursa salınım 80 K'den 97 K'ye çıkar. Bu yüzden:

- Her numunenin akımı başta ayrı ayarlanır. Parça dağılımına göre 7,9–11,0 A gerekebilir. Kaynak 10 A verdiği için en düşük dirençli numuneler hedefin altında kalabilir.
- Sonra akım ve süre sabit tutulur, yoksa yaşlanma kontrolcü tarafından gizlenir.
- Aynı anda çalışan iki numune benzer dirençte seçilir, çünkü akımı aynı kaynak veriyor.
- Kılıf sıcaklığı için bağımsız kesme bulunur.

**Soğutucu.** İki kol sırayla çalıştığı için soğutucu sürekli yaklaşık 23 W atar. 25 °C ortamda 35 °C'de kalmak için yaklaşık 0,43 K/W gerekir, yani fanlı bir işlemci soğutucusu sınıfı. Soğutucu daha sıcak kalırsa akım düşürülür.

## 4. Güç devresi

![Güç devresi](sekil/S4_guc_devresi.png)

- Bir numune ısınırken diğeri soğur. Akım kısa bir ortak iletimle öbür kola geçer, kaynak hiç açık devre kalmaz.
- Kesme anahtarı numuneden ayrıdır. Numune kısa devre olsa da akım kesilebilir.
- İki numunenin drain'i aynı düğümdedir. TO-220 sırt metali drain olduğu için ikisi aynı soğutucuya yalıtım pedi olmadan bağlanabilir. Soğutucu en çok 6 V'ta olur, gövdeye değmemelidir.
- Kol kapalıyken source düğümüne verilen yaklaşık 10 mA, gövde diyodundan geçer. Negatif besleme gerekmeden diyot gerilimi okunur. Benzetimde 0,65 V bulundu.

**Neden iki kol?** Çıkış kondansatörü 1000 µF varsayılarak yapılan ngspice benzetimi:

| Durum | Numunedeki tepe akım |
|---|---|
| Tek kol, 12 V sınır | 55 A |
| Tek kol, 6 V sınır | 31 A |
| İki kol, 50 µs ortak iletim | 12 A |

IRF520N'in darbe akımı sınırı 38 A'dir.

![Akım darbesi](sekil/S2_akim_darbesi.png)

Laboratuvar kaynağının gerçek kondansatörü bilinmiyor. MOSFET modeli de yaklaşık bir modeldir, üretici modeli değildir.

## 5. Ölçüm

| Ölçüm | Ne zaman | Ne işe yarar |
|---|---|---|
| Soğuk RDS(on) | Kol devraldıktan 0,3 ms sonra | Asıl yaşlanma göstergesi. Yonga ve kılıf sıcaklığı farkı 1 K'nin altında |
| Sıcak VDS | Isıtma sonunda | Isıl direnç artışını da görür |
| Diyot gerilimi | Kol kesildikten 0,3 ms sonra | Yonga sıcaklığı |
| NTC | Sürekli | Kılıf sıcaklığı ve koruma |

**VDS kenetleme devresine gerek kalmadı.** Kaynak 6 V ile sınırlı olduğu için 2'ye bölen bir fark yükselteci ADC aralığında kalır.

**Hata bütçesi** (referansa göre kayma, girdiler varsayım):

| Kaynak | IRF520N | 17,5 mΩ parça |
|---|---|---|
| Sıcaklık ±1 K | %0,70 | %0,70 |
| Akım kanalı | %0,37 | %0,37 |
| Temas direnci 0,5 mΩ | %0,25 | %2,86 |
| Gerilim kanalı 1 mV | %0,06 | %0,71 |
| Şönt ve ADC | %0,1 | %0,1 |
| **Toplam** | **±%0,8** | **±%3,1** |

En büyük hata sıcaklıktan geliyor, gerilimden değil. Kelvin uçlar bacağa bağlanmazsa toplam IRF520N'de ±%2,6'ya, 17,5 mΩ'luk parçada ±%29'a çıkar.

## 6. Yazılım

`firmware/` altında donanımdan bağımsız C çekirdeği var. Masaüstünde derlenip denendi, karta henüz yüklenmedi.

- `saglik.c`: sıcaklık düzeltmesi, referans, süzme, iki eşik. Bozuk ölçümü saymaz.
- `tezgah.c`: iki kolun sırası, ölçüm anları ve altı arıza türü. Arıza kilitlenir, kendiliğinden kalkmaz.
- `test.c`: 71 kontrolün hepsi geçiyor.

Testler bir hatayı buldu: bir kol kısa devre olduğunda akım ikiye bölündüğü için kod arızayı "açık devre" sanıyordu. Kontrol sırası düzeltildi.

Yazılım koruması tek başına yeterli değildir. Donanımsal aşırı akım kesmesi ve termostat ayrıca olacak.

## 7. NASA verisiyle deneme

Aynı `saglik.c`, NASA'nın 16 IRF520N numunesinin dakika özetlerinde çalıştırıldı.

- Kaydında arıza olan 14 numunenin 14'ünde %10 uyarısı verildi. 11'inde %20 eşiği de aşıldı.
- Arıza kaydı olmayan 2 numunede uyarı çıkmadı.
- Uyarı, verideki arıza anından 2–110 dakika **sonra** geldi, çünkü oradaki sınır 50 mΩ, yani yaklaşık %8. Yöntem bozulmayı tespit ediyor, önceden tahmin etmiyor.
- Sıcaklık üssü 1,6 yerine 2,2 alınırsa bir numune kaçıyor. Üs her numunede ölçülmeli.


Arıza saatleri ve dakika özetleri üçüncü bir kişinin NASA verisinden çıkardığı tablodan alındı. Yalnız iki sağlam numune olduğu için yanlış alarm oranı hakkında güçlü bir sonuç çıkmaz.

## 8. Deney planı

| Deney | Koşul | Ne gösterir | Süre |
|---|---|---|---|
| D0 | 1 numune, ısıtma denemesi | Isıl model doğru mu, devam mı tamam mı | 1 gün |
| D1 | Seri 22 ve 47 mΩ direnç | Ölçüm ve uyarı zinciri çalışıyor mu. Yaşlanma değildir | 1 gün |
| D2 | 4 numune, 80 K, 20.000 çevrim + 1 kontrol | Tezgâhın kararlılığı, belirsizlik | 67 saat |
| D3 | 200 °C üstü kılıf, NASA koşulu | Görünür RDS(on) artışı | numune başına yaklaşık 1–7 saat |

**D2'de neden bozulma beklemiyoruz?** TO-247 SiC parçalarda 90 K salınımla arıza 146.000 ile 900.000 çevrim arasında görülmüş (Hein 2025). Parça farklı olduğu için birebir taşınamaz ama 20.000 çevrimde düz bir eğri en olası sonuçtur. Bu da raporlanabilir bir sonuçtur.

**D3 riskleri.** Kılıf 175 °C sınırının üstüne çıkar ve lehimli bağlantı kullanılamaz. Vidalı veya sıkmalı bağlantı, metal kutu, duman algılama ve sürekli gözetim gerekir. Hocanın yazılı izni olmadan yapılmaz. NASA'da 230 °C'deki numunelerden biri 1.150 dakika dayandı, yani süre garanti değildir.

## 9. Şubat'taki devam kararı

D0'da şunların hepsi sağlanırsa kart tasarımına geçilir:

1. 10 A'i aşmadan en az 70 K salınım.
2. Çevrim en çok 10 s.
3. 100 çevrimde tepe sıcaklık ±3 K içinde.
4. Aynı numunenin soğuk RDS(on) tekrarı ±%1 içinde.

Birinci madde sağlanmazsa daha yüksek dirençli bir parça aranır. İkinci sağlanmazsa salınım 60 K'ye indirilir.

## 10. Doğrulanmayanlar

- Laboratuvar kaynağının çıkış kondansatörü, akım modunun geçiş hızı ve gerilim sınırı.
- Yonganın ısı sığası (0,01 J/K varsayıldı). 3 saniyelik çevrimi az etkiler, 0,3 ms'deki ölçümü etkiler.
- Piyasadaki IRF520N'lerin orijinal olup olmadığı.
- Sürücü, yükselteç, şönt ve kesme anahtarı için parça seçilmedi.
- Baba 2021'deki %20 sınırının bu parça için uygunluğu.

## Kaynaklar

1. Celaya, Saxena, Saha, Goebel, *MOSFET Thermal Overstress Aging Data Set*, NASA Ames. Yöntem: [PHM 2010 bildirisi](https://ntrs.nasa.gov/api/citations/20110014227/downloads/20110014227.pdf)
2. Dakika özetleri ve arıza saatleri: github.com/AbdurrahmanKazi/MosfetAgent
3. [IRF520N datasheet, Infineon](https://www.mouser.com/datasheet/2/196/Infineon_IRF520N_DataSheet_v01_01_EN-1228448.pdf)
4. [AUIRFZ44N datasheet, Infineon](https://www.mouser.com/datasheet/2/196/Infineon_AUIRFZ44N_DS_v01_02_EN-3160058.pdf)
5. Hein, Heimler, Lentzsch, Lutz, Basler, Microelectronics Reliability 170, 115786, 2025. [doi:10.1016/j.microrel.2025.115786](https://doi.org/10.1016/j.microrel.2025.115786)
6. Heimler, Richter, Lutz, Basler, Microelectronics Reliability 173, 115844, 2025. [doi:10.1016/j.microrel.2025.115844](https://doi.org/10.1016/j.microrel.2025.115844). Diyot sıcaklığı akım kesildikten 200 µs sonra okunmuş.
