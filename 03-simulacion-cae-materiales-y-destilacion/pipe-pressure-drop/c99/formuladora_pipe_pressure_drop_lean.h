/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | pipe_pressure_drop | SHA-256: db9f7970e351a0a4efe779fa */
#ifndef SASUD_FORMULADORA_PIPE_PRESSURE_DROP_LEAN_H
#define SASUD_FORMULADORA_PIPE_PRESSURE_DROP_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_db9f79_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_pipe_pressure_drop_fast(double in_D, double in_L, double in_Q, double in_epsilon, double in_mu, double in_rho, int *q) {
  if (!isfinite(in_D)||!isfinite(in_L)||!isfinite(in_Q)||!isfinite(in_epsilon)||!isfinite(in_mu)||!isfinite(in_rho)) { if (q) *q=1; return 36191.179062585805; }
  if (in_D<0.08209265177519705||in_D>0.19931871516034605||in_L<59.883095170606936||in_L>236.8069262961379||in_Q<0.002360670473285864||in_Q>0.12406423807453913||in_epsilon<4.9634636555953295e-06||in_epsilon>0.0004016147304611585||in_mu<0.000526163018492251||in_mu>0.005362109186285448||in_rho<876.771217020281||in_rho>1065.906550807288) { if (q) *q=2; return 36191.179062585805; }
  const double s0=in_D;
  const double s1=in_L;
  const double s2=in_Q;
  const double s3=in_epsilon;
  const double s4=in_mu;
  const double s5=in_rho;
  bool df=false;(void)df;
  const double y_si=_fm_db9f79_gd((-(((((38039.54416588743*s1)*s5)*(s2*s2))*6.410297288664966e-05))),((((pow(s0,5.0)*148.35545264180564)*0.0011934203675649105)*969.19477147571)*(((((0.03631118110850306*s3)/3.7035592937273e-05)+((0.03631118110850306*s4)/0.0017210391905492))-1.0)-((0.03631118110850306*s2)/0.0345459168001793))),1e-15,&df);
  if (df||!isfinite(y_si)) { if (q) *q=3; return 36191.179062585805; }
  const double out=y_si;
  if (!isfinite(out)||out<0.0||out>2022833.1232544922) { if (q) *q=3; return 36191.179062585805; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_PIPE_PRESSURE_DROP_LEAN_H */
