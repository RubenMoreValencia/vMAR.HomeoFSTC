#include "vmar_homeofstc/modelfstc.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"line %d\n",__LINE__);return 1;}}while(0)
int main(int argc,char **argv) {
 CHECK(argc==2);mf_session *s=NULL;CHECK(mf_session_open(argv[1],&s)==MF_OK);
 size_t n,e,k;CHECK(mf_session_shape(s,&n,&e)==MF_OK && n==1);
 CHECK(hf_mf_stock_index(mf_session_compiled(s),"V",&k)==HF_OK && k==0);
 double *u=calloc(e,sizeof(double));CHECK(u);size_t ui;
 CHECK(mf_session_entity_index(s,"U",&ui)==MF_OK);u[ui]=2;
 hf_mf_context ctx={s,u,e};double x[]={10},h[]={1e-4},w[4],j[1],a,tau;int cl;
 CHECK(hf_jacobian(hf_mf_field,&ctx,0,x,1,h,w,4,j,1)==HF_OK);
 CHECK(fabs(j[0]+.2)<1e-8);
 CHECK(hf_spectrum_small(j,1,1e-10,&a,&tau,&cl)==HF_OK && cl==-1);
 free(u);mf_session_close(s);puts("ModelFSTC Homeo adapter PASS");return 0;
}
