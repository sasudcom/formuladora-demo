/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mr_c | SHA-256: a6d27baa1d1579e139e0e903 */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_a6d27b_p4(double z){double z2=z*z;return z2*z2;}
static inline double _fm_a6d27b_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double formuladora_fem_wind_foundation_mr_c_fast(double in_Dbot, double in_Esoil, double in_H1, double in_N, double in_ecc, int *q) {
  if (!isfinite(in_Dbot)||!isfinite(in_Esoil)||!isfinite(in_H1)||!isfinite(in_N)||!isfinite(in_ecc)) { if (q) *q=1; return 1.5649400434; }
  const bool oor=(in_Dbot<16.94||in_Dbot>23.06||in_Esoil<24.0644806||in_Esoil>119.4874594||in_H1<0.792||in_H1>1.608||in_N<1976.0916532||in_N>4414.7430268||in_ecc<0.0||in_ecc>26.26);
  const double s0=in_Dbot;
  const double s1=(in_Esoil * 1000000.0);
  const double s2=in_H1;
  const double s3=(in_N * 1000.0);
  const double s4=in_ecc;
  bool df=false;(void)df;
  const double v0=(s0/20.0);
  const double v1=(s4/15.49095);
  const double v2=((_fm_a6d27b_p4(s0)*_fm_a6d27b_p4((v0+(0.1685456674398669*v1))))/160000.0);
  const double v3=(v1*(((s3/2000000.0)+((0.10018521561894422*(s3*s3))/4000000000000.0))-((0.18765971815816077*s1)/70386850.0)));
  const double v4=(v3+(0.04206567266386643*v2));
  const double y_si=(((1427564.0971400049*v3)+(60051.44401697947*v2))-((142071.95046135387*v4)*((v4*_fm_a6d27b_lg(v0,1e-18,&df))+_fm_a6d27b_lg((s2/1.2),1e-18,&df))));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 1.5649400434; }
  const double out=(y_si / 1000000.0);
  if (!isfinite(out)||out<-1032343.2268||out>7048034.742799999) { if (q) *q=3; return 1.5649400434; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_LEAN_H */
