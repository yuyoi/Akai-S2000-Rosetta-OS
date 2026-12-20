import numpy as np
from scipy.signal import lfilter
from scipy.linalg import solve_toeplitz
SR=44100; rng=np.random.default_rng(1); T=6; N=SR*T; t=np.arange(N)/SR
def saw(f,ph):                                    # band-limited
    y=np.zeros(N)
    for k in range(1,int(9000/f)): y+=np.sin(2*np.pi*k*(f*t+ph))/k
    return y
x=sum(saw(f*d,rng.random()) for f in (65.41,98.0) for d in (.997,1,1.003)); x/=abs(x).max()
x=np.round(x*32767*.5)/32767                      # 16-bit, half level
def chorus(depth,rate,upd,gap_us,synced=False,g=.35,center=700):
    """pair of taps, delay = center + depth*sin; written every upd s at a random moment; gap_us between the two gain writes"""
    tu=np.arange(0,T,upd)+rng.random(int(np.ceil(T/upd)))*upd*.2; y=np.zeros(N); n=np.arange(N)
    ge=np.zeros(N); go=np.zeros(N); le=np.zeros(N,int); lo=np.zeros(N,int); prev=0; st=None
    for k,a in enumerate(tu):
        d=center+depth*np.sin(2*np.pi*rate*a); m=int(np.floor(d)); f=d-m
        f=np.floor(f*256)/256; A=(m,g*(1-f)),(m+1,g*f); E,O=A if m%2==0 else A[::-1]
        s0=a*SR; i0=int(np.ceil(s0))
        s1=s0+gap_us*1e-6*SR; i1=i0 if synced else int(np.ceil(s1))
        first_is_E=(m%2==0)                       # dl = tap at n is written first
        j=int(np.ceil((tu[k+1] if k+1<len(tu) else T)*SR))
        le[i0:]=E[0]; lo[i0:]=O[0]
        if first_is_E: ge[i0:]=E[1]; go[i1:]=O[1]
        else: go[i0:]=O[1]; ge[i1:]=E[1]
    xp=lambda l: np.where(n-l>=0,x[np.maximum(n-l,0)],0)
    return ge*xp(le)+go*xp(lo)
def spikes(y):
    y=y[SR:]; p=32; r=np.array([np.dot(y[:len(y)-k],y[k:]) for k in range(p+1)]); r[0]*=1+1e-9
    a=solve_toeplitz(r[:p],r[1:p+1]); e=lfilter(np.r_[1,-a],1,y)[p:]; s=np.median(abs(e))/.6745; z=abs(e)>12*s
    kurt=np.mean((e-e.mean())**4)/np.var(e)**2; c=np.flatnonzero(z); groups=0 if len(c)==0 else 1+np.sum(np.diff(c)>40); return kurt,groups/(len(y)/SR)
print("%-58s kurtosis  clicks/s"%"")
print("%-58s %7.1f %8.1f"%("dry",*spikes(x)))
print("%-58s %7.1f %8.1f"%("still echo",*spikes(chorus(0,.5,.0039,3.4))))
for nm,a in {"+-4 samples 0.5 Hz, gains 7 us apart (old order)":(4,.5,.0039,7.0),"+-4 samples 0.5 Hz, gains 3.4 us apart (0.27-0.36)":(4,.5,.0039,3.4),"+-4 samples 0.5 Hz, both in one sample (0.37)":(4,.5,.0039,3.4,True),
  "+-75 samples 0.5 Hz, 3.4 us apart (0.36)":(75,.5,.0039,3.4),"+-75 samples 0.5 Hz, both in one sample (0.37)":(75,.5,.0039,3.4,True),"+-75 samples, one sample + 2x finer steps":(75,.5,.00195,3.4,True),"+-75 samples, one sample + 8x finer steps":(75,.5,.00049,3.4,True)}.items(): print("%-58s %7.1f %8.1f"%(nm,*spikes(chorus(*a))))
