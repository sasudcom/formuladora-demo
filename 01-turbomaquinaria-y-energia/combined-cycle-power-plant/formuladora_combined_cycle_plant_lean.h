/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | combined_cycle_plant | SHA-256: 21e2b7f905ee056bbf1b201d */
#ifndef SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_LEAN_H
#define SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_21e2b7_p2(double z){return z*z;}
static inline double _fm_21e2b7_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_combined_cycle_plant_fast(double in_AP, double in_AT, double in_RH, double in_V, int *q) {
  if (!isfinite(in_AP)||!isfinite(in_AT)||!isfinite(in_RH)||!isfinite(in_V)) { if (q) *q=1; return 455.6; }
  if (in_AP<992.7081000000001||in_AP>1033.7019||in_AT<1.5036000000000023||in_AT>32.756399999999985||in_RH<28.096499999999995||in_RH>100.16||in_V<24.8111||in_V>80.7989) { if (q) *q=2; return 455.6; }
  const double s0=(in_AP * 100.0);
  const double s1=(in_AT + 273.15);
  const double s2=(in_RH * 0.01);
  const double s3=(in_V * 1333.22387415);
  bool df=false;(void)df;
  const double v0=((s0*s0)/10270606336.0);
  const double y_si=((((494331859.50599504*_fm_21e2b7_p2((((v0*(s1*s1))/85240.64159999999)-1.0270771073826057)))+_fm_21e2b7_gd(144325129701.3703,s1,1e-15,&df))-(494331859.50599504*_fm_21e2b7_p2((v0-1.0681650842939143))))-_fm_21e2b7_gd((1350749672023.742*((s2+(s1/291.96))+(s3/65221.311923418005))),s0,1e-15,&df));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 455.6; }
  const double out=(y_si / 1000000.0);
  if (!isfinite(out)||out<0.0||out>873.26) { if (q) *q=3; return 455.6; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_LEAN_H */
