"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Envoltura Python ctypes de alto rendimiento: formuladora_heat_exchanger_deadtime_ctypes.py
Caso: heat_exchanger_deadtime | SHA-256 Expediente: ec67aa6ccae437cc0ca85a7f3ab67e15fa41bef8365648a715338e2ac88bd07c
"""
from __future__ import annotations
import ctypes
from pathlib import Path
import sys

DOSSIER_SHA256 = 'ec67aa6ccae437cc0ca85a7f3ab67e15fa41bef8365648a715338e2ac88bd07c'

def load_native_lib(lib_path: str | Path | None = None) -> ctypes.CDLL:
    if lib_path is None:
        ext = '.dll' if sys.platform.startswith('win') else ('.dylib' if sys.platform == 'darwin' else '.so')
        lib_path = Path(__file__).resolve().parent / f'formuladora_heat_exchanger_deadtime_ctypes{ext}'
    p = Path(lib_path)
    if not p.is_file():
        raise FileNotFoundError(f'Libreria nativa ctypes no encontrada en {p}. Compile formuladora_heat_exchanger_deadtime_ctypes.c con gcc/clang/cl.')
    lib = ctypes.CDLL(str(p))
    lib.formuladora_heat_exchanger_deadtime_eval_batch.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_heat_exchanger_deadtime_eval_batch.restype = None
    return lib

def eval_batch(lib: ctypes.CDLL, in_T_cold_in, in_T_hot_in, in_m_dot_cold, in_m_dot_hot) -> tuple[list[float], list[int]]:
    cols = [list(c) for c in (in_T_cold_in, in_T_hot_in, in_m_dot_cold, in_m_dot_hot)]
    n = len(cols[0])
    if any(len(c) != n for c in cols):
        raise ValueError(f'Todas las columnas en eval_batch deben tener igual longitud; recibido: {[len(c) for c in cols]}')
    if n == 0:
        return [], []
    arr_t = ctypes.c_double * n
    y_buf = (ctypes.c_double * n)()
    q_buf = (ctypes.c_int * n)()
    lib.formuladora_heat_exchanger_deadtime_eval_batch(n, arr_t(*cols[0]), arr_t(*cols[1]), arr_t(*cols[2]), arr_t(*cols[3]), y_buf, q_buf)
    return [float(y_buf[i]) for i in range(n)], [int(q_buf[i]) for i in range(n)]
