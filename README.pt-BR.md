**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Formuladora SASUD

Tecnologia em desenvolvimento que converte tabelas de dados experimentais, registros operacionais de planta (SCADA) ou campanhas de simulação numérica (FEM/CFD) em **equações matemáticas explícitas, dimensionalmente consistentes e prontas para execução determinística em produção**.

A partir de uma tabela de medições e das unidades físicas de cada variável, o sistema:
1. **Busca equações analíticas fechadas** com fechamento dimensional exato no Sistema Internacional ($\mathbb{Q}^7$), descartando colunas irrelevantes e estimando intervalos de confiança de 95% sobre cada parâmetro calibrado.
2. **Testa cada candidata fora da amostra** (interpolação retida e extrapolação fora da distribuição) sob estrita simetria de linhas de treinamento contra modelos clássicos de *Machine Learning* (`Gradient Boosting`, `Random Forest`, redes neurais `MLP` e regressão `Ridge`), auditando derivadas parciais simbólicas, colinearidade (`VIF`) e continuidade matemática no envelope operacional.
3. **Gera uma monografia técnica auditável (`PDF`) e módulos de código sem dependências** — ou **bloqueia preventivamente a emissão de código** quando os dados medidos não sustentam uma formulação fisicamente válida.

> **Escopo deste repositório:** vitrine pública dos pacotes reais gerados automaticamente sobre **19 estudos de caso abertos**, distinguindo explicitamente em cada linha **9 conjuntos de medições reais** (SCADA industrial e ensaios de laboratório: UCI, Kelmarsh, ZeMA, NASA RP-1218), **2 campanhas de simulação 3D por elementos finitos** (`5` formulações acopladas) e **8 benchmarks físicos/dinâmicos sintéticos de controle**. O código interno do motor de descoberta não faz parte deste repositório; aqui estão apenas os entregáveis finais produzidos em cada corrida.

![Vista prévia da monografia técnica gerada (páginas 1 e 2 — sub-rogado 3D FEM)](./assets/preview_monografia_pt_BR.png)
*Exemplo real de monografia gerada (páginas 1 e 2 do [sub-rogado 3D FEM de fundação eólica](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf)).*

---

## Por que buscar uma fórmula simbólica quando já existe Machine Learning?

Modelos de caixa-preta como `XGBoost` / `Gradient Boosting` ou redes neurais interpolam bem dentro do histórico, mas esbarram em quatro limitações práticas em engenharia de processos, controle embarcado e simulação numérica:

1. **Extrapolação física além do mínimo e máximo históricos:** Árvores de decisão são funções constantes por partes que achatam fora do domínio observado, enquanto redes neurais frequentemente divergem. Quando uma expressão compacta captura o acoplamento governante com unidades fechadas, ela preserva a escala física em regimes não vistos:
   - **Simulação 3D FEM** — [*Fundação circular eólica (`Mr_c`)*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **`6` parâmetros** atingem **$R^2 = 0.9767$** extrapolando para cargas axiais superiores ($N \ge 4400\text{ kN}$) contra **`0.8073`** do `Gradient Boosting`.
   - **SCADA real (15.039 h)** — [*Turbina a gás industrial*](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/): **`2` parâmetros** atingem **$R^2 = 0.9892$** em horizonte futuro contra **`0.9832`** do `Gradient Boosting`.
   - **Benchmarks físicos e dinâmicos** — [*Bombas centrífugas*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) (**`5` parâm.**, **$R^2 = 0.9959$** vs `0.6663`), [*trocador de calor com $\tau_d = 60\text{ s}$*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) (**`2` parâm.**, **$R^2 = 0.9916$** vs `0.4390`) e [*inércia térmica transitória*](./02-procesos-mineria-y-termica/transient-thermal-inertia/) (**`2` parâm.**, **$R^2 = 1.0000$** vs `0.2261`).
2. **Inspeção matemática direta:** A equação inteira cabe em uma linha; o engenheiro verifica o sinal de cada derivada parcial $\partial y / \partial x_i$, a incerteza de cada constante e a ausência de singularidades antes de levar o modelo à planta.
3. **Execução determinística sem dependências nem alocação dinâmica:** Implantar um runtime Python/ONNX em uma varredura de CLP de `10 ms` ou no laço interno de um solver estrutural é inviável. Cada equação validada é entregue pronta em **ISO C99 (`< 2 KB` na variante `_lean.h`, zero `malloc`, ~`25 ns` por avaliação)**, **IEC 61131-3 (`.st`)**, **`FMI 2.0` (`.fmu`)**, **`MATLAB MEX`**, **`Python`** e **`Excel LAMBDA` / `VBA`**.
4. **Honestidade sobre limites e abstenção preventiva:** Uma equação fechada não vence em todo problema, e os relatórios expõem cada compromisso sem filtros:
   - Onde poucos parâmetros cedem uma fração de ajuste em troca de transparência analítica — como na [*bancada física ZeMA*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) (`3` parâm., $R^2 = 0.9831$ vs `0.9972` do `GBM`) ou na [*destilação aeroacústica NASA*](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) ($R^2 = 0.7948$ vs `0.8650`) — ambos os números aparecem lado a lado.
   - Onde o modelo é preciso interpolando mas perde validade fora do envelope medido ([*SCADA eólico Kelmarsh*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) e [*ciclo combinado UCI 294*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/)), o parecer restringe o uso a `APENAS INTERPOLAÇÃO` e o código retém automaticamente a saída fora de faixa.
   - Onde faltam variáveis físicas governantes ([*$\mathrm{NO}_x$ em turbina a gás*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) sem temperatura de chama) ou há falha severa na escala linear sob extrapolação de corda ([*pressão acústica NASA em pascais*](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/)), o parecer é `NÃO VALIDADO` e **nenhum código executável é emitido**.

![Contraste simétrico fora da amostra em extrapolação 3D FEM](./assets/hero_extrapolacion_pt_BR.png)
*Painel diagnóstico do caso 3D FEM (`Mr_c`): paridade fora da amostra (1a), resíduos (1b), comparação simétrica de RMSE em extrapolação contra `GBM`/`RF`/`MLP`/`Ridge` (2a) e sensibilidade univariada (2b).*

---

## Organização de Cada Pacote e Transparência de Binários (OT / Cibersegurança)

Cada estudo validado mantém no primeiro nível apenas o resumo, as monografias `PDF` e o manifesto `JSON`, separando cada tecnologia em seu próprio subdiretório (com `README.md` renderizado automaticamente pelo GitHub):

```text
<caso>/
├── README.md                                  # Síntesis, contraste vs ML y panel diagnóstico inline
├── Formuladora_Monografia_<caso>_es.pdf       # Primer nivel: solo monografías PDF y expediente JSON
├── Formuladora_Monografia_<caso>_pt_BR.pdf
├── Formuladora_Monografia_<caso>_en.pdf
├── formuladora_dossier.json                   # Manifiesto auditable + vectores IEEE-754 + SHA-256
├── plc-iec61131/                              # Texto Estructurado .st (CODESYS / TwinCAT / Studio 5000)
├── c99/                                       # Cabeceras ISO C99 (*.h y *_lean.h < 2 KB)
├── fmu/                                       # Co-simulación FMI 2.0 (*.fmu con sources/ y win64)
├── matlab-mex/                                # Pasarela vectorial C-MEX (mex_*.c) y script *.m
├── python/                                    # Módulo autónomo *.py + subcarpeta nativa ctypes/
└── excel-vba/                                 # Fórmulas Excel 365 LAMBDA (; y ,) + módulo *.bas
```

> **Nota para equipes de Cibersegurança e Automação Industrial (OT):** todos os binários pré-compilados para Windows (`python/ctypes/*_ctypes.dll` e `binaries/win64/*.dll` dentro dos pacotes `fmu/*.fmu`) estão acompanhados lado a lado por seu código-fonte ISO C99 integral (`*_ctypes.c`, `c99/*.h` e `sources/fmu_model.c` dentro do `.fmu`), vinculados à mesma impressão `SHA-256` de `formuladora_dossier.json`. Em Linux (`x86_64`/`ARM64`) ou ambientes auditados, qualquer binário pode ser removido e recompilado localmente a partir do fonte `.c` com `gcc -std=c99 -O2 -shared -fPIC`.

---

## Catálogo Completo de Estudos Demonstrativos

### 1. Turbomáquinas e Geração de Energia

Turbinas a gás industriais, usinas de ciclo combinado (UCI 294), telemetria SCADA aberta do parque eólico Kelmarsh, bombas centrífugas e descarga compressível em turbinas a vapor.

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)** | `SCADA real (UCI, 15k h)` | VALIDADO | `2` | **`0.9892`** | `0.9832` | [PDF](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)** | `Planta real (UCI 294)` | APENAS INTERPOLAÇÃO (Guarda Ativa) | `5` | **`0.9248`** *(interp.)* | `0.9567` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas** | `SCADA aberto (Kelmarsh)` | APENAS INTERPOLAÇÃO (Guarda Ativa) | `3` | **`0.9741`** *(interp.)* | `0.9754` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |
| **Bombas Centrífugas Industriais — Potência Elétrica de Acionamento** | `Benchmark físico sintético` | VALIDADO | `5` | **`0.9959`** | `0.6663` | [PDF](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Turbomáquinas Térmicas — Descarga Compressível Elíptica com Estrangulamento (Lei de Stodola)** | `Benchmark físico sintético` | CORRELAÇÃO TENDENCIAL | `5` | **`0.9999`** | `0.6976` | [PDF](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |

---

### 2. Processos Industriais, Mineração e Sistemas Térmicos

Bancada óleo-hidráulica física ZeMA, emissões de CO em turbina a gás, concentradoras minerais, trocadores com tempo morto, reatores CSTR, motores elétricos e inércia térmica transitória.

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica** | `Bancada física real (ZeMA)` | VALIDADO | `3` | **`0.9831`** | `0.9972` | [PDF](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão** | `SCADA real (UCI, 15k h)` | CORRELAÇÃO TENDENCIAL | `2` | **`0.5565`** | `0.4275` | [PDF](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |
| **Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)** | `Benchmark físico sintético` | VALIDADO | `2` | **`0.9996`** | `0.9983` | [PDF](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Processos Térmicos — Trocador de Calor com Tempo Morto em Tubulação (τ_d = 60 s)** | `Benchmark dinâmico sintético` | VALIDADO | `2` | **`0.9916`** | `0.4390` | [PDF](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR** | `Benchmark físico sintético` | VALIDADO | `3` | **`0.9999`** | `0.9957` | [PDF](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Máquinas Elétricas — Temperatura Estacionária de Enrolamentos sob Convecção Forçada** | `Benchmark físico sintético` | VALIDADO | `5` | **`0.9995`** | `0.8980` | [PDF](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica** | `Benchmark dinâmico sintético` | VALIDADO | `2` | **`1.0000`** | `0.2261` | [PDF](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |

---

### 3. Simulação CAE 3D, Materiais, Hidráulica de Tubulações e Destilação de Modelos

Sub-rogados analíticos de elementos finitos 3D (individuais e acoplados de 4 saídas), destilação de um GBDT treinado sobre ensaios aeroacústicos NASA RP-1218 para equação fechada C99, perda de carga em tubulações e caracterização experimental de concretos (UCI 165).

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular** | `Simulação 3D FEM (6.224 casos)` | VALIDADO | `6` | **`0.9767`** | `0.8073` | [PDF](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **Simulação CAE / Elementos Finitos — Sub-rogado Multissaída Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)** | `Simulação 3D FEM (6.224 casos)` | VALIDADO | `4 eq.` | **`0.972–0.988`** | `0.807` | [Explorar](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |
| **Destilação de ML em Equação Fechada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | `Túnel de vento NASA + GBDT` | CORRELAÇÃO TENDENCIAL | `4` | **`0.7948`** | `0.8650` | [PDF](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Tubulações Industriais — Perda de Carga em Linhas de Processo** | `Benchmark físico sintético` | VALIDADO | `5` | **`0.9999`** | `0.1639` | [PDF](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)** | `Ensaios de laboratório (UCI 165)` | CORRELAÇÃO TENDENCIAL | `5` | **`0.4975`** | `0.5513` | [PDF](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/) |

---

### 4. Comporta de Segurança e Integridade Científica (Abstenção Preventiva)

Estudos reais nos quais as variáveis medidas não fecham os graus de liberdade físicos governantes ou falham sob extrapolação severa fora da amostra: entrega-se o diagnóstico completo em PDF e bloqueia-se toda emissão de código executável.

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de NOx na Exaustão** | `SCADA real (UCI, 15k h)` | NÃO VALIDADO — Código Bloqueado | `2` | **`-0.2570`** | `-0.2822` | [PDF](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_pt_BR.pdf) · [Pasta](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **Aeroacústica NASA RP-1218 — Pressão Acústica RMS em Pascais (Extrapolação para Corda c = 0.3048 m)** | `Túnel de vento (NASA RP-1218)` | NÃO VALIDADO — Código Bloqueado | `5` | **`-0.6519`** | `0.6963` | [PDF](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_pt_BR.pdf) · [Pasta](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |
