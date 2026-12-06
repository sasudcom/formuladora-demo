"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Envoltura Python ctypes de alto rendimiento: formuladora_mining_slurry_tms_ctypes.py
Caso: mining_slurry_tms | SHA-256 Expediente: 3734a8a38924f0383e94d95208882167b9ce6e1116245999f87e60cb0499155f
"""
from __future__ import annotations
import ctypes
from pathlib import Path
import sys

DOSSIER_SHA256 = '3734a8a38924f0383e94d95208882167b9ce6e1116245999f87e60cb0499155f'

def load_native_lib(lib_path: str | Path | None = None) -> ctypes.CDLL:
    if lib_path is None:
        ext = '.dll' if sys.platform.startswith('win') else ('.dylib' if sys.platform == 'darwin' else '.so')
        lib_path = Path(__file__).resolve().parent / f'formuladora_mining_slurry_tms_ctypes{ext}'
    p = Path(lib_path)
    if not p.is_file():
        raise FileNotFoundError(f'Libreria nativa ctypes no encontrada en {p}. Compile formuladora_mining_slurry_tms_ctypes.c con gcc/clang/cl.')
    lib = ctypes.CDLL(str(p))
    lib.formuladora_mining_slurry_tms_eval_batch.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_mining_slurry_tms_eval_batch.restype = None
    lib.formuladora_mining_slurry_tms_eval_c.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_mining_slurry_tms_eval_c.restype = ctypes.c_double
    return lib

def eval_scalar(lib: ctypes.CDLL, in_Q_pulp: float, in_dP_exc: float, in_dP_fric: float) -> tuple[float, int]:
    q = ctypes.c_int(0)
    y = float(lib.formuladora_mining_slurry_tms_eval_c(float(in_Q_pulp), float(in_dP_exc), float(in_dP_fric), ctypes.byref(q)))
    return y, int(q.value)

def eval_batch(lib: ctypes.CDLL, in_Q_pulp, in_dP_exc, in_dP_fric) -> tuple[list[float], list[int]]:
    cols = [list(c) for c in (in_Q_pulp, in_dP_exc, in_dP_fric)]
    n = len(cols[0])
    if any(len(c) != n for c in cols):
        raise ValueError(f'Todas las columnas en eval_batch deben tener igual longitud; recibido: {[len(c) for c in cols]}')
    if n == 0:
        return [], []
    arr_t = ctypes.c_double * n
    y_buf = (ctypes.c_double * n)()
    q_buf = (ctypes.c_int * n)()
    lib.formuladora_mining_slurry_tms_eval_batch(n, arr_t(*cols[0]), arr_t(*cols[1]), arr_t(*cols[2]), y_buf, q_buf)
    return [float(y_buf[i]) for i in range(n)], [int(q_buf[i]) for i in range(n)]
