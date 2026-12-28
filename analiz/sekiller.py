"""Rapor şekilleri. Kullanım: python3 -I sekiller.py <analiz kl> <benzetim kl> <device_minutes.csv> <çıktı kl>"""
import sys; sys.path.insert(0,sys.argv[1])
import numpy as np,pandas as pd,matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from isil_model import cevrim,ciplak
B,O,A='#257de0','#f47230','#00b894'; INK,SEC='#191919','#666666'
plt.rcParams.update({'font.family':'DejaVu Sans','font.size':10,'axes.edgecolor':'#cccccc','axes.labelcolor':SEC,'xtick.color':SEC,'ytick.color':SEC,
 'axes.spines.top':False,'axes.spines.right':False,'axes.grid':True,'grid.color':'#ececec','axes.axisbelow':True,'text.color':INK,'axes.titlelocation':'left','axes.titlesize':11})
out=sys.argv[4]
# 1 isıl
fig,ax=plt.subplots(1,2,figsize=(10,3.8),sharey=True)
C,Rc,Ta,P=2.,31.,25.,14.
t=np.arange(0,240,.1); T=np.empty_like(t); T[0]=45; on=True
for k in range(1,len(t)):
    T[k]=T[k-1]+.1*((P if on else 0)-(T[k-1]-Ta)/Rc)/C
    if on and T[k]>=125: on=False
    elif not on and T[k]<=45: on=True
ax[0].plot(t,T,color=B,lw=2); ax[0].set_title('Soğutucusuz: çevrim yaklaşık 113 s'); ax[0].set_ylabel('Sıcaklık (°C)')
ax[0].text(60,118,'kılıf',color=INK)
x=np.array(cevrim(.2,3.1,8,iz=True,n=8)['iz']); tt=np.arange(len(x))*1e-3
ax[1].plot(tt[::10],x[::10,0],color=B,lw=2,label='Yonga'); ax[1].plot(tt[::10],x[::10,1],color=O,lw=2,label='Kılıf')
ax[1].set_title('Soğutuculu, 8 A, 3 s + 3 s: çevrim 6 s'); ax[1].legend(frameon=False,loc='upper right',ncol=2,bbox_to_anchor=(1,1.02))
ax[1].set_ylim(20,145)
for a in ax: a.set_xlabel('Zaman (s)')
fig.tight_layout(); fig.savefig(out+'/S1_isil_cevrim.png',dpi=170); plt.close(fig)
# 2 akım darbesi
fig,ax=plt.subplots(figsize=(8,3.8))
for f,c,l in(('tek_kol',B,'Tek kol: akım her çevrimde kesiliyor'),('iki_kol',O,'İki kol: akım hep bir yoldan akıyor')):
    a=np.loadtxt(f'{sys.argv[2]}/{f}.txt'); m=(a[:,0]>.9e-3)&(a[:,0]<2e-3); ax.plot((a[m,0]-1e-3)*1e3,a[m,3]*100,color=c,lw=2,label=l)
ax.axhline(38,color=SEC,lw=1,ls=(0,(4,3))); ax.text(.995,39.2,'IRF520N darbe akımı sınırı 38 A',ha='right',color=SEC,fontsize=9)
ax.set_xlabel('Kolun açılmasından sonra geçen süre (ms)'); ax.set_ylabel('Numune akımı (A)'); ax.set_ylim(0,62); ax.set_xlim(-.1,1)
ax.set_title('Kaynağın çıkış kondansatörü 1000 µF varsayıldı (benzetim)'); ax.legend(frameon=False,loc='upper right')
fig.tight_layout(); fig.savefig(out+'/S2_akim_darbesi.png',dpi=170); plt.close(fig)
# 3 NASA
d=pd.read_csv(sys.argv[3]); fig,ax=plt.subplots(figsize=(8,3.8))
for dev,sp,c in((26,230,B),(29,220,O),(41,250,A)):
    g=d[(d.device==dev)&(d.stress==1)].sort_values(['run','t']); g=g[(g.t_flange-sp).abs()<8]
    r=(g.vds_on/g.id_on)/((g.t_flange+273.15)/298.15)**1.6; r=r.rolling(5,min_periods=1).median()
    y=(r/r.iloc[5:15].mean()-1)*100; m=g.t<=200
    ax.plot(g.t[m],y[m],color=c,lw=2,label=f'Numune {dev}, {sp} °C')
for y,s in((10,'uyarı %10'),(20,'ömür sonu %20')): ax.axhline(y,color=SEC,lw=1,ls=(0,(4,3))); ax.text(200,y+1,s,ha='right',color=SEC,fontsize=9)
ax.set_xlabel('Stres süresi (dakika)'); ax.set_ylabel('Düzeltilmiş RDS(on) kayması (%)'); ax.legend(frameon=False,loc='upper left'); ax.set_title('NASA IRF520N verisi, bizim düzeltme yöntemimizle')
ax.set_xlim(0,202); fig.tight_layout(); fig.savefig(out+'/S3_nasa_kayma.png',dpi=170)
