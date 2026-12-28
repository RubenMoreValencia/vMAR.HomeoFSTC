"""Render a JSON report with numeric series into a self-contained HTML file."""
import json,sys,html,math
from pathlib import Path
data=json.loads(Path(sys.argv[1]).read_text())
def esc(x): return html.escape(str(x),quote=True)
t=data["time"]
if len(t)<2 or not all(math.isfinite(v) for v in t) or any(b<=a for a,b in zip(t,t[1:])):
    raise ValueError("Tiempo inválido")
parts=[]
for name,values in data["series"].items():
    if len(values)!=len(t) or not all(math.isfinite(v) for v in values): raise ValueError(name)
    lo=min(values);hi=max(values);span=hi-lo or 1
    pts=" ".join(f"{40+620*(x-t[0])/(t[-1]-t[0]):.2f},{200-160*(y-lo)/span:.2f}" for x,y in zip(t,values))
    parts.append(f'<section><h2>{esc(name)}</h2><svg viewBox="0 0 700 240" role="img"><path d="M40 30 V200 H670" fill="none" stroke="#888"/><polyline points="{pts}" fill="none" stroke="#16717d" stroke-width="3"/><text x="42" y="24">{hi:.4g}</text><text x="42" y="220">{lo:.4g}</text></svg></section>')
text='<!doctype html><html lang="es"><meta charset="utf-8"><title>Informe vMAR</title><style>body{font:16px system-ui;max-width:850px;margin:2em auto;color:#20343b}section{border:1px solid #ddd;padding:1em;margin:1em 0}svg{width:100%}</style><h1>'+esc(data.get("title","Informe vMAR"))+'</h1>'+''.join(parts)+'<h2>Metadatos</h2><pre>'+esc(json.dumps(data.get("metadata",{}),ensure_ascii=False,indent=2))+'</pre></html>'
Path(sys.argv[2]).write_text(text,encoding="utf-8")
