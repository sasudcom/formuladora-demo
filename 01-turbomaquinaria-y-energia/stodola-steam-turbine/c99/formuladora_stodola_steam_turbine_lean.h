/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | stodola_steam_turbine | SHA-256: 4be902b4468c200802a88bdb */
#ifndef SASUD_FORMULADORA_STODOLA_STEAM_TURBINE_LEAN_H
#define SASUD_FORMULADORA_STODOLA_STEAM_TURBINE_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_4be902_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_4be902_sq(double x,bool *f){if(!isfinite(x)||x<0.0){*f=1;return 0.0;}return sqrt(x);}
static inline double formuladora_stodola_steam_turbine_fast(double in_x1, double in_x2, double in_x3, double in_x4, int *q) {
  if (!isfinite(in_x1)||!isfinite(in_x2)||!isfinite(in_x3)||!isfinite(in_x4)) { if (q) *q=1; return 3.4436868063676824; }
  if (in_x1<390042.0675817076||in_x1>1604797.5371250636||in_x2<43859.465990505||in_x2>1265627.980593034||in_x3<3.4013008931334827||in_x3>14.103126292392597||in_x4<0.000765892889315865||in_x4>0.004528015847537235) { if (q) *q=2; return 3.4436868063676824; }
  const double s0=in_x1;
  const double s1=in_x2;
  const double s2=in_x3;
  const double s3=in_x4;
  bool df=false;(void)df;
  const double v0=_fm_4be902_gd(s0,s1,1e-15,&df);
  const double y_si=(((s3*_fm_4be902_sq(s0,&df))*_fm_4be902_sq(s2,&df))*(_fm_4be902_gd(((0.6810405703093613*v0)-0.6569166186078248),(v0-0.9501245593975466),1e-15,&df)-_fm_4be902_gd(0.3088361791192223,(_fm_4be902_gd((s0*s0),(s1*s1),1e-15,&df)-0.27954503010590015),1e-15,&df)));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 3.4436868063676824; }
  const double out=y_si;
  if (!isfinite(out)||out<0.0||out>69.86079166515063) { if (q) *q=3; return 3.4436868063676824; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_STODOLA_STEAM_TURBINE_LEAN_H */
