**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_kelmarsh_wind_scada.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Arquivos:** `mex_formuladora_kelmarsh_wind_scada.c`, `formuladora_kelmarsh_wind_scada_matlab.m`, `formuladora_kelmarsh_wind_scada.h`
- **Impressão Digital SHA-256 do Dossiê:** `bf9690737b95c2c60a21fc0ca7340a96ae9c662f7f949e0c9c71c789bf112b58`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_kelmarsh_wind_scada_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_kelmarsh_wind_scada_matlab.m');
[y, q] = mex_formuladora_kelmarsh_wind_scada(15.04, 6.06016);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | Temperatura do ar ambiente externo na nacele |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Velocidade horizontal do vento no anemômetro da nacele |
| **`out_P_act`** | `P_act` | `kW` | *(saída)* | Potência elétrica ativa nos terminais do aerogerador |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Saída `double` (`kW`) | Saída 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |