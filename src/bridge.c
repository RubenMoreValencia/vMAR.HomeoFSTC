#include "vmar_homeofstc/homeostasis.h"
/* Simple pointer ABI for R .C. Absolute single-stock bands. */
void hf_r_audit(double *t,double *x,int *n,double *low,double *high,double *reg,
 double *shock,double *dwell,double *result,int *status) {
 if(*n<2) { *status=HF_ARGUMENT;return; }
 hf_spec s={0,HF_ABSOLUTE,*low,*high,0,1,*reg,*shock,*dwell};hf_report r;
 *status=hf_audit(&s,t,(size_t)*n,x,(size_t)*n,1,NULL,0,&r);
 if(!*status) {result[0]=r.viable_total_pct;result[1]=r.viable_regime_pct;
 result[2]=r.max_excursion;result[3]=r.recovery_time;result[4]=r.recovery_observed;}
}
