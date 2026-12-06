**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_concrete_strength_uci165_excel.txt` / `formuladora_concrete_strength_uci165.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `concrete_strength_uci165` — Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)
- **Arquivos:** `formuladora_concrete_strength_uci165_excel.txt` (Excel 365 sem macros) e `formuladora_concrete_strength_uci165.bas` (módulo VBA `ModFrm_ConcreteStrengthUci165`, função `Formuladora_ConcreteStrengthUci165`)
- **Impressão Digital SHA-256 do Dossiê:** `fcc860b1bd638c4b32d957db0d05580d706b2a990dee7a9d18a39915d05c816e`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_concrete_strength_uci165_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_ConcreteStrengthUci165`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_concrete_strength_uci165.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_concrete_strength_uci165.bas` (módulo `ModFrm_ConcreteStrengthUci165`, distinto da função `Formuladora_ConcreteStrengthUci165` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Excel / VBA (64-bit) (`MPa`) | 32-bit (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727525` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604846` | `37.36049` |