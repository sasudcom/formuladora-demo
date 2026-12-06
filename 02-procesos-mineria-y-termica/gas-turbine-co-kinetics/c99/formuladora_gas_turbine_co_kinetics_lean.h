/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | gas_turbine_co_kinetics | SHA-256: 160f60ef9d91d1a9c7eb36d3 */
#ifndef SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_LEAN_H
#define SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_160f60_p3(double z){return z*z*z;}
static inline double _fm_160f60_p4(double z){double z2=z*z;return z2*z2;}
static inline double _fm_160f60_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_gas_turbine_co_kinetics_fast(double in_AP, double in_AT, double in_TAT, double in_TEY, double in_TIT, int *q) {
  if (!isfinite(in_AP)||!isfinite(in_AT)||!isfinite(in_TAT)||!isfinite(in_TEY)||!isfinite(in_TIT)) { if (q) *q=1; return 1.5242; }
  if (in_AP<985.3665||in_AP>1034.6835||in_AT<-0.05654149999999847||in_AT>35.27539149999998||in_TAT<512.0684||in_TAT>550.9916000000001||in_TEY<99.4256||in_TEY>175.35440000000003||in_TIT<999.7999999999998||in_TIT>1101.7999999999997) { if (q) *q=2; return 1.5242; }
  const double s0=(in_AP * 100.0);
  const double s1=(in_AT + 273.15);
  const double s2=(in_TAT + 273.15);
  const double s3=(in_TEY * 3600000000.0);
  const double s4=(in_TIT + 273.15);
  bool df=false;(void)df;
  const double y_si=_fm_160f60_gd((-(((((((1.551389681211228e-05*_fm_160f60_p4(s0))*7204048243.867874)*557523050.4304639)*5.379907015547487e+46)*2525735250.1316247)*((6.6740930757696155+_fm_160f60_gd((823.04*(((0.45131926392394656*_fm_160f60_p3(s3))/1.1170717711390771e+35)-6.2232915879157735)),s2,1e-15,&df))-(s3/481608000000.0))))),((((_fm_160f60_p4(s1)*_fm_160f60_p3(s2))*_fm_160f60_p4(s3))*_fm_160f60_p3(s4))*1.0521914554515456e+20),1e-15,&df);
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
