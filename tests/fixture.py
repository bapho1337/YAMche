import struct
def p(fmt,*n):return struct.pack('<'+fmt,*n)
def s(x):return p('Q',len(x.encode()))+x.encode()
def vec(parts):return p('Q',len(parts))+b''.join(parts)
def itm(rules=False,equip=False):
 d=b'' if equip else p('IIBBBB',321,2,2,3,1,2)
 d+=p('BBBHHHHBHHfB',1,0,0,3,10,4,0,0,5,10,0,0)
 d+=p('B',rules)
 if rules:d+=p('HHBHHHBI BHHH4B6B'.replace(' ',''),1,2,3,4,5,6,7,8,9,10,11,12,1,2,3,4,1,2,3,4,5,6) if False else bytes(33)
 d+=p('H',0)
 if not equip:d+=p('I',0)
 return d
def rules():
 # present; string mastery map; toggles, class spell list; elemental doubles; timed potion rows; steps; timers; stored bag; mastery maps
 return p('B',1)+vec([s('Sword')+p('i',2)])+p('BB',0,1)+vec([p('I',4)])+p('4d',0,1,2,3)+p('I',1)+p('BIif',1,23,4,5.0)+vec([p('Ii',444,3)])+p('B3fBI',0,1,2,3,0,1)+p('B',1)+vec([itm(True)])+vec([s('Sword')+p('i',2)])+vec([])+p('fBB',0,0,0)
def order():
 return p('B',0)+s('Firebolt')+p('BBHHBBBBBBHB',1,1,1,2,1,50,1,20,0,1,20,0)+s('')+p('IBBBHB',1,1,1,1,5,0)
def char(name,maw=False):
 d=s(name)+s('Knight')+s('Knight')+s('portrait')
 d+=p('IHIIIHIIIiIII',123,1,0,0,0,0,1,2,3,1150,0,0,0) if False else p('IHIIIHIIiIII',123,1,0,0,0,0,1,2,3,1150,0,0)
 d+=p('Q9I4i',500,3,8,10,11,12,13,14,15,16,100,80,20,15)
 d+=s('')+vec([p('I',1),p('I',33)])+p('7i',*range(7))+bytes(3*21*4)+bytes(14)+s('0'*18)+s('0'*18)+p('16I',*([321]+[0]*15))+b''.join(itm(i==0 and maw,True) for i in range(16))
 d+=s('0'*17+'1')+bytes(72)+vec([s('Sword')+s('Sword')+p('Ii',3,2),s('FireMagic')+s('FireMagic')+p('Ii',4,3)])
 d+=vec([p('I',1)])+vec([p('Hi',1,2)])+p('fiii',0,1,2,3)+vec([p('I',5)])+p('Iff',0,0,0)
 d+=b'\x01'+s('out01.odm')+s('Here')+p('5fii',1,2,3,4,5,1,1)+vec([b'X',b'Y',b'Z',b'W'])+bytes(4)+vec([itm(maw)])
 d+=bytes(48)+p('I',10)+(rules() if maw else b'\x00')+s('')*4+bytes(6*5+20*10)+p('i',-1)+itm(False)*6+bytes(72)+p('Q',123)
 d+=vec([order()])+p('B',0)+vec([])+vec([s('talent')+p('H',1)])+vec([s('talent')+p('f',1)])+p('fB',0,0)+bytes(32)+p('BB',0,0)
 d+=p('BBi',0,0,1)+vec([p('If',1,0.5)])+p('fiBBf',0,0,0,0,0)+bytes(1+5*4+1+3*4)
 return d
summ=s('out01.odm')+bytes(64)
data=b'OYSAVE1\x00'+p('II',243,len(summ))+summ+p('i',0)+vec([char('Ari'),char('Boris',True)])+vec([char('Inn keeper')+p('I',10)])+p('Q',0)+bytes(25*28+6*28*32)+p('iiii',250,400,12,0)+bytes(512)
open('tests/fixture.oysav','wb').write(data)
