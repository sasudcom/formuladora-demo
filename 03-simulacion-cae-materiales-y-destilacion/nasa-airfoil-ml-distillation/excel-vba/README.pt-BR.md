**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_nasa_airfoil_ml_distilled_excel.txt` / `formuladora_nasa_airfoil_ml_distilled.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `nasa_airfoil_ml_distilled` — Destilação de ML em Equação Fechada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Arquivos:** `formuladora_nasa_airfoil_ml_distilled_excel.txt` (Excel 365 sem macros) e `formuladora_nasa_airfoil_ml_distilled.bas` (módulo VBA `ModFrm_NasaAirfoilMlDistilled`, função `Formuladora_NasaAirfoilMlDistilled`)
- **Impressão Digital SHA-256 do Dossiê:** `fe2eba06be826bcdbda067602acc190a650fc90475390ead2584f5198ff16756`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_nasa_airfoil_ml_distilled_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_NasaAirfoilMlDistilled`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_nasa_airfoil_ml_distilled.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_nasa_airfoil_ml_distilled.bas` (módulo `ModFrm_NasaAirfoilMlDistilled`, distinto da função `Formuladora_NasaAirfoilMlDistilled` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | Excel / VBA (64-bit) (`dB`) | 32-bit (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.992097` | `121.9921` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `130.986371` | `130.9864` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `128.337103` | `128.3371` |