"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Envoltura Python ctypes de alto rendimiento: formuladora_centrifugal_pump_power_ctypes.py
Caso: centrifugal_pump_power | SHA-256 Expediente: a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa
"""
from __future__ import annotations
import ctypes
from pathlib import Path
import sys

DOSSIER_SHA256 = 'a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa'

def load_native_lib(lib_path: str | Path | None = None) -> ctypes.CDLL:
    if lib_path is None:
        ext = '.dll' if sys.platform.startswith('win') else ('.dylib' if sys.platform == 'darwin' else '.so')
        lib_path = Path(__file__).resolve().parent / f'formuladora_centrifugal_pump_power_ctypes{ext}'
    p = Path(lib_path)
    if not p.is_file():
        raise FileNotFoundError(f'Libreria nativa ctypes no encontrada en {p}. Compile formuladora_centrifugal_pump_power_ctypes.c con gcc/clang/cl.')
    lib = ctypes.CDLL(str(p))
    lib.formuladora_centrifugal_pump_power_eval_batch.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_centrifugal_pump_power_eval_batch.restype = None
    lib.formuladora_centrifugal_pump_power_eval_c.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_centrifugal_pump_power_eval_c.restype = ctypes.c_double
    return lib

def eval_scalar(lib: ctypes.CDLL, in_D: float, in_Q: float, in_delta_p: float, in_mu: float, in_n: float, in_rho: float) -> tuple[float, int]:
    q = ctypes.c_int(0)
    y = float(lib.formuladora_centrifugal_pump_power_eval_c(float(in_D), float(in_Q), float(in_delta_p), float(in_mu), float(in_n), float(in_rho), ctypes.byref(q)))
    return y, int(q.value)

def eval_batch(lib: ctypes.CDLL, in_D, in_Q, in_delta_p, in_mu, in_n, in_rho) -> tuple[list[float], list[int]]:
    cols = [list(c) for c in (in_D, in_Q, in_delta_p, in_mu, in_n, in_rho)]
    n = len(cols[0])
    if any(len(c) != n for c in cols):
        raise ValueError(f'Todas las columnas en eval_batch deben tener igual longitud; recibido: {[len(c) for c in cols]}')
    if n == 0:
        return [], []
    arr_t = ctypes.c_double * n
    y_buf = (ctypes.c_double * n)()
    q_buf = (ctypes.c_int * n)()
    lib.formuladora_centrifugal_pump_power_eval_batch(n, arr_t(*cols[0]), arr_t(*cols[1]), arr_t(*cols[2]), arr_t(*cols[3]), arr_t(*cols[4]), arr_t(*cols[5]), y_buf, q_buf)
    return [float(y_buf[i]) for i in range(n)], [int(q_buf[i]) for i in range(n)]
