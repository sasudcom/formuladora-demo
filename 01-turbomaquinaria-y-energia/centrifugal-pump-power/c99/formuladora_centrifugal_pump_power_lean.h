/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | centrifugal_pump_power | SHA-256: a38be65f55904b8c62b2f0f9 */
#ifndef SASUD_FORMULADORA_CENTRIFUGAL_PUMP_POWER_LEAN_H
#define SASUD_FORMULADORA_CENTRIFUGAL_PUMP_POWER_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_a38be6_p2(double z){return z*z;}
static inline double _fm_a38be6_p3(double z){return z*z*z;}
static inline double _fm_a38be6_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_centrifugal_pump_power_fast(double in_D, double in_Q, double in_delta_p, double in_mu, double in_n, double in_rho, int *q) {
  if (!isfinite(in_D)||!isfinite(in_Q)||!isfinite(in_delta_p)||!isfinite(in_mu)||!isfinite(in_n)||!isfinite(in_rho)) { if (q) *q=1; return 16724.667415888507; }
  const bool oor=(in_D<0.22744901227713013||in_D>0.4803827465598631||in_Q<0.0042927227674676655||in_Q>0.709233564318794||in_delta_p<8062.969747860198||in_delta_p>583180.9166566945||in_mu<0.00048626454507695604||in_mu>0.0077551260430908445||in_n<19.614271962919574||in_n>58.36533601810979||in_rho<846.5396935614529||in_rho>1083.8319846615668);
  const double s0=in_D;
  const double s1=in_Q;
  const double s2=in_delta_p;
  const double s3=in_mu;
  const double s4=in_n;
  const double s5=in_rho;
  bool df=false;(void)df;
  const double v0=_fm_a38be6_p3(s0);
  const double y_si=((((0.8044398896978341*s1)*s2)+(((560.7910000601842*v0)*s3)*(s4*s4)))+((((4.694134927185168*s5)*pow(s0,5.0))*_fm_a38be6_p3(s4))*(0.0035731192877010536+_fm_a38be6_p2((0.038321670332246066-_fm_a38be6_gd(s1,(v0*s4),1e-15,&df))))));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 16724.667415888507; }
  const double out=y_si;
  if (!isfinite(out)||out<0.0||out>460541791745.7853) { if (q) *q=3; return 16724.667415888507; }
  if (q) *q=oor?2:0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_CENTRIFUGAL_PUMP_POWER_LEAN_H */
