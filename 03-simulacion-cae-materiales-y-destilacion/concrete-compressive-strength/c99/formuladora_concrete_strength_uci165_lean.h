/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | concrete_strength_uci165 | SHA-256: aec8bf8755088445bbb8dc8d */
#ifndef SASUD_FORMULADORA_CONCRETE_STRENGTH_UCI165_LEAN_H
#define SASUD_FORMULADORA_CONCRETE_STRENGTH_UCI165_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_aec8bf_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_aec8bf_sq(double x,bool *f){if(!isfinite(x)||x<0.0){*f=1;return 0.0;}return sqrt(x);}
static inline double _fm_aec8bf_ex(double x,double c,bool *f){if(!isfinite(x)){*f=1;return 1.0;}return exp(x>c?c:(x<-c?-c:x));}
static inline double formuladora_concrete_strength_uci165_fast(double in_Age, double in_Cement, double in_Fly_Ash, double in_Slag, double in_Water, int *q) {
  if (!isfinite(in_Age)||!isfinite(in_Cement)||!isfinite(in_Fly_Ash)||!isfinite(in_Slag)||!isfinite(in_Water)) { if (q) *q=1; return 32.96; }
  const bool oor=(in_Age<0.0||in_Age>368.64||in_Cement<97.74||in_Cement>532.26||in_Fly_Ash<0.0||in_Fly_Ash>202.101||in_Slag<0.0||in_Slag>362.99399999999997||in_Water<120.548||in_Water>248.252);
  const double s0=(in_Age * 86400.0);
  const double s1=in_Cement;
  const double s2=in_Fly_Ash;
  const double s3=in_Slag;
  const double s4=in_Water;
  bool df=false;(void)df;
  const double y_si=((175803175.88757226*(1.0-_fm_aec8bf_ex((-((1.1579294839941203*_fm_aec8bf_sq((s0/2419200.0),&df)))),80.0,&df)))*_fm_aec8bf_ex(_fm_aec8bf_gd((-((2.323077391679051*s4))),((s1+(0.5852999193875796*s2))+(0.7642292806443151*s3)),1e-15,&df),80.0,&df));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 32.96; }
  const double out=(y_si / 1000000.0);
  if (!isfinite(out)||out<0.0||out>82750000.0) { if (q) *q=3; return 32.96; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_CONCRETE_STRENGTH_UCI165_LEAN_H */
