"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
Envoltura Python ctypes de alto rendimiento: formuladora_fleet_r4_penmanshiel_full_ctypes.py
Caso: r4_penmanshiel_full | SHA-256 Expediente Flota: 9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e
"""
from __future__ import annotations
import ctypes
from pathlib import Path
import sys
from typing import Sequence

DOSSIER_SHA256 = '9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e'
ASSET_PARAM_DEFAULTS_SI = {'c_2': -0.48176929072114}


def load_native_lib(lib_path: str | Path | None = None) -> ctypes.CDLL:
    if lib_path is None:
        ext = '.dll' if sys.platform.startswith('win') else ('.dylib' if sys.platform == 'darwin' else '.so')
        lib_path = Path(__file__).resolve().parent / f'formuladora_fleet_r4_penmanshiel_full_ctypes{ext}'
    p = Path(lib_path)
    if not p.is_file():
        raise FileNotFoundError(f'Libreria nativa ctypes no encontrada en {p}. Compile formuladora_fleet_r4_penmanshiel_full_ctypes.c con gcc/clang/cl.')
    lib = ctypes.CDLL(str(p))
    lib.formuladora_fleet_r4_penmanshiel_full_eval_c.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_fleet_r4_penmanshiel_full_eval_c.restype = ctypes.c_double
    lib.formuladora_fleet_r4_penmanshiel_full_eval_batch.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int), ctypes.POINTER(ctypes.c_double)]
    lib.formuladora_fleet_r4_penmanshiel_full_eval_batch.restype = None
    return lib


def eval_scalar(lib: ctypes.CDLL, in_v_wind: float, in_T_amb: float, kappa_c_2: float = -0.48176929072114) -> tuple[float, int]:
    q = ctypes.c_int(0)
    y = float(lib.formuladora_fleet_r4_penmanshiel_full_eval_c(float(in_v_wind), float(in_T_amb), float(kappa_c_2), ctypes.byref(q)))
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


def eval_batch(lib: ctypes.CDLL, in_v_wind, in_T_amb, kappa_c_2: float | list[float] | tuple[float, ...] = -0.48176929072114, y_meas_plant: Sequence[float] | None = None) -> tuple[list[float], list[int], list[float]]:
    in_cols = [[float(v) for v in c] for c in (in_v_wind, in_T_amb)]
    n = len(in_cols[0])
    if any(len(c) != n for c in in_cols):
        raise ValueError(f'Todas las entradas en eval_batch deben tener igual longitud; recibido: {[len(c) for c in in_cols]}')
    if n == 0:
        return [], [], []
    kp_c_2_col = _broadcast_col(kappa_c_2, n, 'kappa_c_2')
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
    lib.formuladora_fleet_r4_penmanshiel_full_eval_batch(n, arr_t(*in_cols[0]), arr_t(*in_cols[1]), arr_t(*kp_c_2_col), ym_ptr, y_buf, q_buf, sh_buf)
    return [float(y_buf[i]) for i in range(n)], [int(q_buf[i]) for i in range(n)], [float(sh_buf[i]) for i in range(n)]
