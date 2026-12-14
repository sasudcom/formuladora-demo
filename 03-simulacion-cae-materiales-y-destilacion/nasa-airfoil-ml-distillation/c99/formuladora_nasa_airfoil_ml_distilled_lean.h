/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | nasa_airfoil_ml_distilled | SHA-256: 5c512f234511052026d62868 */
#ifndef SASUD_FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_LEAN_H
#define SASUD_FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_5c512f_p2(double z){return z*z;}
static inline double _fm_5c512f_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_5c512f_lg(double x,double e,bool *f){if(!isfinite(x)||x<=e){*f=1;return log(e);}return log(x);}
static inline double _fm_5c512f_ex(double x,double c,bool *f){if(!isfinite(x)){*f=1;return 1.0;}return exp(x>c?c:(x<-c?-c:x));}
static inline double formuladora_nasa_airfoil_ml_distilled_fast(double in_U_inf, double in_alpha, double in_c, double in_delta_star, double in_f, int *q) {
  if (!isfinite(in_U_inf)||!isfinite(in_alpha)||!isfinite(in_c)||!isfinite(in_delta_star)||!isfinite(in_f)) { if (q) *q=1; return 126.37366397344483; }
  const bool oor=(in_U_inf<31.304||in_U_inf>71.696||in_alpha<-0.222||in_alpha>22.422||in_c<0.023368||in_c>0.230632||in_delta_star<0.000200341||in_delta_star>0.05899140618||in_f<100.0||in_f>20198.0);
  const double s0=in_U_inf;
  const double s1=(in_alpha * 0.017453292519943295);
  const double s2=in_c;
  const double s3=in_delta_star;
  const double s4=in_f;
  bool df=false;(void)df;
  const double y_si=((127.3165310154877+_fm_5c512f_lg(_fm_5c512f_gd(s2,s3,1e-15,&df),1e-18,&df))-_fm_5c512f_p2((1.0+(_fm_5c512f_ex((2.141549226780266*s1),80.0,&df)*_fm_5c512f_lg(_fm_5c512f_gd((0.4113851620887318*s0),(s2*s4),1e-15,&df),1e-18,&df)))));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 126.37366397344483; }
  const double out=y_si;
  if (!isfinite(out)||out<-104555680.44843525||out>140467894.4962294) { if (q) *q=3; return 126.37366397344483; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_LEAN_H */
