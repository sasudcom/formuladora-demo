/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | zema_hydraulic_testbench | SHA-256: e5d2b68d10e4d9cdb589d1b7 */
#ifndef SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_LEAN_H
#define SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_e5d2b6_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double _fm_e5d2b6_pw(double b,double p,bool *f){if(!isfinite(b)||!isfinite(p)||b<=0.0){*f=1;return 0.0;}return pow(b,p);}
static inline double formuladora_zema_hydraulic_testbench_fast(double in_P_pump, double in_Q_cool, int *q) {
  if (!isfinite(in_P_pump)||!isfinite(in_Q_cool)) { if (q) *q=1; return 2477.497; }
  if (in_P_pump<140.9783665||in_P_pump>192.0205435||in_Q_cool<8.999801000000001||in_Q_cool>10.228798999999999) { if (q) *q=2; return 2477.497; }
  const double s0=(in_P_pump * 100000.0);
  const double s1=(in_Q_cool * 1.6666666666666667e-05);
  bool df=false;(void)df;
  const double v0=(s1/0.00016092808333333336);
  const double v1=_fm_e5d2b6_lg(v0,1e-18,&df);
  const double y_si=(((2391.0172102391557*_fm_e5d2b6_pw((s0/15349434.0),0.866431913571911,&df))+(934.1618581321096*v1))+((2391.0172102391557*v0)*(v1*v1)));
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
