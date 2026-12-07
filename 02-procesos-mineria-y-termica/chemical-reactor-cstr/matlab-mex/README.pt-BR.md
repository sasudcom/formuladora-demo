**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_chemical_reactor_cstr.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR
- **Arquivos:** `mex_formuladora_chemical_reactor_cstr.c`, `formuladora_chemical_reactor_cstr_matlab.m`, `formuladora_chemical_reactor_cstr.h`
- **Impressão Digital SHA-256 do Dossiê:** `480ca7524bcc7036600797c1e44af86f94f0c007872a98af0dbeb0c7f241eb68`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_chemical_reactor_cstr_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_chemical_reactor_cstr_matlab.m');
[y, q] = mex_formuladora_chemical_reactor_cstr(249.312, 64.1818, 109.429, 1.0688);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Concentração molar do reagente na entrada |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Vazão volumétrica de alimentação líquida |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Temperatura interna do líquido no reator |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Volume ativo de retenção líquida no vaso |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(saída)* | Taxa molar líquida de geração de produto |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Saída `double` (`mol/s`) | Saída 32-bit (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234067` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122813` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625752` | `0.5126258` |