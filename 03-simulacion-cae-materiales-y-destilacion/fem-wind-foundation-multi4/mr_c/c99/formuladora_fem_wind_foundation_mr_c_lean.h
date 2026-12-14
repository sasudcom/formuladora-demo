/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mr_c | SHA-256: 6cce0cd49d212710b4f95785 */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_6cce0c_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_6cce0c_pw(double b,double p,bool *f){if(!isfinite(b)||!isfinite(p)||b<=0.0){*f=1;return 0.0;}return pow(b,p);}
static inline double formuladora_fem_wind_foundation_mr_c_fast(double in_Dbot, double in_Econc, double in_Esoil, double in_H1, double in_N, double in_ecc, int *q) {
  if (!isfinite(in_Dbot)||!isfinite(in_Econc)||!isfinite(in_Esoil)||!isfinite(in_H1)||!isfinite(in_N)||!isfinite(in_ecc)) { if (q) *q=1; return 1.5649400434; }
  const bool oor=(in_Dbot<16.94||in_Dbot>23.06||in_Econc<29930.0||in_Econc>37070.0||in_Esoil<24.0644806||in_Esoil>119.4874594||in_H1<0.792||in_H1>1.608||in_N<1976.0916532||in_N>4414.7430268||in_ecc<0.0||in_ecc>26.26);
  const double s0=in_Dbot;
  const double s1=(in_Econc * 1000000.0);
  const double s2=(in_Esoil * 1000000.0);
  const double s3=in_H1;
  const double s4=(in_N * 1000.0);
  const double s5=in_ecc;
  bool df=false;(void)df;
  const double y_si=(((s4*_fm_6cce0c_pw(_fm_6cce0c_gd(s0,s3,1e-15,&df),0.11757524172561329,&df))*_fm_6cce0c_pw(_fm_6cce0c_gd(s1,s2,1e-15,&df),0.07092112627413583,&df))*((0.020859125773922464+(0.02076684569380003*s5))+(3.922714386486344e-05*(s5*s5))));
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
