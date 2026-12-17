**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Formuladora SASUD

A **Formuladora** é um motor de engenharia físico-matemática desenvolvido pela **SASUD (Sistemas Avançados de Sudameira)** que converte dados experimentais, registros operacionais de planta (SCADA) ou campanhas de simulação numérica (FEM/CFD) em **leis matemáticas fechadas, dimensionalmente consistentes e prontas para execução determinística em produção** — tanto para **equipamentos individuais e sub-rogados CAE** quanto para **frotas inteiras de ativos industriais**.

A partir de tabelas de medições e das unidades físicas de cada variável, a Formuladora:
1. **Encontra equações analíticas explícitas** com fechamento dimensional exato no Sistema Internacional ($\mathbb{Q}^7$), descartando sinais irrelevantes e quantificando a incerteza (IC 95 %) de cada constante física.
2. **Modela frotas inteiras com uma única lei canônica:** quando uma operação mantém dezenas de máquinas da mesma família (compressores, bombas de calor, usinas solares, aerogeradores), em vez de produzir equações diferentes e incompatíveis por unidade, a Formuladora separa **constantes universais da classe** (congeladas para toda a frota) de **um conjunto mínimo de parâmetros físicos específicos por equipamento** (volume morto, fator de compressão, eficiência aerodinâmica ou resistência térmica) calibráveis rapidamente em unidades novas, permitindo comparar saúde e degradação entre máquinas em uma base física comum.
3. **Audita cada equação estritamente fora da amostra** (interpolação, extrapolação e unidades novas nunca vistas no treinamento) sob simetria exata contra modelos clássicos de *Machine Learning* (`Gradient Boosting`, `Random Forest`, redes neurais `MLP` e regressão `Ridge`), verificando derivadas parciais simbólicas, colinearidade (`VIF`) e continuidade no envelope operacional.
4. **Entrega um memorial de cálculo auditável (`PDF` trilíngue) e código-fonte determinístico sem dependências** — ou **bloqueia preventivamente toda emissão de código** quando as medições disponíveis não sustentam uma lei fisicamente válida.

> **Escopo deste repositório:** vitrine pública dos pacotes reais gerados automaticamente sobre **23 estudos de caso abertos**: **19 casos individuais e sub-rogados 3D FEM acoplados** + **4 frotas completas de hardware real medido em campo ou laboratório** (totalizando **13 conjuntos de medições reais**, **2 campanhas de simulação 3D por elementos finitos** com `5` formulações acopladas e **8 benchmarks físicos/dinâmicos sintéticos de controle**). Aqui constam apenas os entregáveis produzidos; o motor interno e a camada de integração de serviço não fazem parte deste repositório.

![Vista prévia da monografia técnica gerada (páginas 1 e 2 — sub-rogado 3D FEM)](./assets/preview_monografia_pt_BR.png)
*Exemplo real de monografia gerada (páginas 1 e 2 do [sub-rogado 3D FEM de fundação eólica](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf)).*

---

## Por que uma fórmula física explícita quando já existe Machine Learning?

Modelos de caixa-preta como `Gradient Boosting` ou redes neurais interpolam bem dentro do histórico, mas esbarram em quatro limitações práticas em engenharia industrial, controle embarcado e simulação numérica:

1. **Extrapolação física além do histórico observado:** Árvores de decisão são funções constantes por partes que achatam fora do domínio visto e redes neurais frequentemente divergem. Quando uma equação compacta captura o acoplamento governante com unidades fechadas, ela preserva a escala física em regimes inéditos:
   - **Simulação 3D FEM** — [*Fundação circular eólica (`Mr_c`)*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **`4` parâmetros** atingem **$R^2 = 0.9251$** extrapolando para cargas axiais superiores ($N \ge 4400\text{ kN}$) contra **`0.8073`** do `Gradient Boosting`.
   - **SCADA real (15.039 h)** — [*Turbina a gás industrial*](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/): **`4` parâmetros** atingem **$R^2 = 0.9936$** em horizonte futuro contra **`0.9832`** do `Gradient Boosting`.
   - **Benchmarks físicos e dinâmicos** — [*Bombas centrífugas*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) (**`6` parâm.**, **$R^2 = 0.9988$** vs `0.6663`), [*trocador de calor com $\tau_d = 60\text{ s}$*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) (**`2` parâm.**, **$R^2 = 0.9916$** vs `0.4390`) e [*inércia térmica transitória*](./02-procesos-mineria-y-termica/transient-thermal-inertia/) (**`2` parâm.**, **$R^2 = 1.0000$** vs `0.2261`).
2. **Inspeção matemática direta:** A equação inteira cabe em uma linha; o engenheiro verifica o sinal de cada derivada parcial $\partial y / \partial x_i$, os intervalos de confiança e a ausência de singularidades antes de colocá-la em planta ou em um solver.
3. **Execução determinística sem dependências nem alocação dinâmica:** Implantar Python/ONNX dentro de uma varredura de CLP de `10 ms` ou no laço interno de um solver estrutural é inviável. Cada lei validada é entregue pronta em **ISO C99 (`< 2 KB` na variante `_lean.h`, zero `malloc`)**, **IEC 61131-3 (`.st`)**, **`FMI 2.0` (`.fmu`)**, **`MATLAB MEX`**, **`Python`** e **`Excel LAMBDA` / `VBA`**.
4. **Honestidade sobre limites e abstenção preventiva:** Uma equação fechada não vence em todo problema, e cada relatório expõe o compromisso sem filtros:
   - Onde uma expressão compacta cede uma pequena margem de ajuste em troca de transparência analítica — como na [*bancada física ZeMA*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) ($R^2 = 0.9795$ vs `0.9972` do `GBM`) ou no [*parque eólico Penmanshiel*](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) ($R^2 = 0.9921$ vs `0.9969`) — ambas as métricas aparecem lado a lado.
   - Onde o modelo é preciso apenas dentro do envelope medido ([*Kelmarsh individual*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) e [*ciclo combinado UCI 294*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/)), o parecer restringe o uso a `APENAS INTERPOLAÇÃO` e o código retém automaticamente a saída fora de faixa.
   - Onde faltam variáveis governantes ([*$\mathrm{NO}_x$ em turbina a gás*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/)) ou há falha severa na escala linear sob extrapolação ([*pressão acústica NASA em pascais*](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/)), o parecer é `NÃO VALIDADO` e **nenhum código executável é emitido**.

![Contraste simétrico fora da amostra em extrapolação 3D FEM](./assets/hero_extrapolacion_pt_BR.png)
*Painel diagnóstico do caso 3D FEM (`Mr_c`): paridade fora da amostra (1a), resíduos (1b), comparação simétrica de RMSE em extrapolação contra `GBM`/`RF`/`MLP`/`Ridge` (2a) e sensibilidade univariada (2b).*

---

## Leis Canônicas de Frota: Uma Única Física para Toda a Família de Equipamentos

Na indústria real uma planta raramente opera uma máquina isolada, mas **frotas inteiras** de bombas, compressores, aerogeradores, usinas solares ou sistemas térmicos. Ajustar uma equação separada para cada equipamento cria fórmulas incompatíveis que impedem comparar saúde entre unidades; treinar um modelo global único apaga a assinatura de desgaste individual de cada máquina.

O modo de **Frotas** da Formuladora resolve esse dilema identificando uma **lei canônica comum** em dois níveis explícitos:
- **Constantes universais de classe (congeladas):** representam a física compartilhada por toda a família de equipamentos.
- **Parâmetros físicos por unidade (calibráveis):** um conjunto mínimo (ou zero, quando a frota é fisicamente homogênea) de coeficientes interpretáveis que podem ser calibrados rapidamente em máquinas novas sem retreinar a lei, distinguem deriva paramétrica (desgaste/incrustação) de anomalia estrutural (falha mecânica ou de sensor) e viabilizam o acompanhamento evolutivo de cada unidade ao longo do tempo.

Resultados sobre **4 frotas completas de hardware real** avaliadas de forma cega em unidades totalmente inéditas:
- **Bombas de calor ar-água R290 (15 unidades reais, Reino Unido):** [`arotherm-heatpumps-fleet`](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/) — `3` constantes de classe + `1` parâmetro físico por unidade atingem **$R^2 = 0.9611$ (`RMSE = 71,1 W`)** em 4 unidades inéditas contra **`0.9145` (`105,4 W`)** da lei homogênea e **`0.9109` (`107,6 W`)** do `Gradient Boosting` treinado com os mesmos dados de comissionamento.
- **Compressores alternativos multirrefrigerante (18 unidades reais, ETH Zürich):** [`eth-compressors-fleet`](./05-leyes-canonicas-de-flota/eth-compressors-fleet/) — `3` constantes de classe + `1` parâmetro de volume morto por compressor atingem **$R^2 = 0.9484$ (`RMSE = 0,0203`)** em compressores inéditos contra **`0.8934`** da lei homogênea e **`0.8003` (`0,0400`)** do `Gradient Boosting` (metade do erro).
- **Usinas solares fotovoltaicas com seguidor (16 usinas reais, Brasil):** [`br-pvgen-solar-fleet`](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/) — confirma automaticamente que a frota é fisicamente homogênea (`3` constantes de classe, `0` parâmetros por usina) e alcança **$R^2 = 0.9208$** em 4 usinas inéditas contra **`0.8974`** do `Gradient Boosting` com calibração local.
- **Parque eólico Penmanshiel (14 aerogeradores reais de 2,05 MW, Escócia):** [`penmanshiel-wind-fleet`](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) — cobre todo o envelope (`3,5–22 m/s`, incluindo saturação nominal) com **$R^2 = 0.9921$ (`58,7 kW`)** em 4 turbinas inéditas e inclui o [relatório real de acompanhamento de 12 meses](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/seguimiento-salud/) da turbina cega `WT13`.

![Diagnóstico de frota em 15 bombas de calor R290 reais](./assets/hero_flota_pt_BR.png)
*Painel real da frota de [15 bombas de calor ar-água R290](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/): paridade em desenvolvimento e unidades inéditas com mediana de $R^2$ por unidade (1a), parâmetro característico por unidade com IC 95 % e faixas operacionais (1b), contraste simétrico de RMSE global em unidades inéditas contra lei homogênea e ML (2a) e mapa bidimensional de saúde da frota (2b).*

---

## Organização de Cada Pacote e Transparência de Binários (OT / Cibersegurança)

Cada estudo validado mantém no primeiro nível apenas o resumo, as monografias `PDF` trilíngues e o manifesto auditável `JSON`, separando cada tecnologia em seu próprio subdiretório (com `README.md` renderizado automaticamente pelo GitHub):

```text
<caso>/
├── README.md                                  # Síntese, contraste vs ML e painel diagnóstico inline
├── Formuladora_Monografia_<caso>_es.pdf       # Primeiro nível: monografias PDF (ou Formuladora_Flota_*.pdf)
├── Formuladora_Monografia_<caso>_pt_BR.pdf
├── Formuladora_Monografia_<caso>_en.pdf
├── formuladora_dossier.json                   # Manifesto auditável + vetores IEEE-754 + SHA-256
├── plc-iec61131/                              # Texto Estruturado .st (CODESYS / TwinCAT / Studio 5000)
├── c99/                                       # Cabeçalhos ISO C99 (*.h e *_lean.h)
├── fmu/                                       # Co-simulação FMI 2.0 (*.fmu com sources/ e win64)
├── matlab-mex/                                # Interface vetorial C-MEX (mex_*.c) e script *.m
├── python/                                    # Módulo autônomo *.py + subpasta nativa ctypes/
└── excel-vba/                                 # Fórmulas Excel 365 LAMBDA (; e ,) + módulo *.bas
```

> **Nota para equipes de Cibersegurança e Automação Industrial (OT):** todos os binários pré-compilados para Windows (`python/ctypes/*_ctypes.dll` e `binaries/win64/*.dll` dentro dos pacotes `fmu/*.fmu`) estão acompanhados lado a lado por seu código-fonte ISO C99 integral (`*_ctypes.c`, `c99/*.h` e `sources/fmu_model.c` dentro do `.fmu`), vinculados à mesma impressão `SHA-256` do manifesto `JSON`. Em Linux (`x86_64`/`ARM64`) ou ambientes auditados, qualquer binário pode ser removido e recompilado localmente a partir do fonte `.c` com `gcc -std=c99 -O2 -shared -fPIC`.

---

## Catálogo Completo de Estudos Demonstrativos

### 1. Turbomáquinas e Geração de Energia

Turbinas a gás industriais, usinas de ciclo combinado (UCI 294), telemetria SCADA aberta do parque eólico Kelmarsh, bombas centrífugas e descarga compressível em turbinas a vapor.

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)** | `SCADA real (UCI, 15k h)` | VALIDADO | `4` | **`0.9936`** | `0.9832` | [PDF](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)** | `Planta real (UCI 294)` | APENAS INTERPOLAÇÃO (Guarda Ativa) | `4` | **`0.9236`** *(interp.)* | `0.9567` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas** | `SCADA aberto (Kelmarsh)` | APENAS INTERPOLAÇÃO (Guarda Ativa) | `3` | **`0.9740`** *(interp.)* | `0.9754` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |
| **Bombas Centrífugas Industriais — Potência Elétrica de Acionamento** | `Benchmark físico sintético` | VALIDADO | `6` | **`0.9988`** | `0.6663` | [PDF](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Turbomáquinas Térmicas — Descarga Compressível Elíptica com Estrangulamento (Lei de Stodola)** | `Benchmark físico sintético` | CORRELAÇÃO TENDENCIAL | `2` | **`0.9999`** | `0.6976` | [PDF](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_pt_BR.pdf) · [Pasta](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |

---

### 2. Processos Industriais, Mineração e Sistemas Térmicos

Bancada óleo-hidráulica física ZeMA, emissões de CO em turbina a gás, concentradoras minerais, trocadores com tempo morto, reatores CSTR, motores elétricos e inércia térmica transitória.

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica** | `Bancada física real (ZeMA)` | VALIDADO | `4` | **`0.9795`** | `0.9972` | [PDF](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão** | `SCADA real (UCI, 15k h)` | CORRELAÇÃO TENDENCIAL | `2` | **`0.6115`** | `0.4275` | [PDF](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |
| **Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)** | `Benchmark físico sintético` | VALIDADO | `2` | **`0.9996`** | `0.9983` | [PDF](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Processos Térmicos — Trocador de Calor com Tempo Morto em Tubulação (τ_d = 60 s)** | `Benchmark dinâmico sintético` | VALIDADO | `2` | **`0.9916`** | `0.4390` | [PDF](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR** | `Benchmark físico sintético` | VALIDADO | `3` | **`0.9999`** | `0.9957` | [PDF](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Máquinas Elétricas — Temperatura Estacionária de Enrolamentos sob Convecção Forçada** | `Benchmark físico sintético` | VALIDADO | `5` | **`0.9991`** | `0.8980` | [PDF](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica** | `Benchmark dinâmico sintético` | VALIDADO | `2` | **`1.0000`** | `0.2261` | [PDF](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_pt_BR.pdf) · [Pasta](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |

---

### 3. Simulação CAE 3D, Materiais, Hidráulica de Tubulações e Destilação de Modelos

Sub-rogados analíticos de elementos finitos 3D (individuais e acoplados de 4 saídas), destilação de um GBDT treinado sobre ensaios aeroacústicos NASA RP-1218 para equação fechada C99, perda de carga em tubulações e caracterização experimental de concretos (UCI 165).

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular** | `Simulação 3D FEM (6.224 casos)` | VALIDADO | `4` | **`0.9251`** | `0.8073` | [PDF](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **Simulação CAE / Elementos Finitos — Sub-rogado Multissaída Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)** | `Simulação 3D FEM (6.224 casos)` | VALIDADO | `4 eq.` | **`0.927–0.991`** | `0.807` | [Explorar](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |
| **Destilação de ML em Equação Fechada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | `Túnel de vento NASA + GBDT` | CORRELAÇÃO TENDENCIAL | `2` | **`0.7154`** | `0.8650` | [PDF](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Tubulações Industriais — Perda de Carga em Linhas de Processo** | `Benchmark físico sintético` | VALIDADO | `4` | **`0.9997`** | `0.1639` | [PDF](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)** | `Ensaios de laboratório (UCI 165)` | CORRELAÇÃO TENDENCIAL | `5` | **`0.5202`** | `0.5513` | [PDF](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_pt_BR.pdf) · [Pasta](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/) |

---

### 4. Comporta de Segurança e Integridade Científica (Abstenção Preventiva)

Estudos reais nos quais as variáveis medidas não fecham os graus de liberdade físicos governantes ou falham sob extrapolação severa fora da amostra: entrega-se o diagnóstico completo em PDF e bloqueia-se toda emissão de código executável.

| Caso de Engenharia | Origem dos Dados | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de NOx na Exaustão** | `SCADA real (UCI, 15k h)` | NÃO VALIDADO — Código Bloqueado | `5` | **`-0.1139`** | `-0.2822` | [PDF](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_pt_BR.pdf) · [Pasta](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **Aeroacústica NASA RP-1218 — Pressão Acústica RMS em Pascais (Extrapolação para Corda c = 0.3048 m)** | `Túnel de vento (NASA RP-1218)` | NÃO VALIDADO — Código Bloqueado | `2` | **`-1.4105`** | `0.6963` | [PDF](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_pt_BR.pdf) · [Pasta](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |

---

### 5. Leis Canônicas de Frota (Hardware Real Multiunidade)

Quatro frotas completas de equipamentos reais medidos em operação ou laboratório, avaliadas de forma cega sobre **unidades completamente inéditas** com comissionamento simétrico frente à lei homogênea e modelos de *Machine Learning*.

| Frota de Engenharia | Origem dos Dados (Hardware Real) | Parecer | Estrutura (Classe + /Unid.) | $R^2$ Frota (Cego) | $R^2$ Homog. | $R^2$ GBM (+com.) | Entregáveis |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: | :--- |
| **Bombas de Calor Ar-Água R290 (15 unidades)** | `SCADA campo real (UK)` | VALIDADO | `3 + 1` | **`0.9611`** | `0.9145` | `0.9109` | [PDF](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/Formuladora_Flota_r1_heatpump_arotherm_pt_BR.pdf) · [Pasta](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/) |
| **Compressores Alternativos Multirrefrigerante (18 configurações)** | `Bancada experimental real (ETH Zürich)` | VALIDADO | `3 + 1` | **`0.9484`** | `0.8934` | `0.8003` | [PDF](./05-leyes-canonicas-de-flota/eth-compressors-fleet/Formuladora_Flota_r5_eth_exp_compressors_pt_BR.pdf) · [Pasta](./05-leyes-canonicas-de-flota/eth-compressors-fleet/) |
| **Usinas Solares Fotovoltaicas com Seguidor no Brasil (16 usinas)** | `Telemetria real (BR-PVGen)` | VALIDADO | `3 + 0` *(homog.)* | **`0.9208`** | `0.9208` | `0.8974` | [PDF](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/Formuladora_Flota_r2_br_pvgen_solar_pt_BR.pdf) · [Pasta](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/) |
| **Parque Eólico Penmanshiel — Senvion MM82 2,05 MW (14 turbinas, 3,5–22 m/s)** | `SCADA aberto real (Escócia)` | VALIDADO | `3 + 1` | **`0.9921`** | `0.9916` | `0.9969` | [PDF](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/Formuladora_Flota_r4_penmanshiel_full_pt_BR.pdf) · [Acompanhamento WT13](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/seguimiento-salud/) · [Pasta](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) |
