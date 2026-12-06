"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Multi-Salida Unificado: formuladora_fem_wind_foundation_multi.py
SHA-256 Combinado: eb49ab6228439157e48643ce3d9034edf2895baf37af8f48f4463af916e40afa
"""
from __future__ import annotations
import importlib.util
from pathlib import Path
import sys

COMBINED_SHA256 = 'eb49ab6228439157e48643ce3d9034edf2895baf37af8f48f4463af916e40afa'
TARGETS = ['Mr_c', 'Mr_t', 'Mt_c', 'Mt_t']

def _load_sub(rel_path: str, name: str):
    p = Path(__file__).resolve().parent / rel_path
    spec = importlib.util.spec_from_file_location(name, str(p))
    assert spec is not None and spec.loader is not None
    mod = importlib.util.module_from_spec(spec)
    sys.modules[name] = mod
    spec.loader.exec_module(mod)
    return mod

_SUBMODULES = {
    'Mr_c': _load_sub('mr_c/formuladora_fem_wind_foundation_mr_c.py', '_fm_sub_mr_c'),
    'Mr_t': _load_sub('mr_t/formuladora_fem_wind_foundation_mr_t.py', '_fm_sub_mr_t'),
    'Mt_c': _load_sub('mt_c/formuladora_fem_wind_foundation_mt_c.py', '_fm_sub_mt_c'),
    'Mt_t': _load_sub('mt_t/formuladora_fem_wind_foundation_mt_t.py', '_fm_sub_mt_t'),
}

_STATES = {
}

def reset_states() -> None:
    for _k in list(_STATES.keys()):
        _STATES[_k] = _SUBMODULES[_k].init_state()

def evaluate_all(in_Dbot: float, in_Esoil: float, in_H1: float, in_N: float, in_ecc: float, in_H2: float, in_gammaG: float, *, dt_scan_s: float = 1.0, reset: bool = False) -> dict[str, tuple[float, int]]:
    out: dict[str, tuple[float, int]] = {}
    out['Mr_c'] = _SUBMODULES['Mr_c'].evaluate(in_Dbot=in_Dbot, in_Esoil=in_Esoil, in_H1=in_H1, in_N=in_N, in_ecc=in_ecc)
    out['Mr_t'] = _SUBMODULES['Mr_t'].evaluate(in_Dbot=in_Dbot, in_Esoil=in_Esoil, in_H1=in_H1, in_H2=in_H2, in_N=in_N, in_ecc=in_ecc, in_gammaG=in_gammaG)
    out['Mt_c'] = _SUBMODULES['Mt_c'].evaluate(in_Dbot=in_Dbot, in_H1=in_H1, in_H2=in_H2, in_N=in_N, in_ecc=in_ecc)
    out['Mt_t'] = _SUBMODULES['Mt_t'].evaluate(in_Dbot=in_Dbot, in_H1=in_H1, in_H2=in_H2, in_N=in_N, in_ecc=in_ecc)
    return out
