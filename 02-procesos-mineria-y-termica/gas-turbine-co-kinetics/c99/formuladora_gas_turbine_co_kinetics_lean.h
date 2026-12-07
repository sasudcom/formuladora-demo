/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | gas_turbine_co_kinetics | SHA-256: ca2959ab3eaf1943593cd09f */
#ifndef SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_LEAN_H
#define SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_ca2959_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_ca2959_ex(double x,double c,bool *f){if(!isfinite(x)){*f=1;return 1.0;}return exp(x>c?c:(x<-c?-c:x));}
static inline double formuladora_gas_turbine_co_kinetics_fast(double in_AH, double in_TIT, int *q) {
  if (!isfinite(in_AH)||!isfinite(in_TIT)) { if (q) *q=1; return 1.5242; }
  if (in_AH<26.777040000000003||in_AH>100.2||in_TIT<999.7999999999998||in_TIT>1101.7999999999997) { if (q) *q=2; return 1.5242; }
  const double s0=(in_AH * 0.01);
  const double s1=(in_TIT + 273.15);
  bool df=false;(void)df;
  const double y_si=((4.776179177275866e-26*(1.0+s0))*_fm_ca2959_ex(_fm_ca2959_gd(60357.26724402808,s1,1e-15,&df),80.0,&df));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 1.5242; }
  const double out=(y_si / 1e-06);
  if (!isfinite(out)||out<0.0||out>264.61606245) { if (q) *q=3; return 1.5242; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_LEAN_H */
