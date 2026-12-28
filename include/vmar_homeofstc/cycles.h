#ifndef VMAR_HOMEOFSTC_CYCLES_H
#define VMAR_HOMEOFSTC_CYCLES_H
#include "vmar_homeofstc/modelfstc.h"
typedef struct { size_t balancing,reinforcing,unclassified; int truncated; } hf_cycle_report;
/* Local sign classification of provider-derived simple cycles.
   Counts are not measures of dominance. */
hf_status hf_mf_cycles(const mf_compiled *model,const double *values,size_t count,
 double relative_step,double slope_tol,size_t max_length,size_t max_cycles,
 size_t max_visits,hf_cycle_report *out);
#endif
