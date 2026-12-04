"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Envoltura Python ctypes de alto rendimiento: formuladora_gas_turbine_co_kinetics_ctypes.py
Caso: gas_turbine_co_kinetics | SHA-256 Expediente: e3bba800bc417b3a8f48bcbba6b174a2aca1139cbe78c424004efece70a5bfbc
"""
from __future__ import annotations
import ctypes
from pathlib import Path
import sys

DOSSIER_SHA256 = 'e3bba800bc417b3a8f48bcbba6b174a2aca1139cbe78c424004efece70a5bfbc'

def load_native_lib(lib_path: str | Path | None = None) -> ctypes.CDLL:
    if lib_path is None:
        ext = '.dll' if sys.platform.startswith('win') else ('.dylib' if sys.platform == 'darwin' else '.so')
        lib_path = Path(__file__).resolve().parent / f'formuladora_gas_turbine_co_kinetics_ctypes{ext}'
    p = Path(lib_path)
    if not p.is_file():
        raise FileNotFoundError(f'Libreria nativa ctypes no encontrada en {p}. Compile formuladora_gas_turbine_co_kinetics_ctypes.c con gcc/clang/cl.')
    lib = ctypes.CDLL(str(p))
    lib.formuladora_gas_turbine_co_kinetics_eval_batch.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_gas_turbine_co_kinetics_eval_batch.restype = None
    lib.formuladora_gas_turbine_co_kinetics_eval_c.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_gas_turbine_co_kinetics_eval_c.restype = ctypes.c_double
    return lib

def eval_scalar(lib: ctypes.CDLL, in_AP: float, in_AT: float, in_TAT: float, in_TEY: float, in_TIT: float) -> tuple[float, int]:
    q = ctypes.c_int(0)
    y = float(lib.formuladora_gas_turbine_co_kinetics_eval_c(float(in_AP), float(in_AT), float(in_TAT), float(in_TEY), float(in_TIT), ctypes.byref(q)))
    return y, int(q.value)

def eval_batch(lib: ctypes.CDLL, in_AP, in_AT, in_TAT, in_TEY, in_TIT) -> tuple[list[float], list[int]]:
    cols = [list(c) for c in (in_AP, in_AT, in_TAT, in_TEY, in_TIT)]
    n = len(cols[0])
    if any(len(c) != n for c in cols):
        raise ValueError(f'Todas las columnas en eval_batch deben tener igual longitud; recibido: {[len(c) for c in cols]}')
    if n == 0:
        return [], []
    arr_t = ctypes.c_double * n
    y_buf = (ctypes.c_double * n)()
    q_buf = (ctypes.c_int * n)()
    lib.formuladora_gas_turbine_co_kinetics_eval_batch(n, arr_t(*cols[0]), arr_t(*cols[1]), arr_t(*cols[2]), arr_t(*cols[3]), arr_t(*cols[4]), y_buf, q_buf)
    return [float(y_buf[i]) for i in range(n)], [int(q_buf[i]) for i in range(n)]
