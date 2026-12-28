#include <vmar_homeofstc/homeostasis.h>
int main(void) {
 double t[]={0,1},x[]={0,0};
 hf_spec s={0,HF_ABSOLUTE,-1,1,0,1,0,0,0};hf_report r;
 return hf_audit(&s,t,2,x,2,1,0,0,&r)!=HF_OK || r.viable_total_pct!=100;
}
