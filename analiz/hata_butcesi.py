"""Soğuk RDS(on) kaymasının ölçüm belirsizliği (referansa göre, tek çevrim). Bütün girdiler VARSAYIMDIR,
devre kurulunca ölçülüp değiştirilecek. Sabit kazanç hataları kaymada sadeleşir, yalnız zamanla değişenler sayılır."""
import numpy as np
US=2.2; I=8.0; T=313.0
def butce(R,dT=1.0,Vof=1e-3,kont=0.5e-3):
    V=R*I
    k={'sicaklik okuma/esitleme (+-%.1f K)'%dT:US*dT/T,
       'gerilim kanali kaymasi (%.1f mV)'%(Vof*1e3):Vof/V,
       'sont kaymasi (50 ppm/K x 20 K)':50e-6*20,
       'akim kanali kaymasi (0,3 mV / 80 mV)':0.3e-3/80e-3,
       'ADC niceleme (12 bit, 3,3 V, 16 ort., bolucu 2)':2*3.3/4096/np.sqrt(12)/4/V,
       'temas direnci degisimi (%.1f mOhm)'%(kont*1e3):kont/R}
    return k,np.sqrt(sum(v*v for v in k.values()))
if __name__=='__main__':
    for ad,R in(('IRF520N 0,200 ohm',.2),('IRFZ44N 17,5 mohm',.0175)):
        for kont,y in((0.5e-3,'Kelvin uclar bacakta'),(5e-3,'Kelvin yok')):
            k,s=butce(R,kont=kont); print(f'{ad}, {y}: toplam +-%{100*s:.2f}  (tek standart sapma yerine sinir degerlerin karekok toplami)')
            if kont<1e-3:
                for a,v in k.items(): print(f'     {a:52s} %{100*v:.2f}')
