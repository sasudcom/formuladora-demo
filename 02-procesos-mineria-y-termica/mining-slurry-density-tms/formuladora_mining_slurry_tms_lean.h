/* SASUD — Sistemas Avanzados de Sudameira | Formuladora | mining_slurry_tms | SHA-256: 3ba4c68b6d68f9282c748c43 */
#ifndef SASUD_FORMULADORA_MINING_SLURRY_TMS_LEAN_H
#define SASUD_FORMULADORA_MINING_SLURRY_TMS_LEAN_H
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
static inline double formuladora_mining_slurry_tms_fast(double in_Q_pulp, double in_dP_exc, double in_dP_fric, int *q) {
  if (!isfinite(in_Q_pulp)||!isfinite(in_dP_exc)||!isfinite(in_dP_fric)) { if (q) *q=1; return 398.32574999999997; }
  if (in_Q_pulp<353.00081||in_Q_pulp>1127.40419||in_dP_exc<4.5350988||in_dP_exc>18.8305212||in_dP_fric<0.564025||in_dP_fric>7.556635) { if (q) *q=2; return 398.32574999999997; }
  const double s0=(in_Q_pulp * 0.0002777777777777778);
  const double s1=(in_dP_exc * 1000.0);
  const double s2=(in_dP_fric * 1000.0);
  bool df=false;(void)df;
  const double y_si=(((12.349413300147415*s0)*(((10.74047781636118*s1)/9990.805)-(s2/2749.36)))/0.20452749999999997);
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
