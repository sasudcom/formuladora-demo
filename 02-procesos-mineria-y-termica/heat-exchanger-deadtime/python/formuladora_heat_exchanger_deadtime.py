"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_heat_exchanger_deadtime.py
Caso: heat_exchanger_deadtime | SHA-256 Expediente: 4e17782752405ba8b617e5deaa8d48f6460d5e81416396a8d176c929f87b86e8

Códigos de calidad (`quality_code`):
  0 = OK
  1 = NAN_OR_INF_HOLD
  2 = OUT_OF_RANGE_HOLD
  3 = DOMAIN_GUARD_HOLD
  4 = DT_MISMATCH_HOLD
  5 = NULL_STATE_ERR
"""

from __future__ import annotations

from dataclasses import dataclass, field
import math

DOSSIER_SHA256 = '4e17782752405ba8b617e5deaa8d48f6460d5e81416396a8d176c929f87b86e8'
NOMINAL_DT_S = 10.0
SAFE_DEFAULT_OUT = 1577.43065
IS_STATEFUL = True
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT
    buf_fifo_T_hot_in: list[float] = field(default_factory=lambda: [0.0] * 8)
    head_fifo_T_hot_in: int = 0
    buf_fifo_m_dot_hot: list[float] = field(default_factory=lambda: [0.0] * 7)
    head_fifo_m_dot_hot: int = 0


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_T_cold_in: float, in_T_hot_in: float, in_m_dot_cold: float, in_m_dot_hot: float, dt_scan_s: float = 10.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_T_cold_in = float(in_T_cold_in)
    if not math.isfinite(in_T_cold_in):
        return state.last_valid_out, 1
    in_T_hot_in = float(in_T_hot_in)
    if not math.isfinite(in_T_hot_in):
        return state.last_valid_out, 1
    in_m_dot_cold = float(in_m_dot_cold)
    if not math.isfinite(in_m_dot_cold):
        return state.last_valid_out, 1
    in_m_dot_hot = float(in_m_dot_hot)
    if not math.isfinite(in_m_dot_hot):
        return state.last_valid_out, 1
    dt_scan_s = float(dt_scan_s)
    if (not math.isfinite(dt_scan_s)) or dt_scan_s <= 0.0 or dt_scan_s > 1.0e9:
        return state.last_valid_out, 1
    if abs(dt_scan_s - 10.0) > 0.5:
        return state.last_valid_out, 4
    if in_T_cold_in < 20.118730000000024 or in_T_cold_in > 27.908470000000026:
        return state.last_valid_out, 2
    if in_T_hot_in < 116.84590699999998 or in_T_hot_in > 158.87939300000002:
        return state.last_valid_out, 2
    if in_m_dot_cold < 5.1708504 or in_m_dot_cold > 8.4399096:
        return state.last_valid_out, 2
    if in_m_dot_hot < 1.870577 or in_m_dot_hot > 6.628163000000001:
        return state.last_valid_out, 2
    si_T_cold_in_raw = (in_T_cold_in + 273.15)
    si_T_hot_in_raw = (in_T_hot_in + 273.15)
    si_m_dot_cold_raw = in_m_dot_cold
    si_m_dot_hot_raw = in_m_dot_hot
    _prev_init = state.initialized
    _prev_buf_fifo_T_hot_in = list(state.buf_fifo_T_hot_in)
    _prev_head_fifo_T_hot_in = state.head_fifo_T_hot_in
    _prev_buf_fifo_m_dot_hot = list(state.buf_fifo_m_dot_hot)
    _prev_head_fifo_m_dot_hot = state.head_fifo_m_dot_hot
    if (not state.initialized) or reset:
        state.buf_fifo_T_hot_in = [si_T_hot_in_raw] * 8
        state.head_fifo_T_hot_in = 0
        si_T_hot_in = si_T_hot_in_raw
        state.buf_fifo_m_dot_hot = [si_m_dot_hot_raw] * 7
        state.head_fifo_m_dot_hot = 0
        si_m_dot_hot = si_m_dot_hot_raw
        state.initialized = True
    else:
        state.head_fifo_T_hot_in = (state.head_fifo_T_hot_in + 1) % 8
        state.buf_fifo_T_hot_in[state.head_fifo_T_hot_in] = si_T_hot_in_raw
        read_fifo_T_hot_in = (state.head_fifo_T_hot_in + 1) % 8
        si_T_hot_in = state.buf_fifo_T_hot_in[read_fifo_T_hot_in]
        state.head_fifo_m_dot_hot = (state.head_fifo_m_dot_hot + 1) % 7
        state.buf_fifo_m_dot_hot[state.head_fifo_m_dot_hot] = si_m_dot_hot_raw
        read_fifo_m_dot_hot = (state.head_fifo_m_dot_hot + 1) % 7
        si_m_dot_hot = state.buf_fifo_m_dot_hot[read_fifo_m_dot_hot]
    domain_fault = False
    g_rpb_1 = ((si_m_dot_cold_raw) / 6.749485)
    if (not math.isfinite(g_rpb_1)) or g_rpb_1 <= 1.0e-18:
        domain_fault = True; g_rpb_1 = 1.0
    if abs((0.6015863355488338) * math.log(g_rpb_1)) > 80.0:
        domain_fault = True; g_rpb_1 = 1.0
    g_den_2 = si_m_dot_hot
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_rpb_3 = ((4.017725) / g_den_2)
    if (not math.isfinite(g_rpb_3)) or g_rpb_3 <= 1.0e-18:
        domain_fault = True; g_rpb_3 = 1.0
    if abs((0.5768235607179066) * math.log(g_rpb_3)) > 80.0:
        domain_fault = True; g_rpb_3 = 1.0
    g_ex_4 = (-(((2.2896685764551665 * math.pow(g_rpb_1, 0.6015863355488338)) * math.pow(g_rpb_3, 0.5768235607179066))))
    if (not math.isfinite(g_ex_4)) or abs(g_ex_4) > 80.0:
        domain_fault = True; g_ex_4 = 0.0
    y_si_out = (-((((3747.6878098016027 * si_m_dot_hot) * (1.0 - math.exp(g_ex_4))) * (si_T_cold_in_raw - si_T_hot_in))))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        state.initialized = _prev_init
        state.buf_fifo_T_hot_in = _prev_buf_fifo_T_hot_in
        state.head_fifo_T_hot_in = _prev_head_fifo_T_hot_in
        state.buf_fifo_m_dot_hot = _prev_buf_fifo_m_dot_hot
        state.head_fifo_m_dot_hot = _prev_head_fifo_m_dot_hot
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000.0)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 12120.2175:
        state.initialized = _prev_init
        state.buf_fifo_T_hot_in = _prev_buf_fifo_T_hot_in
        state.head_fifo_T_hot_in = _prev_head_fifo_T_hot_in
        state.buf_fifo_m_dot_hot = _prev_buf_fifo_m_dot_hot
        state.head_fifo_m_dot_hot = _prev_head_fifo_m_dot_hot
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0
