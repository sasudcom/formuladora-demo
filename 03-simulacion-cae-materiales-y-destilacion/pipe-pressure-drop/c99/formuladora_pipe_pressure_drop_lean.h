/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | pipe_pressure_drop | SHA-256: e0ca27a7c428cfb89ccce786 */
#ifndef SASUD_FORMULADORA_PIPE_PRESSURE_DROP_LEAN_H
#define SASUD_FORMULADORA_PIPE_PRESSURE_DROP_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_e0ca27_p2(double z){return z*z;}
static inline double _fm_e0ca27_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_e0ca27_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double _fm_e0ca27_pw(double b,double p,bool *f){if(!isfinite(b)||!isfinite(p)||b<=0.0){*f=1;return 0.0;}return pow(b,p);}
static inline double formuladora_pipe_pressure_drop_fast(double in_D, double in_L, double in_Q, double in_epsilon, double in_mu, double in_rho, int *q) {
  if (!isfinite(in_D)||!isfinite(in_L)||!isfinite(in_Q)||!isfinite(in_epsilon)||!isfinite(in_mu)||!isfinite(in_rho)) { if (q) *q=1; return 36191.179062585805; }
  const bool oor=(in_D<0.08209265177519705||in_D>0.19931871516034605||in_L<59.883095170606936||in_L>236.8069262961379||in_Q<0.002360670473285864||in_Q>0.12406423807453913||in_epsilon<4.9634636555953295e-06||in_epsilon>0.0004016147304611585||in_mu<0.000526163018492251||in_mu>0.005362109186285448||in_rho<876.771217020281||in_rho>1065.906550807288);
  const double s0=in_D;
  const double s1=in_L;
  const double s2=in_Q;
  const double s3=in_epsilon;
  const double s4=in_mu;
  const double s5=in_rho;
  bool df=false;(void)df;
  const double y_si=_fm_e0ca27_gd((((1.3578468268803285*s1)*s5)*(s2*s2)),(pow(s0,5.0)*_fm_e0ca27_p2(_fm_e0ca27_lg(((4.4001078547774295*_fm_e0ca27_pw(_fm_e0ca27_gd((s0*s4),(s2*s5),1e-15,&df),0.9824140205184129,&df))+(0.19854280883643977*_fm_e0ca27_pw(_fm_e0ca27_gd(s3,s0,1e-15,&df),1.0978774702409912,&df))),1e-18,&df))),1e-15,&df);
  if (df||!isfinite(y_si)) { if (q) *q=3; return 36191.179062585805; }
  const double out=y_si;
  if (!isfinite(out)||out<0.0||out>338374191757.7281) { if (q) *q=3; return 36191.179062585805; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_PIPE_PRESSURE_DROP_LEAN_H */
