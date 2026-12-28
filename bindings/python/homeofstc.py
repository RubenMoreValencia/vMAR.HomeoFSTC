"""Native HomeoFSTC trajectory API. Set HOMEOFSTC_LIBRARY to shared library."""
import ctypes as C
import os
class Spec(C.Structure):
    _fields_=[("stock",C.c_size_t),("mode",C.c_int)]+[(n,C.c_double) for n in ("low","high","relative","scale_floor","regime_start","shock_end","dwell")]
class Report(C.Structure):
    _fields_=[(n,C.c_double) for n in ("viable_total_pct","viable_regime_pct","iae_regime","max_excursion","recovery_time")]+[("recovery_observed",C.c_int),("iae_available",C.c_int)]
def audit(times, states, spec, reference=None, library=None):
    lib=C.CDLL(library or os.environ["HOMEOFSTC_LIBRARY"])
    n=len(times); m=len(states[0]) if states else 0
    if len(states)!=n or not m or any(len(r)!=m for r in states) or (reference is not None and (len(reference)!=n or any(len(r)!=m for r in reference))):
        raise ValueError("Forma inválida")
    arr=lambda a:(C.c_double*len(a))(*a)
    t=arr(times); x=arr([v for r in states for v in r])
    ref=arr([v for r in reference for v in r]) if reference is not None else None
    fn=lib.hf_audit
    fn.argtypes=[C.POINTER(Spec),C.POINTER(C.c_double),C.c_size_t,C.POINTER(C.c_double),C.c_size_t,C.c_size_t,C.POINTER(C.c_double),C.c_size_t,C.POINTER(Report)]
    fn.restype=C.c_int
    out=Report()
    status=fn(C.byref(spec),t,n,x,n*m,m,ref,n*m if ref is not None else 0,C.byref(out))
    if status: raise ValueError(f"HomeoFSTC status {status}")
    return {k:getattr(out,k) for k,_ in out._fields_}
