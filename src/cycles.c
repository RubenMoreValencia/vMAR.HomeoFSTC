#include "vmar_homeofstc/cycles.h"
#include <vmar_modelfstc/causal.h>
static int visit(const size_t *nodes,size_t count,mf_sign sign,void *ctx) {
 (void)nodes;(void)count;hf_cycle_report *r=ctx;
 if(sign==MF_SIGN_NEGATIVE) r->balancing++;
 else if(sign==MF_SIGN_POSITIVE) r->reinforcing++;
 else r->unclassified++;
 return 0;
}
hf_status hf_mf_cycles(const mf_compiled *m,const double *v,size_t n,double step,
 double tol,size_t ml,size_t mc,size_t mv,hf_cycle_report *out) {
 if(!m||!v||!out||!ml||!mc||!mv) return HF_ARGUMENT;
 mf_causal_graph *g=NULL;
 if(mf_causal_graph_create(m,v,n,step,tol,&g)!=MF_OK) return HF_DOMAIN;
 hf_cycle_report r={0};size_t found=0;
 mf_status st=mf_causal_cycles(g,ml,mc,mv,visit,&r,&found,&r.truncated);
 mf_causal_graph_destroy(g);
 if(st!=MF_OK) return HF_DOMAIN;
 *out=r;return HF_OK;
}
