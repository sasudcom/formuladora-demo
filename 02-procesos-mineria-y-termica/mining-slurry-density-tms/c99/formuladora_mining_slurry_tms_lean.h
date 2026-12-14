/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | mining_slurry_tms | SHA-256: e8b00d2e088d86d3349fcb81 */
#ifndef SASUD_FORMULADORA_MINING_SLURRY_TMS_LEAN_H
#define SASUD_FORMULADORA_MINING_SLURRY_TMS_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double _fm_e8b00d_gd(double n,double d,double e,bool *f){if(!isfinite(d)||fabs(d)<=e){*f=1;d=(d<0?-e:e);}return n/d;}
static inline double formuladora_mining_slurry_tms_fast(double in_Q_pulp, double in_dP_exc, double in_dP_fric, int *q) {
  if (!isfinite(in_Q_pulp)||!isfinite(in_dP_exc)||!isfinite(in_dP_fric)) { if (q) *q=1; return 398.32574999999997; }
  if (in_Q_pulp<353.00081||in_Q_pulp>1127.40419||in_dP_exc<4.5350988||in_dP_exc>18.8305212||in_dP_fric<0.564025||in_dP_fric>7.556635) { if (q) *q=2; return 398.32574999999997; }
  const double s0=(in_Q_pulp * 0.0002777777777777778);
  const double s1=(in_dP_exc * 1000.0);
  const double s2=(in_dP_fric * 1000.0);
  bool df=false;(void)df;
  const double y_si=(((0.0649109093420207*s0)*s1)*fabs(_fm_e8b00d_gd((s1-(0.3383334553898627*s2)),s1,1e-15,&df)));
  if (df||!isfinite(y_si)) { if (q) *q=3; return 398.32574999999997; }
  const double out=(y_si / 0.2777777777777778);
  if (!isfinite(out)||out<0.0||out>6408.557999999999) { if (q) *q=3; return 398.32574999999997; }
  if (q) *q=0;
  return out;
}
#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_MINING_SLURRY_TMS_LEAN_H */
