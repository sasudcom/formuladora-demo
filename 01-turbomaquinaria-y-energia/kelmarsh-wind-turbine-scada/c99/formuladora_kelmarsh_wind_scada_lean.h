/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | kelmarsh_wind_scada | SHA-256: ccc113ab043311e77d404a92 */
#ifndef SASUD_FORMULADORA_KELMARSH_WIND_SCADA_LEAN_H
#define SASUD_FORMULADORA_KELMARSH_WIND_SCADA_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_ccc113_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_kelmarsh_wind_scada_fast(double in_T_amb, double in_v_wind, int *q) {
  if (!isfinite(in_T_amb)||!isfinite(in_v_wind)) { if (q) *q=1; return 494.45598000000007; }
  if (in_T_amb<0.9607250000000089||in_T_amb>35.82177500000002||in_v_wind<3.4401534000000003||in_v_wind>9.5598066) { if (q) *q=2; return 494.45598000000007; }
  const double s0=(in_T_amb + 273.15);
  const double s1=in_v_wind;
  bool df=false;(void)df;
  const double v0=(s1/6.1655);
  const double y_si=_fm_ccc113_gd((-(((574426.3201266294*(s1*s1))*(0.40076814952462025-v0)))),(38.01339025*(0.31414893662522925+(v0*((s0/283.75)-0.6126119587564235)))),1e-15,&df);
  if (df||!isfinite(y_si)) { if (q) *q=3; return 494.45598000000007; }
  const double out=(y_si / 1000.0);
  if (!isfinite(out)||out<0.0||out>11012.486869999999) { if (q) *q=3; return 494.45598000000007; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_KELMARSH_WIND_SCADA_LEAN_H */
