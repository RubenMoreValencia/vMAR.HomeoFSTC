"""Synthetic recovery experiment. Set HOMEOFSTC_LIBRARY first."""
import os,sys,json,math
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/"bindings/python"))
from homeofstc import Spec,audit
t=[i/10 for i in range(101)]
x=[1+2*math.exp(-.8*v) for v in t]
s=Spec(0,0,.9,1.1,0,1,2,0,.5)
r=audit(t,[[v] for v in x],s,[[1] for v in t])
r={k:(None if isinstance(v,float) and not math.isfinite(v) else v) for k,v in r.items()}
data={"title":"Recuperación de un sistema lineal","time":t,
      "series":{"estado":x,"banda inferior":[.9]*len(t),"banda superior":[1.1]*len(t)},
      "metadata":{"source":"synthetic","equation":"x=1+2 exp(-0.8t)","report":r}}
Path(sys.argv[1] if len(sys.argv)>1 else "informe.json").write_text(json.dumps(data,allow_nan=False,indent=2))
