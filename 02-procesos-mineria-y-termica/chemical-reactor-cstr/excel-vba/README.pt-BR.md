**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_chemical_reactor_cstr_excel.txt` / `formuladora_chemical_reactor_cstr.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR
- **Arquivos:** `formuladora_chemical_reactor_cstr_excel.txt` (Excel 365 sem macros) e `formuladora_chemical_reactor_cstr.bas` (módulo VBA `ModFrm_ChemicalReactorCstr`, função `Formuladora_ChemicalReactorCstr`)
- **Impressão Digital SHA-256 do Dossiê:** `fd001d852146d408f2fa77eac223d7e2afa6e080b656d47239f830357354e9ff`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_chemical_reactor_cstr_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_ChemicalReactorCstr`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_chemical_reactor_cstr.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_chemical_reactor_cstr.bas` (módulo `ModFrm_ChemicalReactorCstr`, distinto da função `Formuladora_ChemicalReactorCstr` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Excel / VBA (64-bit) (`mol/s`) | 32-bit (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234068` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122798` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625737` | `0.5126257` |