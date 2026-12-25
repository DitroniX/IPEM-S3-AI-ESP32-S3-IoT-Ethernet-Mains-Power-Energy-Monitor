# Dave Williams, DitroniX 2019-2026 (ditronix.net)
# IPEM S3-AI | ESP32-S3 | ATM90E36A | SPI / DMA waveform examples
# Example suite version: 0.1.0-wip.1
# Development example: verify hardware, timing and calibration before use.
# Website: https://ditronix.net
# Project: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor
# DMA source: https://github.com/DitroniX/IPEM-S3-AI-ESP32-S3-IoT-Ethernet-Mains-Power-Energy-Monitor/tree/main/Code/DMA
# DMA basics: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Mode
# Examples: https://docs.ditronix.net/projects/ipem-s3-ai/ATM90E36A-DMA-Examples
# Home Assistant / ESPHome: https://docs.ditronix.net/projects/home-assistant/DMA-with-IPEM-S3-AI
# Repository licence and notices apply; supplied AS IS.

"""Research workflow: waveform FFT features and time-separated NILM baseline.
Raw capture cannot identify appliances without separately measured ground truth."""
import argparse,csv,pathlib
import numpy as np
ORDERS=[1,2,3,5,7,9,11,13,15]
def features(src,out,phase,hz,vscale,iscale,session):
    data=list(csv.DictReader(src.open()))
    runs=set(r['session'] for r in data)
    if session is None:
        if len(runs)!=1:raise ValueError('Specify --session for multiple runs')
        session=next(iter(runs))
    data=[r for r in data if r['session']==str(session)]
    vc,ic=f'V{phase}',f'I{phase}'
    if not data:raise ValueError('No rows for session')
    index=np.array([int(r['frame']) for r in data])
    if np.any(np.diff(index)<=0):raise ValueError('Duplicate/reordered packets; resolve before analysis')
    v=np.array([float(r[vc]) for r in data])*vscale;i=np.array([float(r[ic]) for r in data])*iscale
    names=['session','nominal_s','vrms','irms','active','apparent','pf']+[f'h{k}_{part}' for k in ORDERS for part in ('mag','real','imag')]
    with out.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(names)
        # 0.5 s extraction, 2 s stride to mirror paper's logged feature cadence.
        for j in range(0,len(v)-3999,16000):
            sl=slice(j,j+4000)
            if index[j+3999]-index[j]!=3999:continue
            a=v[sl]-v[sl].mean();b=i[sl]-i[sl].mean()
            vr=np.sqrt(np.mean(a*a));ir=np.sqrt(np.mean(b*b));p=np.mean(a*b);s=vr*ir
            t=np.arange(4000)/8000
            # Reference phase from voltage fundamental; complex current harmonics
            # rotated by k*voltage fundamental angle for comparable phase reference.
            va=np.mean(a*np.exp(-2j*np.pi*hz*t))*np.sqrt(2);ph=np.angle(va)
            h=[np.mean(b*np.exp(-2j*np.pi*hz*k*t))*np.sqrt(2)*np.exp(-1j*k*ph) for k in ORDERS]
            w.writerow([session,index[j]/8000,vr,ir,p,s,p/s if s else 0,*[x for z in h for x in (abs(z),z.real,z.imag)]])
    print('Features written. Raw counts unless scales supplied; reject runs with firmware loss evidence.')
def compare(path,out,targets,synthetic):
    from sklearn.ensemble import RandomForestRegressor
    from sklearn.linear_model import LinearRegression
    from sklearn.svm import SVR
    from sklearn.multioutput import MultiOutputRegressor
    from sklearn.pipeline import make_pipeline
    from sklearn.preprocessing import StandardScaler
    from sklearn.metrics import mean_absolute_error,mean_squared_error
    if synthetic:
        rng=np.random.default_rng(42);n=1800;t=np.arange(n)
        y=np.stack([((t//(11+3*j)+j)%3==0)*(200+j*300) for j in range(4)],axis=1)
        x=y@rng.uniform(.01,1,(4,12))+rng.normal(0,3,(n,12))
        targets=['synthetic_'+str(j) for j in range(4)]
    else:
        rows=list(csv.DictReader(path.open()));targets=targets.split(',')
        if len({r.get('session','') for r in rows})!=1:raise ValueError('Use a single continuous labelled session per run')
        ticks=np.array([float(r['nominal_s']) for r in rows])
        if not np.allclose(np.diff(ticks),2,atol=.01):raise ValueError('Expected continuous 2 s features; do not bridge gaps')
        fields=[k for k in rows[0] if k not in ['session','nominal_s',*targets] and (not k.startswith('h') or k.endswith('_mag'))]
        x=np.array([[float(r[k]) for k in fields] for r in rows]);y=np.array([[float(r[k]) for k in targets] for r in rows])
    # Seq2Point: 30 samples (1 min); chronological split before windows, no shared samples.
    split=int(len(x)*.7)
    def window(x,y):
        if len(x)<30:raise ValueError('Need at least 30 rows per train/test block')
        return np.stack([x[j:j+30].ravel() for j in range(len(x)-29)]),y[15:len(x)-14]
    X,Y=window(x[:split],y[:split]);Xt,Yt=window(x[split:],y[split:])
    models={'Random forest':RandomForestRegressor(n_estimators=80,random_state=42,n_jobs=-1),
            'Linear regression':LinearRegression(),
            'SVR':MultiOutputRegressor(make_pipeline(StandardScaler(),SVR(C=100,epsilon=5)))}
    with out.open('w',newline='') as f:
        w=csv.writer(f);w.writerow(['dataset','model','target','MAE_W','MSE_W2','normalized_absolute_error'])
        for name,m in models.items():
            m.fit(X,Y);pred=m.predict(Xt)
            for j,target in enumerate(targets):
                err=mean_absolute_error(Yt[:,j],pred[:,j]);mse=mean_squared_error(Yt[:,j],pred[:,j]);den=np.mean(np.abs(Yt[:,j]))
                w.writerow(['SYNTHETIC ONLY' if synthetic else 'LABELLED CAPTURE',name,target,err,mse,err/den if den else 'undefined'])
    print('Saved',out)
if __name__=='__main__':
    p=argparse.ArgumentParser();sub=p.add_subparsers(dest='cmd',required=True)
    a=sub.add_parser('features');a.add_argument('input',type=pathlib.Path);a.add_argument('output',type=pathlib.Path);a.add_argument('--phase',type=int,choices=[1,2,3],default=1);a.add_argument('--hz',type=float,default=50);a.add_argument('--vscale',type=float,default=1);a.add_argument('--iscale',type=float,default=1);a.add_argument('--session')
    b=sub.add_parser('compare');b.add_argument('--input',type=pathlib.Path);b.add_argument('--output',type=pathlib.Path,default=pathlib.Path('nilm_comparison.csv'));b.add_argument('--targets',default='coffee_W,iron_W,hairdryer_W,fan_W');b.add_argument('--synthetic',action='store_true')
    args=p.parse_args()
    if args.cmd=='features':features(args.input,args.output,args.phase,args.hz,args.vscale,args.iscale,args.session)
    else:
        if not args.synthetic and not args.input:p.error('Provide labelled --input or --synthetic')
        compare(args.input,args.output,args.targets,args.synthetic)
