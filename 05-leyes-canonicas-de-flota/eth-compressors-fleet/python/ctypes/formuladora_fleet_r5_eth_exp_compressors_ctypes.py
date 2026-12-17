"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
Envoltura Python ctypes de alto rendimiento: formuladora_fleet_r5_eth_exp_compressors_ctypes.py
Caso: r5_eth_exp_compressors | SHA-256 Expediente Flota: d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258
"""
from __future__ import annotations
import ctypes
from pathlib import Path
import sys
from typing import Sequence

DOSSIER_SHA256 = 'd90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258'
ASSET_PARAM_DEFAULTS_SI = {'c_cl': 0.03384376721618049}


def load_native_lib(lib_path: str | Path | None = None) -> ctypes.CDLL:
    if lib_path is None:
        ext = '.dll' if sys.platform.startswith('win') else ('.dylib' if sys.platform == 'darwin' else '.so')
        lib_path = Path(__file__).resolve().parent / f'formuladora_fleet_r5_eth_exp_compressors_ctypes{ext}'
    p = Path(lib_path)
    if not p.is_file():
        raise FileNotFoundError(f'Libreria nativa ctypes no encontrada en {p}. Compile formuladora_fleet_r5_eth_exp_compressors_ctypes.c con gcc/clang/cl.')
    lib = ctypes.CDLL(str(p))
    lib.formuladora_fleet_r5_eth_exp_compressors_eval_c.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_fleet_r5_eth_exp_compressors_eval_c.restype = ctypes.c_double
    lib.formuladora_fleet_r5_eth_exp_compressors_eval_batch.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int), ctypes.POINTER(ctypes.c_double)]
    lib.formuladora_fleet_r5_eth_exp_compressors_eval_batch.restype = None
    return lib


def eval_scalar(lib: ctypes.CDLL, in_p_suc: float, in_p_dis: float, in_T_suc: float, kappa_c_cl: float = 0.03384376721618049) -> tuple[float, int]:
    q = ctypes.c_int(0)
    y = float(lib.formuladora_fleet_r5_eth_exp_compressors_eval_c(float(in_p_suc), float(in_p_dis), float(in_T_suc), float(kappa_c_cl), ctypes.byref(q)))
    return y, int(q.value)


def _broadcast_col(val: float | Sequence[float], n: int, name: str) -> list[float]:
    if isinstance(val, (int, float)):
        return [float(val)] * n
    seq = [float(v) for v in val]
    if len(seq) == 1:
        return seq * n
    if len(seq) != n:
        raise ValueError(f'Longitud incompatible para {name}: esperado {n} o 1, recibido {len(seq)}')
    return seq


def eval_batch(lib: ctypes.CDLL, in_p_suc, in_p_dis, in_T_suc, kappa_c_cl: float | list[float] | tuple[float, ...] = 0.03384376721618049, y_meas_plant: Sequence[float] | None = None) -> tuple[list[float], list[int], list[float]]:
    in_cols = [[float(v) for v in c] for c in (in_p_suc, in_p_dis, in_T_suc)]
    n = len(in_cols[0])
    if any(len(c) != n for c in in_cols):
        raise ValueError(f'Todas las entradas en eval_batch deben tener igual longitud; recibido: {[len(c) for c in in_cols]}')
    if n == 0:
        return [], [], []
    kp_c_cl_col = _broadcast_col(kappa_c_cl, n, 'kappa_c_cl')
    arr_t = ctypes.c_double * n
    ym_ptr = None
    if y_meas_plant is not None:
        ym_list = [float('nan') if v is None else float(v) for v in y_meas_plant]
        if len(ym_list) != n:
            raise ValueError(f'y_meas_plant debe tener longitud {n}; recibido {len(ym_list)}')
        ym_buf = arr_t(*ym_list)
        ym_ptr = ym_buf
    y_buf = (ctypes.c_double * n)()
    q_buf = (ctypes.c_int * n)()
    sh_buf = (ctypes.c_double * n)()
    lib.formuladora_fleet_r5_eth_exp_compressors_eval_batch(n, arr_t(*in_cols[0]), arr_t(*in_cols[1]), arr_t(*in_cols[2]), arr_t(*kp_c_cl_col), ym_ptr, y_buf, q_buf, sh_buf)
    return [float(y_buf[i]) for i in range(n)], [int(q_buf[i]) for i in range(n)], [float(sh_buf[i]) for i in range(n)]
