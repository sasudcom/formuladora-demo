/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | zema_hydraulic_testbench | SHA-256: 75cc9e58d6bcb861f9babe61 */
#ifndef SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_LEAN_H
#define SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_75cc9e_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double _fm_75cc9e_pw(double b,double p,bool *f){if(!isfinite(b)||!isfinite(p)||b<=0.0){*f=1;return 0.0;}return pow(b,p);}
static inline double formuladora_zema_hydraulic_testbench_fast(double in_P_pump, double in_T_oil, int *q) {
  if (!isfinite(in_P_pump)||!isfinite(in_T_oil)) { if (q) *q=1; return 2477.497; }
  if (in_P_pump<140.9783665||in_P_pump>192.0205435||in_T_oil<34.90520200000003||in_T_oil>56.01899800000001) { if (q) *q=2; return 2477.497; }
  const double s0=(in_P_pump * 100000.0);
  const double s1=(in_T_oil + 273.15);
  bool df=false;(void)df;
  const double y_si=((2389.94894432479*_fm_75cc9e_pw((s0/15349434.0),0.8664402826858086,&df))-(1767.3426144900448*_fm_75cc9e_lg((s1/318.87239999999997),1e-18,&df)));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 2477.497; }
  const double out=y_si;
  if (!isfinite(out)||out<0.0||out>6944.414999999999) { if (q) *q=3; return 2477.497; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_LEAN_H */
