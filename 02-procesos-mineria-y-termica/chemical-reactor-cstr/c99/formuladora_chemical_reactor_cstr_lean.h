/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | chemical_reactor_cstr | SHA-256: fafe58e942466f9bc950326d */
#ifndef SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_LEAN_H
#define SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_fafe58_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_fafe58_sq(double x,bool *f){if(!isfinite(x)||x<0.0){*f=1;return 0.0;}return sqrt(x);}
static inline double formuladora_chemical_reactor_cstr_fast(double in_C_A0, double in_F_feed, double in_T_react, double in_V_liq, int *q) {
  if (!isfinite(in_C_A0)||!isfinite(in_F_feed)||!isfinite(in_T_react)||!isfinite(in_V_liq)) { if (q) *q=1; return 0.24330000000000002; }
  if (in_C_A0<115.01349||in_C_A0>624.8615100000001||in_F_feed<17.326792||in_F_feed>95.765608||in_T_react<51.50855999999997||in_T_react>112.54944000000002||in_V_liq<0.342311||in_V_liq>1.157189) { if (q) *q=2; return 0.24330000000000002; }
  const double s0=in_C_A0;
  const double s1=(in_F_feed * 1.6666666666666667e-05);
  const double s2=(in_T_react + 273.15);
  const double s3=in_V_liq;
  bool df=false;(void)df;
  const double v0=(s2/354.91999999999996);
  const double y_si=(-(((s0*s1)*((0.2087594920056615+((v0-1.114621539597509)*((v0+((s2*s2)/125968.20639999997))-_fm_fafe58_gd(_fm_fafe58_sq(_fm_fafe58_gd(s1,(s3*0.0012085432807803437),1e-15,&df),&df),(v0-0.2472668327139449),1e-15,&df))))-v0))));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 0.24330000000000002; }
  const double out=y_si;
  if (!isfinite(out)||out<0.0||out>5.898149999999999) { if (q) *q=3; return 0.24330000000000002; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_LEAN_H */
