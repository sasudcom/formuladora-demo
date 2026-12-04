/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | fem_wind_foundation_mr_t | SHA-256: 335643135ebafc7740783934 */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_LEAN_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_335643_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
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
  const double v0=(s1/70386850.0);
  const double v1=(s3/1.5);
  const double v2=(s5/15.49095);
  const double v3=(s0/20.0);
  const double y_si=(((-(((1212016.6488379186*v3)*(((v2+(0.11928047866730815*v1))+(v2*_fm_335643_lg((s4/2000000.0),1e-18,&df)))-0.21247180545916233))))-((((120795.04995469323*v2)*s2)*(v0+v1))/1.2))-(((((1212016.6488379186*v2)*(v0-3.8799453698929636))*(v2-s6))*_fm_335643_lg(v3,1e-18,&df))*_fm_335643_lg(((s0*s0)/400.0),1e-18,&df)));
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
