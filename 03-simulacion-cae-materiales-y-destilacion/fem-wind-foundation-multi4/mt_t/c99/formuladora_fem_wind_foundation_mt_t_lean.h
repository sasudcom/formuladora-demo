/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mt_t | SHA-256: 8f0b4d627c45a0d9328e3757 */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_8f0b4d_sq(double x,bool *f){if(!isfinite(x)||x<0.0){*f=1;return 0.0;}return sqrt(x);}
static inline double _fm_8f0b4d_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double formuladora_fem_wind_foundation_mt_t_fast(double in_Dbot, double in_H1, double in_H2, double in_H3, double in_N, double in_ecc, int *q) {
  if (!isfinite(in_Dbot)||!isfinite(in_H1)||!isfinite(in_H2)||!isfinite(in_H3)||!isfinite(in_N)||!isfinite(in_ecc)) { if (q) *q=1; return -0.55316793955; }
  const bool oor=(in_Dbot<16.94||in_Dbot>23.06||in_H1<0.792||in_H1>1.608||in_H2<0.99||in_H2>2.01||in_H3<0.792||in_H3>1.608||in_N<1976.0916532||in_N>4414.7430268||in_ecc<0.0||in_ecc>26.26);
  const double s0=in_Dbot;
  const double s1=in_H1;
  const double s2=in_H2;
  const double s3=in_H3;
  const double s4=(in_N * 1000.0);
  const double s5=in_ecc;
  bool df=false;(void)df;
  const double v0=(s2/1.5);
  const double v1=(s5/15.49095);
  const double y_si=(-(((80006.44905903235*(1.0+((0.04300904590492849*v0)*(s3*s3))))*((((s4*((11.330905479045143*v1)-(4.84035172892411*_fm_8f0b4d_sq(v1,&df))))/2000000.0)-1.0)-(((1.090041314837985*v0)-(0.6857947647117145*v1))*_fm_8f0b4d_lg((((v0*s1)*(s0*s0))/480.0),1e-18,&df))))));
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
