**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_nasa_airfoil_ml_distilled.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `nasa_airfoil_ml_distilled` — Destilação de ML em Equação Fechada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Arquivos:** `mex_formuladora_nasa_airfoil_ml_distilled.c`, `formuladora_nasa_airfoil_ml_distilled_matlab.m`, `formuladora_nasa_airfoil_ml_distilled.h`
- **Impressão Digital SHA-256 do Dossiê:** `5c512f234511052026d628685d703ecd9479834b664d2df956aca5fe3babf976`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_nasa_airfoil_ml_distilled_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_nasa_airfoil_ml_distilled_matlab.m');
[y, q] = mex_formuladora_nasa_airfoil_ml_distilled(71.3, 4, 0.2286, 0.00400603, 500);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_U_inf` | `U_inf` | `m/s` | `[31.304, 71.696]` | Velocidad de corriente libre de aire |
| `in_alpha` | `alpha` | `deg` | `[-0.222, 22.422]` | Ángulo de ataque del perfil aerodinámico |
| `in_c` | `c` | `m` | `[0.023368, 0.230632]` | Longitud de cuerda del perfil NACA 0012 |
| `in_delta_star` | `delta_star` | `m` | `[0.000200341, 0.0589914]` | Espesor de desplazamiento de capa límite (succión) |
| `in_f` | `f` | `Hz` | `[100, 20198]` | Frecuencia central acústica de tercio de octava |
| **`out_SSPL`** | `SSPL` | `dB` | *(saída)* | Nivel escalado de presión sonora (SPL) |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | Saída `double` (`dB`) | Saída 32-bit (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.614797` | `121.6148` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `131.024885` | `131.0249` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `127.574563` | `127.5746` |