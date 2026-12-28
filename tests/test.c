#include "vmar_homeofstc/homeostasis.h"
#include <math.h>
#include <stdio.h>
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"failure line %d\n",__LINE__);return 1;} } while(0)
static int field(double t,const double*x,size_t n,void*c,double*y) {
 (void)t;(void)n;(void)c;y[0]=-2*x[0];y[1]=-3*x[1];return 0;
}
int main(void) {
 double t[]={0,1,3,4},x[]={-2,0,0,0},r[]={0,0,0,0};
 hf_spec s={0,HF_ABSOLUTE,-1,1,0,1,0,0,1};
 hf_report o;
 CHECK(hf_audit(&s,t,4,x,4,1,r,4,&o)==HF_OK);
 CHECK(fabs(o.viable_total_pct-87.5)<1e-12);
 CHECK(fabs(o.recovery_time-.5)<1e-12 && o.recovery_observed);
 CHECK(fabs(o.iae_regime-1)<1e-12 && o.max_excursion==1);
 s.mode=HF_RELATIVE; CHECK(hf_audit(&s,t,4,x,4,1,NULL,0,&o)==HF_ARGUMENT);
 s.mode=HF_ABSOLUTE;t[2]=1; CHECK(hf_audit(&s,t,4,x,4,1,r,4,&o)==HF_ARGUMENT);
 double state[]={2,4},h[]={1e-4,1e-4},w[8],j[4],a,tau;int cl;
 CHECK(hf_jacobian(field,NULL,0,state,2,h,w,8,j,4)==HF_OK);
 CHECK(fabs(j[0]+2)<1e-9 && fabs(j[3]+3)<1e-9 && j[1]==0);
 CHECK(hf_spectrum_small(j,2,1e-10,&a,&tau,&cl)==HF_OK);
 CHECK(cl==-1 && fabs(a+2)<1e-9 && fabs(tau-.5)<1e-9);
 double rot[]={-1,-2,2,-1};
 CHECK(hf_spectrum_small(rot,2,1e-10,&a,&tau,&cl)==HF_OK && a==-1 && cl==-1);
 CHECK(hf_spectrum_small(rot,3,0,&a,&tau,&cl)==HF_UNAVAILABLE);
 puts("HomeoFSTC core contract PASS");return 0;
}
