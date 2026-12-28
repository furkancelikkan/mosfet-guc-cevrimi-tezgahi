"""Sağlık göstergesini NASA dakika özetleriyle dener. Kullanım: python3 -I nasa_dogrula.py device_minutes.csv cohort.csv nasa_dene
Yalnız hedef sıcaklığa ulaşıldıktan sonraki stres dakikaları kullanılır (flanş, ayarın 8 C yakınında)."""
import sys,subprocess,numpy as np,pandas as pd
d=pd.read_csv(sys.argv[1]); k=pd.read_csv(sys.argv[2]); exe=sys.argv[3]
for us in('1.6','2.2'):
    print(f'us={us}\n numune ayar  ariza[dk]  tur            uyari(%10) omur sonu(%20) enbuyuk kayma')
    for _,c in k.sort_values('device').iterrows():
        g=d[(d.device==c.device)&(d.stress==1)].sort_values(['run','t']).reset_index(drop=True)
        g=g[(g.t_flange-c.setpoint).abs()<8]
        # numunenin toplam stres dakikası, cohort.csv ile aynı eksen
        s=''.join(f'{t} {v} {i} {T}\n' for t,v,i,T in zip(g.t,g.vds_on,g.id_on,g.t_flange))
        o=subprocess.run([exe,us],input=s,capture_output=True,text=True).stdout.split()
        f='yok' if pd.isna(c.t_fail) else f'{c.t_fail:.0f}'
        print(f' {int(c.device):4d}  {c.setpoint:.0f}  {f:>6s} /{c.observed_min:.0f}  {str(c.fail_kind):14s} {o[0]:>6s} {o[1]:>10s} {float(o[2])*100:10.0f}%  gecersiz {o[4]}')
