#include "vmar_homeofstc/homeostasis.h"
#include <math.h>
#include <stdint.h>
#include <float.h>
#include <string.h>
static int finite_array(const double *a,size_t n) {
 if(!a) return 0;
 for(size_t i=0;i<n;i++) if(!isfinite(a[i])) return 0;
 return 1;
}
/* Intersect [lo,hi] with a+(b-a)*s >= 0 on [0,1]. */
static int clip(double a,double b,double *lo,double *hi) {
 if(a>=0 && b>=0) return 1;
 if(a<0 && b<0) return 0;
 double c=a/(a-b);
 if(a<0) { if(c>*lo) *lo=c; } else { if(c<*hi) *hi=c; }
 return *hi>=*lo;
}
static double abs_integral(double a,double b) {
 if((a<0 && b>0)||(a>0 && b<0)) {
  double c=fabs(a)/(fabs(a)+fabs(b));
  return .5*(fabs(a)*c+fabs(b)*(1-c));
 }
 return .5*(fabs(a)+fabs(b));
}
static void band(const hf_spec *s,double r,double *l,double *h) {
 if(s->mode==HF_ABSOLUTE) { *l=s->low; *h=s->high; }
 else { double d=s->relative*fmax(fabs(r),s->scale_floor); *l=r-d; *h=r+d; }
}
hf_status hf_audit(const hf_spec *s,const double *t,size_t n,const double *x,
 size_t len,size_t m,const double *r,size_t rlen,hf_report *out) {
 if(!s||!out||n<2||!m||n>SIZE_MAX/m||s->stock>=m||len<n*m||
    !finite_array(t,n)||!finite_array(x,n*m)||
    (r && (rlen<n*m||!finite_array(r,n*m)))||
    (!r && s->mode==HF_RELATIVE)||
    (s->mode!=HF_ABSOLUTE && s->mode!=HF_RELATIVE)||
    !isfinite(s->low)||!isfinite(s->high)||!isfinite(s->relative)||
    !isfinite(s->scale_floor)||!isfinite(s->regime_start)||
    !isfinite(s->shock_end)||!isfinite(s->dwell)||s->dwell<0||
    (s->mode==HF_ABSOLUTE && s->low>s->high)||
    (s->mode==HF_RELATIVE && (s->relative<0||s->scale_floor<=0))) return HF_ARGUMENT;
 for(size_t i=1;i<n;i++) if(!(t[i]>t[i-1])||!isfinite(t[i]-t[i-1])) return HF_ARGUMENT;
 if(s->regime_start>=t[n-1]||s->shock_end>t[n-1]) return HF_ARGUMENT;
 double total=0,reg=0,iae=0,exc=0,run_start=0,run_end=0,recovery=NAN;
 int running=0;
 double rs=fmax(t[0],s->regime_start);
 for(size_t i=0;i+1<n;i++) {
  double a=x[i*m+s->stock],b=x[(i+1)*m+s->stock];
  double ra=r?r[i*m+s->stock]:0,rb=r?r[(i+1)*m+s->stock]:0;
  double la,ha,lb,hb; band(s,ra,&la,&ha);band(s,rb,&lb,&hb);
  double dt=t[i+1]-t[i];
  double lo=0,hi=1;
  int inside=clip(a-la,b-lb,&lo,&hi)&&clip(ha-a,hb-b,&lo,&hi);
  if(inside) {
   total+=dt*(hi-lo);
   double u=t[i]+dt*lo,v=t[i]+dt*hi;
   reg+=fmax(0,v-fmax(u,rs));
   u=fmax(u,s->shock_end);
   if(v>=u) {
    if(!running || u>run_end+16*DBL_EPSILON*fmax(1,fabs(u))) run_start=u;
    run_end=v;running=1;
    if(isnan(recovery)&&v-run_start>=s->dwell) recovery=fmax(0,run_start-s->shock_end);
   } else running=0;
  } else running=0;
  exc=fmax(exc,fmax(fmax(la-a,a-ha),fmax(lb-b,b-hb)));
  if(r && t[i+1]>rs) {
   double q=fmax(0,(rs-t[i])/dt);
   double e0=a-ra,e1=b-rb;
   iae+=dt*(1-q)*abs_integral(e0+(e1-e0)*q,e1);
  }
 }
 double duration=t[n-1]-t[0];
 if(!isfinite(total)||!isfinite(reg)||!isfinite(iae)||!isfinite(exc)||!isfinite(duration)) return HF_DOMAIN;
 hf_report result={100*total/duration,100*reg/(t[n-1]-rs),r?iae:NAN,exc,recovery,!isnan(recovery),r!=NULL};
 *out=result;return HF_OK;
}
hf_status hf_jacobian(hf_field field,void *ctx,double t,const double *x,size_t n,
 const double *steps,double *w,size_t wl,double *j,size_t jl) {
 if(!field||!n||n>SIZE_MAX/n||n>SIZE_MAX/4||!w||!j||wl<4*n||jl<n*n||
    !isfinite(t)||!finite_array(x,n)||!finite_array(steps,n)) return HF_ARGUMENT;
 /* First n perturbed state, next n plus, next n minus, final n reserved.
    Caller must not alias workspace, input or output. Failure may alter workspace. */
 for(size_t k=0;k<n;k++) {
  double h=steps[k];
  if(!(h>0)||!isfinite(x[k]+h)||!isfinite(x[k]-h)||
     x[k]+h==x[k]||x[k]-h==x[k]) return HF_DOMAIN;
  memcpy(w,x,n*sizeof(double)); w[k]=x[k]+h;
  if(field(t,w,n,ctx,w+n)||!finite_array(w+n,n)) return HF_DOMAIN;
  w[k]=x[k]-h;
  if(field(t,w,n,ctx,w+2*n)||!finite_array(w+2*n,n)) return HF_DOMAIN;
  double den=(x[k]+h)-(x[k]-h);
  for(size_t i=0;i<n;i++) {
   double v=(w[n+i]-w[2*n+i])/den;
   if(!isfinite(v)) return HF_DOMAIN;
   j[i*n+k]=v;
  }
 }
 return HF_OK;
}
hf_status hf_spectrum_small(const double *j,size_t n,double tol,double *alpha,double *tau,int *cl) {
 if(!j||!alpha||!tau||!cl||!n||!isfinite(tol)||tol<0) return HF_ARGUMENT;
 if(n>2) return HF_UNAVAILABLE;
 if(!finite_array(j,n*n)) return HF_ARGUMENT;
 double a=j[0];
 if(n==2) {
  /* Scale first to reduce overflow in discriminant. */
  double scale=fmax(fmax(fabs(j[0]),fabs(j[1])),fmax(fabs(j[2]),fabs(j[3])));
  if(scale==0) a=0;
  else {
   double tr=.5*(j[0]/scale+j[3]/scale);
   double d=.5*(j[0]/scale-j[3]/scale);
   double disc=d*d+(j[1]/scale)*(j[2]/scale);
   a=scale*(tr+sqrt(fmax(0,disc)));
  }
 }
 if(!isfinite(a)) return HF_DOMAIN;
 *alpha=a;*cl=a< -tol?-1:a>tol?1:0;*tau=*cl==-1?-1/a:NAN;
 return HF_OK;
}
