"""TO-220 güç çevrimi için elektro-ısıl model.
Datasheet: R25 (maks), RthJC (maks), RthCS 0,5 K/W tipik.
C_KILIF ve bare Rca: NASA ham verisinden (nasa_isil_parametre.py): C 1,5-2,6 J/K, Rca 30-36 K/W.
Varsayım (ölçülecek): yonga ısı sığası CJ, RDS(on) ~ (T/298)^2,2, soğutucu 35 C sabit."""
import numpy as np
from scipy.optimize import brentq
C_KILIF=2.0; CJ=0.01; US=2.2
PARCA={'IRF520N':(0.200,3.1),'IRF540N':(0.044,1.15),'IRFZ44N':(0.0175,1.5)}
def R(T,R25): return R25*((T+273)/298)**US
def cevrim(R25,Rjc,I,ton=3.,toff=3.,Rcs=0.5,Ths=35.,Ck=C_KILIF,n=6,dt=1e-3,P=None,iz=False):
    Tj=Tc=Ths; tr=[]
    for c in range(n):
        for k in range(int(ton/dt)):
            p=P if P else I*I*R(Tj,R25); q=(Tj-Tc)/Rjc
            Tj+=dt*(p-q)/CJ; Tc+=dt*(q-(Tc-Ths)/Rcs)/Ck
            if iz: tr.append((Tj,Tc))
            if Tj>300: return dict(kacak=True)
        mx,cm,pm=Tj,Tc,p
        for k in range(int(toff/dt)):
            q=(Tj-Tc)/Rjc; Tj-=dt*q/CJ; Tc+=dt*(q-(Tc-Ths)/Rcs)/Ck
            if iz: tr.append((Tj,Tc))
    return dict(kacak=False,Tjmax=mx,dTj=mx-Tj,Tcmax=cm,P=pm,kalan=Tj-Ths,iz=tr)
def akim(R25,Rjc,hedef,**k):
    g=lambda I:(300 if (x:=cevrim(R25,Rjc,I,n=3,**k))['kacak'] else x['dTj'])-hedef
    return brentq(g,1,14 if R25>.1 else 80,xtol=.02)
def ciplak(dT,P,Ta,C=2.0,Rc=31,Tmin=None):
    """soğutucusuz, kılıf sıcaklığı Tmin..Tmin+dT; doğal taşınım"""
    a=C*Rc; Tm=Tmin+dT; ts=Ta+P*Rc
    return (a*np.log((ts-Tmin)/(ts-Tm)) if ts>Tm else np.inf), a*np.log((Tm-Ta)/(Tmin-Ta))
if __name__=='__main__':
    print('1) Sogutucusuz (NASA tipi), kilif 45->125 C')
    for P in(8,14): print(f'   P={P} W: isitma {ciplak(80,P,25,Tmin=45)[0]:.0f} s, soguma {ciplak(80,P,25,Tmin=45)[1]:.0f} s')
    print('2) Kanal iletimiyle, sogutuculu, 3+3 s, 10 A')
    for p,(r,j) in PARCA.items():
        x=cevrim(r,j,10); print('  ',p,'ISIL KACAK' if x['kacak'] else f"P={x['P']:.1f} W dTj={x['dTj']:.0f} K", f"| 80 K icin gereken akim {akim(r,j,80):.1f} A")
    print('3) IRF520N parca dagilimi: 80 K ve 100 K icin akim, ve akim %5 fazla olursa')
    for r in(.15,.2):
        for j in(2.0,3.1):
            for h in(80,100):
                I=akim(r,j,h); y=cevrim(r,j,I*1.05)
                print(f"   R25={r} RthJC={j} hedef {h} K: I={I:.2f} A P={cevrim(r,j,I)['P']:.0f} W; +%5 akim -> "+('ISIL KACAK' if y['kacak'] else f"{y['dTj']:.0f} K"))
    print('4) sure duyarliligi (R25 .2, RthJC 3.1, 8 A)')
    for t in(1,2,3,5):
        x=cevrim(.2,3.1,8,ton=t,toff=t); print(f"   ton=toff={t} s: dTj={x['dTj']:.0f} K, Tjmax={x['Tjmax']:.0f}, soguma sonu kalan {x['kalan']:.2f} K")
    print('5) dogrusal bolge (sabit guc) ile 80 K:')
    for p,(r,j) in PARCA.items():
        P=brentq(lambda P:cevrim(r,j,0,P=P,n=2).get('dTj',300)-80,5,120); print(f'   {p}: {P:.0f} W, 10 A ile VDS={P/10:.1f} V')
    print('6) 6 s cevrimde toplam sure:',{n:f'{n*6/3600:.0f} sa' for n in(2000,10000,20000,100000)})
