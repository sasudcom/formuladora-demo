/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mr_t | SHA-256: 04cadd92bee01b8d1c23a845 */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_04cadd_p2(double z){return z*z;}
static inline double _fm_04cadd_p3(double z){return z*z*z;}
static inline double _fm_04cadd_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_04cadd_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double formuladora_fem_wind_foundation_mr_t_fast(double in_Dbot, double in_Esoil, double in_H1, double in_H2, double in_N, double in_ecc, double in_gammaG, int *q) {
  if (!isfinite(in_Dbot)||!isfinite(in_Esoil)||!isfinite(in_H1)||!isfinite(in_H2)||!isfinite(in_N)||!isfinite(in_ecc)||!isfinite(in_gammaG)) { if (q) *q=1; return -1.34972951105; }
  const bool oor=(in_Dbot<16.94||in_Dbot>23.06||in_Esoil<24.0644806||in_Esoil>119.4874594||in_H1<0.792||in_H1>1.608||in_H2<0.99||in_H2>2.01||in_N<1976.0916532||in_N>4414.7430268||in_ecc<0.0||in_ecc>26.26||in_gammaG<0.898||in_gammaG>1.102);
  const double s0=in_Dbot;
  const double s1=(in_Esoil * 1000000.0);
  const double s2=in_H1;
  const double s3=in_H2;
  const double s4=(in_N * 1000.0);
  const double s5=in_ecc;
  const double s6=in_gammaG;
  bool df=false;(void)df;
  const double v0=(s3/1.5);
  const double v1=(s5/15.49095);
  const double v2=(s0/20.0);
  const double y_si=((_fm_04cadd_gd(((1845553.3944310723*_fm_04cadd_p3(s5))*_fm_04cadd_p2(_fm_04cadd_lg(v2,1e-18,&df))),(_fm_04cadd_p3(s6)*3717.3560202250324),1e-15,&df)-((1205779.3527644344*v2)*(((v1+(0.11633696136062667*v0))+(v1*_fm_04cadd_lg((s4/2000000.0),1e-18,&df)))-0.20030613533775823)))-(((105208.24092424658*v1)*s2)*(v0+(s1/70386850.0))));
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
