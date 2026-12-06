/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | chemical_reactor_cstr | SHA-256: fd001d852146d408f2fa77ea */
#ifndef SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_LEAN_H
#define SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_fd001d_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_fd001d_ex(double x,double c,bool *f){if(!isfinite(x)){*f=1;return 1.0;}return exp(x>c?c:(x<-c?-c:x));}
static inline double formuladora_chemical_reactor_cstr_fast(double in_C_A0, double in_F_feed, double in_T_react, double in_V_liq, int *q) {
  if (!isfinite(in_C_A0)||!isfinite(in_F_feed)||!isfinite(in_T_react)||!isfinite(in_V_liq)) { if (q) *q=1; return 0.24330000000000002; }
  if (in_C_A0<115.01349||in_C_A0>624.8615100000001||in_F_feed<17.326792||in_F_feed>95.765608||in_T_react<51.50855999999997||in_T_react>112.54944000000002||in_V_liq<0.342311||in_V_liq>1.157189) { if (q) *q=2; return 0.24330000000000002; }
  const double s0=in_C_A0;
  const double s1=(in_F_feed * 1.6666666666666667e-05);
  const double s2=(in_T_react + 273.15);
  const double s3=in_V_liq;
  bool df=false;(void)df;
  const double v0=(s3*_fm_fd001d_ex(((37015.95344143902*(0.0028175363462188663-_fm_fd001d_gd(1.0,s2,1e-15,&df)))/8.314462618),80.0,&df));
  const double y_si=_fm_fd001d_gd((((0.014156353006648983*v0)*s0)*s1),(s1+(0.01506076183627673*v0)),1e-15,&df);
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
