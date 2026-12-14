/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mr_t | SHA-256: b471c382eb3182c8216de0d6 */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_b471c3_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_fem_wind_foundation_mr_t_fast(double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, double in_gammaG, int *q) {
  if (!isfinite(in_Dbot)||!isfinite(in_H1)||!isfinite(in_H2)||!isfinite(in_N)||!isfinite(in_ecc)||!isfinite(in_gammaG)) { if (q) *q=1; return -1.34972951105; }
  const bool oor=(in_Dbot<16.94||in_Dbot>23.06||in_H1<0.792||in_H1>1.608||in_H2<0.99||in_H2>2.01||in_N<1976.0916532||in_N>4414.7430268||in_ecc<0.0||in_ecc>26.26||in_gammaG<0.898||in_gammaG>1.102);
  const double s0=in_Dbot;
  const double s1=in_H1;
  const double s2=in_H2;
  const double s3=(in_N * 1000.0);
  const double s4=in_ecc;
  const double s5=in_gammaG;
  bool df=false;(void)df;
  const double y_si=(-((((0.0020903565637828934*s3)*(s4-0.863584635045016))*((s0+((2.038472257099*s1)*s2))-_fm_b471c3_gd((1.426561236921289e-06*s3),s5,1e-15,&df)))));
  if (df||!isfinite(y_si)) { if (q) *q=3; return -1.34972951105; }
  const double out=(y_si / 1000000.0);
  if (!isfinite(out)||out<-5366151.2957999995||out>1251650.7555) { if (q) *q=3; return -1.34972951105; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_LEAN_H */
