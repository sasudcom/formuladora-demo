/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | zema_hydraulic_testbench | SHA-256: 980e228c5e5096ece4fbf1a5 */
#ifndef SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_LEAN_H
#define SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_980e22_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_zema_hydraulic_testbench_fast(double in_P_pump, double in_Q_work, double in_T_oil, int *q) {
  if (!isfinite(in_P_pump)||!isfinite(in_Q_work)||!isfinite(in_T_oil)) { if (q) *q=1; return 2477.497; }
  if (in_P_pump<140.9783665||in_P_pump>192.0205435||in_Q_work<0.0||in_Q_work>8.030658500000001||in_T_oil<34.90520200000003||in_T_oil>56.01899800000001) { if (q) *q=2; return 2477.497; }
  const double s0=(in_P_pump * 100000.0);
  const double s1=(in_Q_work * 1.6666666666666667e-05);
  const double s2=(in_T_oil + 273.15);
  bool df=false;(void)df;
  const double y_si=(((_fm_980e22_gd(549382.7445676683,s2,1e-15,&df)+(0.0001364739826446614*s0))+((0.007460023017667985*s0)*s1))-1442.344596276958);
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
