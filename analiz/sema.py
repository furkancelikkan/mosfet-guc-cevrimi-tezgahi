import sys,schemdraw,schemdraw.elements as e
with schemdraw.Drawing(file=sys.argv[1],show=False,dpi=170) as d:
    d.config(fontsize=11,unit=2.4)
    src=d.add(e.SourceI().up().label('Lab kaynağı\n8 A sabit akım\n6 V sınır',loc='top',ofst=.15).length(9.6))
    d.add(e.Line().right().length(4.2)); n1=d.add(e.Dot())
    def kol(n,x):
        q=d.add(e.NFet(bulk=False).theta(0).reverse().anchor('drain').at((x,7.6)).label(f'DUT{n}\nIRF520N',loc='right',ofst=.15))
        d.add(e.Line().at((x,9.6)).to((x,7.6)))
        d.add(e.Line().at(q.source).down().length(.9)); s=d.add(e.Dot().label(f'S{n}  (10 mA diyot ölçüm akımı buradan)',loc='right',fontsize=8))
        w=d.add(e.NFet(bulk=False).theta(0).reverse().anchor('drain').at((x,s.center.y-.9)).label(f'Kesme\nanahtarı {n}',loc='right',ofst=.15))
        d.add(e.Line().at(s.center).to(w.drain))
        r=d.add(e.Resistor().at(w.source).to((x,0)).label(f'Şönt {n}\n10 mΩ',loc='bottom'))
        d.add(e.Line().at(q.gate).left().length(.7).label(f'G{n}',loc='left'))
        d.add(e.Line().at(w.gate).left().length(.7).label(f'K{n}',loc='left'))
        return s
    kol(1,4.2); d.add(e.Line().at((4.2,9.6)).right().length(6)); kol(2,10.2)
    d.add(e.Line().at((0,0)).to((10.2,0))); d.add(e.Ground().at((5,0)))
