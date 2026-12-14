/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | gas_turbine_power_15k | SHA-256: 7f9a3f1bd366ec8e16d76f26 */
#ifndef SASUD_FORMULADORA_GAS_TURBINE_POWER_15K_LEAN_H
#define SASUD_FORMULADORA_GAS_TURBINE_POWER_15K_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_7f9a3f_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_7f9a3f_sq(double x,bool *f){if(!isfinite(x)||x<0.0){*f=1;return 0.0;}return sqrt(x);}
static inline double _fm_7f9a3f_ex(double x,double c,bool *f){if(!isfinite(x)){*f=1;return 1.0;}return exp(x>c?c:(x<-c?-c:x));}
static inline double formuladora_gas_turbine_power_15k_fast(double in_AP, double in_AT, double in_CDP, double in_TIT, int *q) {
  if (!isfinite(in_AP)||!isfinite(in_AT)||!isfinite(in_CDP)||!isfinite(in_TIT)) { if (q) *q=1; return 133.77; }
  if (in_AP<985.3665||in_AP>1034.6835||in_AT<-0.05654149999999847||in_AT>35.27539149999998||in_CDP<9.823344||in_CDP>15.133056||in_TIT<999.7999999999998||in_TIT>1101.7999999999997) { if (q) *q=2; return 133.77; }
  const double s0=(in_AP * 100.0);
  const double s1=(in_AT + 273.15);
  const double s2=(in_CDP * 100000.0);
  const double s3=(in_TIT + 273.15);
  bool df=false;(void)df;
  const double v0=_fm_7f9a3f_gd(s2,s0,1e-15,&df);
  const double y_si=((656327.4070229642*s2)*((((107.2911723701762*_fm_7f9a3f_sq(v0,&df))-_fm_7f9a3f_gd((14.301023197618314*(s2*s2)),(s0*s0),1e-15,&df))*_fm_7f9a3f_ex((-(v0)),80.0,&df))-_fm_7f9a3f_gd(((1.7654230868851406*s1)-s3),s3,1e-15,&df)));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 133.77; }
  const double out=(y_si / 3600000000.0);
  if (!isfinite(out)||out<0.0||out>546.8100000000001) { if (q) *q=3; return 133.77; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_GAS_TURBINE_POWER_15K_LEAN_H */
