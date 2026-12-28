#include "vmar_homeofstc/modelfstc.h"
#include <string.h>
int hf_mf_field(double time,const double *x,size_t n,void *context,double *dx) {
 (void)time; /* provider field has no time argument */
 hf_mf_context *c=context;
 if(!c||!c->session) return 1;
 return mf_session_field(c->session,x,n,c->external,c->entities,dx,n)!=MF_OK;
}
hf_status hf_mf_stock_index(const mf_compiled *m,const char *id,size_t *idx) {
 size_t n,f;
 if(!m||!id||!idx||mf_balance_shape(m,&n,&f)!=MF_OK) return HF_ARGUMENT;
 for(size_t i=0;i<n;i++) {
  const char *s=mf_balance_stock_id(m,i);
  if(s&&!strcmp(s,id)) { *idx=i;return HF_OK; }
 }
 return HF_DOMAIN;
}
