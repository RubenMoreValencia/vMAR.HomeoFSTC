import sys,random,math,pathlib
sys.path.insert(0,str(pathlib.Path(__file__).resolve().parents[1]/"bindings/python"))
from homeofstc import Spec,audit
lib=sys.argv[1]
s=Spec(0,0,-1,1,0,1,0,0,1)
r=audit([0,1,3,4],[[-2],[0],[0],[0]],s,[[0]]*4,lib)
assert abs(r["viable_total_pct"]-87.5)<1e-12
assert abs(r["iae_regime"]-1)<1e-12
assert abs(r["recovery_time"]-.5)<1e-12
s.mode=1;s.relative=.1;s.scale_floor=1
r=audit([0,1],[[0],[0]],s,[[0],[0]],lib)
assert r["viable_total_pct"]==100
print("HomeoFSTC Python oracle PASS")
