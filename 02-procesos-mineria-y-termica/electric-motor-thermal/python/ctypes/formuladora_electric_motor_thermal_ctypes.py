"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Envoltura Python ctypes de alto rendimiento: formuladora_electric_motor_thermal_ctypes.py
Caso: electric_motor_thermal | SHA-256 Expediente: 1cb9719fc86883cdbe0ae4a69a69df39e347677e7accbd2b68d79b6f58f9d6e0
"""
from __future__ import annotations
import ctypes
from pathlib import Path
import sys

DOSSIER_SHA256 = '1cb9719fc86883cdbe0ae4a69a69df39e347677e7accbd2b68d79b6f58f9d6e0'

def load_native_lib(lib_path: str | Path | None = None) -> ctypes.CDLL:
    if lib_path is None:
        ext = '.dll' if sys.platform.startswith('win') else ('.dylib' if sys.platform == 'darwin' else '.so')
        lib_path = Path(__file__).resolve().parent / f'formuladora_electric_motor_thermal_ctypes{ext}'
    p = Path(lib_path)
    if not p.is_file():
        raise FileNotFoundError(f'Libreria nativa ctypes no encontrada en {p}. Compile formuladora_electric_motor_thermal_ctypes.c con gcc/clang/cl.')
    lib = ctypes.CDLL(str(p))
    lib.formuladora_electric_motor_thermal_eval_batch.argtypes = [ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_electric_motor_thermal_eval_batch.restype = None
    lib.formuladora_electric_motor_thermal_eval_c.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.c_double, ctypes.POINTER(ctypes.c_int)]
    lib.formuladora_electric_motor_thermal_eval_c.restype = ctypes.c_double
    return lib

def eval_scalar(lib: ctypes.CDLL, in_G_base: float, in_G_forced: float, in_I: float, in_P_other: float, in_R_amb: float, in_T_amb: float, in_alpha_R: float, in_v_air: float, in_v_rated: float) -> tuple[float, int]:
    q = ctypes.c_int(0)
    y = float(lib.formuladora_electric_motor_thermal_eval_c(float(in_G_base), float(in_G_forced), float(in_I), float(in_P_other), float(in_R_amb), float(in_T_amb), float(in_alpha_R), float(in_v_air), float(in_v_rated), ctypes.byref(q)))
    return y, int(q.value)

def eval_batch(lib: ctypes.CDLL, in_G_base, in_G_forced, in_I, in_P_other, in_R_amb, in_T_amb, in_alpha_R, in_v_air, in_v_rated) -> tuple[list[float], list[int]]:
    cols = [list(c) for c in (in_G_base, in_G_forced, in_I, in_P_other, in_R_amb, in_T_amb, in_alpha_R, in_v_air, in_v_rated)]
    n = len(cols[0])
    if any(len(c) != n for c in cols):
        raise ValueError(f'Todas las columnas en eval_batch deben tener igual longitud; recibido: {[len(c) for c in cols]}')
    if n == 0:
        return [], []
    arr_t = ctypes.c_double * n
    y_buf = (ctypes.c_double * n)()
    q_buf = (ctypes.c_int * n)()
    lib.formuladora_electric_motor_thermal_eval_batch(n, arr_t(*cols[0]), arr_t(*cols[1]), arr_t(*cols[2]), arr_t(*cols[3]), arr_t(*cols[4]), arr_t(*cols[5]), arr_t(*cols[6]), arr_t(*cols[7]), arr_t(*cols[8]), y_buf, q_buf)
    return [float(y_buf[i]) for i in range(n)], [int(q_buf[i]) for i in range(n)]
