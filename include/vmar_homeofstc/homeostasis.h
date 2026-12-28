#ifndef VMAR_HOMEOFSTC_H
#define VMAR_HOMEOFSTC_H
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef enum { HF_OK=0, HF_ARGUMENT=1, HF_DOMAIN=2, HF_MEMORY=3, HF_UNAVAILABLE=4 } hf_status;
typedef enum { HF_ABSOLUTE=0, HF_RELATIVE=1 } hf_band;
typedef struct {
 size_t stock; hf_band mode; double low, high, relative, scale_floor;
 double regime_start, shock_end, dwell;
} hf_spec;
typedef struct {
 double viable_total_pct, viable_regime_pct, iae_regime, max_excursion;
 double recovery_time; /* NAN when censored */
 int recovery_observed, iae_available;
} hf_report;
/* Row-major states and reference, steps*stocks elements. Reference may be NULL
   for absolute bands. Linear interpolation of state and reference between samples.
   Caller must split trajectories at discontinuities. */
hf_status hf_audit(const hf_spec *spec,const double *times,size_t steps,
 const double *states,size_t state_len,size_t stocks,const double *reference,
 size_t ref_len,hf_report *out);
/* Field callback returns 0 on success. Output and workspace must not overlap.
   Workspace length at least 4*n doubles. No implicit state projection. */
typedef int (*hf_field)(double t,const double *x,size_t n,void *ctx,double *dx);
hf_status hf_jacobian(hf_field field,void *ctx,double t,const double *x,
 size_t n,const double *steps,double *workspace,size_t workspace_len,
 double *jac,size_t jac_len);
/* Scalar and real 2x2 frozen linearization only. classification -1 stable,
   0 inconclusive, 1 unstable. Caller establishes equilibrium assumptions. */
hf_status hf_spectrum_small(const double *jac,size_t n,double tol,
 double *alpha,double *tau,int *classification);
#ifdef __cplusplus
}
#endif
#endif
