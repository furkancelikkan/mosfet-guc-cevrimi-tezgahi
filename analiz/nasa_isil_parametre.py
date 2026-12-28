"""NASA MOSFET Thermal Overstress verisinden (IRF520N, TO-220, soğutucusuz) kılıf ısı sığası ve kılıf-ortam ısıl direnci.
Model: C dT/dt = u(t) P(t) - (T - Ta)/Rca.  T: flanş termokuplu.  u: ısıtma açık/kapalı.
Kullanım: python3 -I nasa_isil_parametre.py <npz klasörü>"""
import sys,numpy as np
from scipy.optimize import least_squares
def yukle(d,ad):
    a=np.load(f'{d}/{ad}.npz'); r=np.load(f'{d}/r2_{ad}.npz')['R']; S,P=a['S'],a['P']
    t0=S[0,0]; t=S[:,0]-t0; T=S[:,5]
    u=1-P[np.clip(np.searchsorted(P[:,0],S[:,0],'right')-1,0,None),7]
    p=np.interp(S[:,0],r[:,0],r[:,4]); return t,T,u,p
def sim(x,t,T0,u,p,Ta,blok):
    C,R=x; y=np.empty_like(t); y[0]=T0[0]
    for k in range(1,len(t)):
        if blok[k]: y[k]=T0[k]; continue
        dt=t[k]-t[k-1]; y[k]=y[k-1]+dt*(u[k-1]*p[k-1]-(y[k-1]-Ta)/R)/C
    return y
if __name__=='__main__':
    d=sys.argv[1]
    for ad in('Test_27_run_1','Test_28_run_1','Test_8_run_1'):
        t,T,u,p=yukle(d,ad); Ta=T[:20].min()
        # sıcaklığı her 60 s'de ölçüme sıfırla: uzun süreli kayma yerine yerel dinamiği eşle
        blok=np.r_[True,np.floor(t[1:]/60)!=np.floor(t[:-1]/60)]|np.r_[True,np.diff(t)>5]
        dt=np.diff(t)
        f=lambda x:(sim(x,t,T,u,p,Ta,blok)-T)
        s=least_squares(f,[1.5,30],bounds=([.3,5],[6,120]),loss='soft_l1',f_scale=2)
        e=f(s.x)
        print(f"{ad}: N={len(t)} sure={t[-1]/60:.0f} dk dt_med={np.median(dt):.2f} s dt_max={dt.max():.0f}  Ta={Ta:.1f}  isitma orani={u.mean():.2f}  C={s.x[0]:.2f} J/K  Rca={s.x[1]:.1f} K/W  tau={s.x[0]*s.x[1]:.0f} s  RMS={e.std():.1f} C")
