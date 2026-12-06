/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | electric_motor_thermal | SHA-256: 640dfd35b024595149033adc */
#ifndef SASUD_FORMULADORA_ELECTRIC_MOTOR_THERMAL_LEAN_H
#define SASUD_FORMULADORA_ELECTRIC_MOTOR_THERMAL_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_640dfd_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double _fm_640dfd_pw(double b,double p,bool *f){if(!isfinite(b)||!isfinite(p)||b<=0.0){*f=1;return 0.0;}return pow(b,p);}
static inline double formuladora_electric_motor_thermal_fast(double in_G_base, double in_G_forced, double in_I, double in_P_other, double in_R_amb, double in_T_amb, double in_alpha_R, double in_v_air, double in_v_rated, int *q) {
  if (!isfinite(in_G_base)||!isfinite(in_G_forced)||!isfinite(in_I)||!isfinite(in_P_other)||!isfinite(in_R_amb)||!isfinite(in_T_amb)||!isfinite(in_alpha_R)||!isfinite(in_v_air)||!isfinite(in_v_rated)) { if (q) *q=1; return 328.2405129218611; }
  if (in_G_base<13.30881152067624||in_G_base>30.044996917038||in_G_forced<8.848452194757376||in_G_forced>24.05955601171358||in_I<19.06315148535733||in_I>107.29233547232698||in_P_other<32.39180208382084||in_P_other>284.99951169414066||in_R_amb<0.10057918982051407||in_R_amb>0.3434387822325281||in_T_amb<277.15114445122185||in_T_amb>316.62744287924494||in_alpha_R<0.003760930764531976||in_alpha_R>0.004089731469531424||in_v_air<0.376147988821371||in_v_air>6.1230628031716545||in_v_rated<1.9859392952271244||in_v_rated>5.099629853816524) { if (q) *q=2; return 328.2405129218611; }
  const double s0=in_G_base;
  const double s1=in_G_forced;
  const double s2=in_I;
  const double s3=in_P_other;
  const double s4=in_R_amb;
  const double s5=in_T_amb;
  const double s6=in_alpha_R;
  const double s7=in_v_air;
  const double s8=in_v_rated;
  bool df=false;(void)df;
  const double v0=(s4*(s2*s2));
  const double v1=_fm_640dfd_gd(1.0,((1.1032986092367452*s0)+((1.11206932807287*s1)*_fm_640dfd_pw(_fm_640dfd_gd(s7,s8,1e-15,&df),0.7143305079728175,&df))),1e-15,&df);
  const double y_si=(s5+((v1*(1.0+(((2.238842774533931*v0)*v1)*s6)))*(v0+(0.9890919449577233*s3))));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 328.2405129218611; }
  const double out=y_si;
  if (!isfinite(out)||out<0.0||out>1161.50160759541) { if (q) *q=3; return 328.2405129218611; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_ELECTRIC_MOTOR_THERMAL_LEAN_H */
