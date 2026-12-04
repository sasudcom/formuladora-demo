/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mt_c | SHA-256: dee4e3fc3cca32e273b27f0c */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_dee4e3_sq(double x,bool *f){if(!isfinite(x)||x<0.0){*f=1;return 0.0;}return sqrt(x);}
static inline double formuladora_fem_wind_foundation_mt_c_fast(double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, int *q) {
  if (!isfinite(in_Dbot)||!isfinite(in_H1)||!isfinite(in_H2)||!isfinite(in_N)||!isfinite(in_ecc)) { if (q) *q=1; return 1.1016659173; }
  const bool oor=(in_Dbot<16.94||in_Dbot>23.06||in_H1<0.792||in_H1>1.608||in_H2<0.99||in_H2>2.01||in_N<1976.0916532||in_N>4414.7430268||in_ecc<0.0||in_ecc>26.26);
  const double s0=in_Dbot;
  const double s1=in_H1;
  const double s2=in_H2;
  const double s3=(in_N * 1000.0);
  const double s4=in_ecc;
  bool df=false;(void)df;
  const double v0=(s2/1.5);
  const double v1=(s4/15.49095);
  const double y_si=((((683776.6348025294*s3)*_fm_dee4e3_sq((v0+((v1*s0)/20.0)),&df))*(_fm_dee4e3_sq(v1,&df)+(((0.08974422292576782*_fm_dee4e3_sq(v0,&df))*(s1*s1))/1.44)))/2000000.0);
  if (df||!isfinite(y_si)) { if (q) *q=3; return 1.1016659173; }
  const double out=(y_si / 1000000.0);
  if (!isfinite(out)||out<-1020301.5429||out>4312757.6055) { if (q) *q=3; return 1.1016659173; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_LEAN_H */
