#ifndef VMAR_HOMEOFSTC_MODELFSTC_H
#define VMAR_HOMEOFSTC_MODELFSTC_H
#include "vmar_homeofstc/homeostasis.h"
#include <vmar_modelfstc/session.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Borrowed session and external values must remain valid during the call.
   State follows mf_session_shape, including delay stages. No time dependence. */
typedef struct {
 const mf_session *session;
 const double *external;
 size_t entities;
} hf_mf_context;
hf_status hf_mf_stock_index(const mf_compiled *model,const char *id,size_t *index);
int hf_mf_field(double time,const double *x,size_t n,void *context,double *dx);
#ifdef __cplusplus
}
#endif
#endif
