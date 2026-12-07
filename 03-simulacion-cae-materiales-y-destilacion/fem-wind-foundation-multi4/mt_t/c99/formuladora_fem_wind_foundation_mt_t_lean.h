/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mt_t | SHA-256: 3212c90a9632a0986585b2c6 */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_3212c9_sq(double x,bool *f){if(!isfinite(x)||x<0.0){*f=1;return 0.0;}return sqrt(x);}
static inline double _fm_3212c9_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double formuladora_fem_wind_foundation_mt_t_fast(double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, int *q) {
  if (!isfinite(in_Dbot)||!isfinite(in_H1)||!isfinite(in_H2)||!isfinite(in_N)||!isfinite(in_ecc)) { if (q) *q=1; return -0.55316793955; }
  const bool oor=(in_Dbot<16.94||in_Dbot>23.06||in_H1<0.792||in_H1>1.608||in_H2<0.99||in_H2>2.01||in_N<1976.0916532||in_N>4414.7430268||in_ecc<0.0||in_ecc>26.26);
  const double s0=in_Dbot;
  const double s1=in_H1;
  const double s2=in_H2;
  const double s3=(in_N * 1000.0);
  const double s4=in_ecc;
  bool df=false;(void)df;
  const double v0=(s4/15.49095);
  const double v1=(s2/1.5);
  const double y_si=((84231.08000109367+((529839.9219135108*((0.1843431268073787*v1)-(0.13871438511390802*v0)))*_fm_3212c9_lg((((v1*s1)*(s0*s0))/480.0),1e-18,&df)))-(((529839.9219135108*s3)*((1.8314773430066393*v0)-(0.7882579493280212*_fm_3212c9_sq(v0,&df))))/2000000.0));
  if (df||!isfinite(y_si)) { if (q) *q=3; return -0.55316793955; }
  const double out=(y_si / 1000000.0);
  if (!isfinite(out)||out<-3273664.6582||out>1201704.1831) { if (q) *q=3; return -0.55316793955; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_LEAN_H */
