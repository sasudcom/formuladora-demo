/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | combined_cycle_plant | SHA-256: deba3fcec88a9625eee071f4 */
#ifndef SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_LEAN_H
#define SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_deba3f_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_deba3f_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double _fm_deba3f_ex(double x,double c,bool *f){if(!isfinite(x)){*f=1;return 1.0;}return exp(x>c?c:(x<-c?-c:x));}
static inline double formuladora_combined_cycle_plant_fast(double in_AP, double in_AT, double in_RH, double in_V, int *q) {
  if (!isfinite(in_AP)||!isfinite(in_AT)||!isfinite(in_RH)||!isfinite(in_V)) { if (q) *q=1; return 455.6; }
  if (in_AP<992.7081000000001||in_AP>1033.7019||in_AT<1.5036000000000023||in_AT>32.756399999999985||in_RH<28.096499999999995||in_RH>100.16||in_V<24.8111||in_V>80.7989) { if (q) *q=2; return 455.6; }
  const double s0=(in_AP * 100.0);
  const double s1=(in_AT + 273.15);
  const double s2=(in_RH * 0.01);
  const double s3=(in_V * 1333.22387415);
  bool df=false;(void)df;
  const double v0=(s3/65221.311923418005);
  const double v1=(s0/101344.0);
  const double y_si=(-((((2757249532.446358*v1)*((((1.0+(0.004451263053334224*s2))+_fm_deba3f_gd(((0.005032775261013302*v0)*10270606336.0),(s0*s0),1e-15,&df))-_fm_deba3f_gd(200.81275728849522,s1,1e-15,&df))-(0.0016643840887087624*s1)))*_fm_deba3f_ex(_fm_deba3f_gd((-(_fm_deba3f_lg(v1,1e-18,&df))),(0.15835622241564534+v0),1e-15,&df),80.0,&df))));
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
