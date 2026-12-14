**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_fem_wind_foundation_mrc.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mrc` — Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular
- **Arquivos:** `mex_formuladora_fem_wind_foundation_mrc.c`, `formuladora_fem_wind_foundation_mrc_matlab.m`, `formuladora_fem_wind_foundation_mrc.h`
- **Impressão Digital SHA-256 do Dossiê:** `7f3142f84da2f63961e396dcfbe84bf07b653232aef146d1d41f5553cc7c31f9`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_fem_wind_foundation_mrc_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_fem_wind_foundation_mrc_matlab.m');
[y, q] = mex_formuladora_fem_wind_foundation_mrc(20, 30000, 75, 1.6, 2000, 18);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diâmetro inferior da sapata circular |
| `in_Econc` | `Econc` | `MPa` | `[29930, 37070]` | Módulo de elasticidade do concreto armado |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Módulo de elasticidade do solo de fundação |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espessura da borda perimetral da sapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical da torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidade da carga de tombamento (M/N) |
| **`out_Mr_c`** | `Mr_c` | `MN*m/m` | *(saída)* | Momento fletor radial máximo por unidade de largura (face comprimida) |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Saída `double` (`MN*m/m`) | Saída 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.0872119373` | `0.08721194` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.68454711` | `1.684547` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.77415425` | `2.774154` |