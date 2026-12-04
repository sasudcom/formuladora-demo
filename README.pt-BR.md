**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Formuladora SASUD — Descoberta de Equações Físicas e Código Determinístico a partir de Dados

**Formuladora SASUD** é uma tecnologia em desenvolvimento pela **SASUD** que converte tabelas de dados experimentais, históricos operacionais de planta (SCADA) ou campanhas de simulação numérica (FEM/CFD) em **equações matemáticas explícitas, dimensionalmente consistentes e prontas para execução determinística em produção**.

Dada uma tabela de medições e as unidades físicas de cada coluna, a **Formuladora SASUD**:
1. **Busca formulações analíticas fechadas** com fechamento dimensional exato no Sistema Internacional ($\mathbb{Q}^7$), descartando variáveis irrelevantes e estimando intervalos de confiança de 95% para cada parâmetro calibrado.
2. **Confronta a equação fora da amostra** (interpolação e extrapolação fora da distribuição) em estrita simetria de linhas de treinamento contra modelos clássicos de *Machine Learning* (`Gradient Boosting`, `Random Forest`, redes neurais `MLP` e `Ridge`), além de auditar derivadas parciais simbólicas, colinearidade (`VIF`) e continuidade matemática (ausência de polos ou raízes inválidas no envelope operacional).
3. **Emite documentação auditável e código puro de engenharia** — ou **bloqueia preventivamente o código** caso os dados não sustentem um modelo fisicamente válido.

> **Sobre este repositório:** esta é uma demonstração pública dos pacotes reais gerados automaticamente pela **Formuladora SASUD** sobre **19 estudos de caso construídos a partir de datasets públicos e benchmarks abertos** (repositório UCI, telemetria SCADA aberta do parque eólico Kelmarsh, bancada óleo-hidráulica física ZeMA, ensaios aeroacústicos NASA RP-1218 e simulações 3D por elementos finitos). O repositório não contém o motor interno de descoberta, mas exatamente os entregáveis finais produzidos em cada execução (`66` monografias PDF em três idiomas e os módulos executáveis compilados e verificados).

---

## Por que buscar uma fórmula simbólica quando já existe Machine Learning?

Modelos de caixa-preta como `XGBoost` / `Gradient Boosting` ou redes neurais são excelentes interpoladores estatísticos, mas impõem quatro barreiras concretas em engenharia industrial, controle e simulação física:

1. **Extrapolação física fora do histórico observado:** Árvores de decisão são funções constantes por partes — fora do mínimo/máximo histórico elas simplesmente achatam, enquanto redes neurais frequentemente divergem. Quando a estrutura algébrica captura o mecanismo governante com unidades consistentes, ela projeta o comportamento além da amostra de calibração:
   - [*Bombas centrífugas industriais*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/): uma equação de **3 parâmetros** atinge **$R^2 = 0.9968$** em extrapolação contra **`0.6663`** do `Gradient Boosting`.
   - [*Sub-rogado 3D de elementos finitos para fundação eólica*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **5 parâmetros** atingem **$R^2 = 0.9767$** extrapolando para cargas axiais superiores ($N \ge 4400\text{ kN}$) contra **`0.8073`** do `Gradient Boosting`.
   - [*Trocador de calor com tempo morto $\tau_d = 60\text{ s}$*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) e [*inércia térmica transitória*](./02-procesos-mineria-y-termica/transient-thermal-inertia/): formulações dinâmicas causais de **5 e 3 parâmetros** alcançam **$R^2 = 0.9783$** e **$1.0000$** contra **`0.4390`** e **`0.2261`** do `Gradient Boosting`.
2. **Auditabilidade linha por linha:** Um engenheiro pode ler a equação inteira em uma linha, verificar o sinal físico de cada derivada parcial $\partial y / \partial x_i$, inspecionar a incerteza de cada constante e arquivar uma memória de cálculo formal (`PDF`) antes de colocar um sensor virtual em malha aberta ou fechada.
3. **Implantação determinística sem dependências nem alocação dinâmica:** Rodar um runtime Python/ONNX dentro de um CLP industrial com varredura de `10 ms` ou no laço interno de um solver estrutural é inviável. Uma equação de 2 a 5 parâmetros compila diretamente para um cabeçalho **ISO C99 `< 2 KB`** (`0` `malloc`, ~`25 ns` por avaliação), um bloco funcional **IEC 61131-3 (`.st`)**, uma unidade **`FMI 2.0` (`.fmu`)**, **`MATLAB MEX`** ou uma fórmula **`Excel LAMBDA`** pura.
4. **Transparência sobre limites e abstenção preventiva:** Uma equação fechada nem sempre supera uma caixa-preta, e o relatório mostra isso sem maquiagem:
   - Quando um modelo de 3 parâmetros fica levemente abaixo de um ensemble em troca de simplicidade analítica (ex.: [*bancada hidráulica ZeMA*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/), $R^2 = 0.9831$ vs `0.9972` do `GBM`; [*destilação aeroacústica NASA*](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/), $R^2 = 0.7948$ vs `0.8650`), o contraste simétrico fica explícito.
   - Quando a equação é precisa dentro do domínio medido mas perde validade ao extrapolar (ex.: [*SCADA eólico Kelmarsh*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/), $R^2_{\text{interp}} = 0.9732$; [*ciclo combinado UCI 294*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/), $R^2_{\text{interp}} = 0.9275$), o parecer é restrito a `VALIDADO APENAS EM INTERPOLAÇÃO` e o código emitido retém a saída fora de faixa.
   - Quando as colunas medidas não contêm a física necessária (ex.: [*$\mathrm{NO}_x$ em turbina a gás*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) sem temperatura de chama ou injeção de água, $R^2 = -0.1532$) ou falham em extrapolação severa ([*concreto UCI 165*](./04-compuerta-seguridad-no-validado/concrete-compressive-strength/)), a **Formuladora SASUD** emite `NÃO VALIDADO` e **recusa emitir código executável**, entregando apenas o diagnóstico técnico em PDF.

---

## O que contém cada pacote gerado (como explorar o repositório)

Dentro de cada pasta validada você encontrará exatamente os arquivos entregues ao engenheiro:

- **Monografias técnicas (`Formuladora_Monografia_<caso>_{es,pt_BR,en}.pdf`):** memória de cálculo completa com nomenclatura e conversão ao SI, equação simbólica e operacional em unidades práticas, tabela de parâmetros com IC 95%, derivadas parciais e `VIF`, comparação simétrica contra `GBM`/`RF`/`MLP`/`Ridge`, análise de sensibilidade a deriva de sensores ($\pm 1\%$) e vetores de verificação IEEE-754 em 64 e 32 bits (`P10 / P50 / P90`).
- **Código-fonte determinístico verificado numericamente:**
  - **CLP / Automação (`FB_*.st`):** Texto Estruturado `IEC 61131-3` com buffers circulares `FIFO` $\mathcal{O}(1)$ para tempo morto, filtros `ZOH`, guardas operacionais e códigos de qualidade (`CODESYS 3.5`, `TwinCAT 3`, `Studio 5000`) — emitido nos estudos de sensores virtuais de planta.
  - **ISO C99 (`formuladora_<caso>.h` e `*_lean.h < 2 KB`):** implementação completa com reversão transacional de estado e variante minimalista sem estado `< 2 KB` para solvers FEM/CFD ou microcontroladores.
  - **Co-Simulação `FMI 2.0` (`formuladora_<caso>.fmu`):** arquivo binário `.fmu` com os 34 símbolos obrigatórios do padrão FMI 2.0 e `modelDescription.xml` validado (`Simulink`, `ANSYS`, `OpenModelica`, `FMPy`).
  - **MATLAB / Simulink (`mex_*.c` + `*_matlab.m`), Python (`*.py` + `*_ctypes.dll`) e Planilhas (`*_excel.txt` `LAMBDA` + módulo VBA `*.bas`).**
  - **Guias `README` específicos (`es`, `pt-BR`, `en`) e manifesto `formuladora_dossier.json`** vinculados pela mesma impressão criptográfica `SHA-256`.

---

## Catálogo de Casos em Datasets Públicos

### 1. Turbomáquinas e Geração de Energia

Bombas centrífugas, turbinas a gás e a vapor, usinas de ciclo combinado (UCI 294) e telemetria SCADA aberta do parque eólico Kelmarsh.

| Caso de Engenharia | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Monografia PDF | Pacote Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Bombas Centrífugas Industriais — Potência Elétrica de Acionamento** | VALIDADO (Domínio e Extrapolação Avaliada) | `3` | **`0.9968`** | `0.6663` | [PDF (pt-BR)](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_pt_BR.pdf) | [Pasta](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)** | VALIDADO (Domínio e Extrapolação Avaliada) | `2` | **`0.9892`** | `0.9832` | [PDF (pt-BR)](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_pt_BR.pdf) | [Pasta](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Turbomáquinas Térmicas — Descarga Compressível Elíptica com Estrangulamento (Lei de Stodola)** | CORRELAÇÃO TENDENCIAL LIMITADA | `5` | **`0.9999`** | `0.6976` | [PDF (pt-BR)](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_pt_BR.pdf) | [Pasta](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |
| **Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)** | VALIDADO APENAS EM INTERPOLAÇÃO (Guarda Ativa) | `4` | **`0.9275`** *(interp.)* | `0.9567` *(interp.)* | [PDF (pt-BR)](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_pt_BR.pdf) | [Pasta](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas** | VALIDADO APENAS EM INTERPOLAÇÃO (Guarda Ativa) | `2` | **`0.9732`** *(interp.)* | `0.9754` *(interp.)* | [PDF (pt-BR)](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_pt_BR.pdf) | [Pasta](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |

---

### 2. Processos Industriais, Mineração e Sistemas Térmicos

Concentradoras minerais, trocadores de calor com tempo morto e inércia dinâmica, bancada óleo-hidráulica física ZeMA, reatores CSTR e máquinas elétricas.

| Caso de Engenharia | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Monografia PDF | Pacote Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)** | VALIDADO (Domínio e Extrapolação Avaliada) | `2` | **`0.9996`** | `0.9983` | [PDF (pt-BR)](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_pt_BR.pdf) | [Pasta](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Processos Térmicos — Trocador de Calor com Tempo Morto em Tubulação (τ_d = 60 s)** | VALIDADO (Domínio e Extrapolação Avaliada) | `5` | **`0.9783`** | `0.4390` | [PDF (pt-BR)](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_pt_BR.pdf) | [Pasta](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica** | VALIDADO (Domínio e Extrapolação Avaliada) | `3` | **`0.9831`** | `0.9972` | [PDF (pt-BR)](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_pt_BR.pdf) | [Pasta](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR** | VALIDADO (Domínio e Extrapolação Avaliada) | `3` | **`0.9997`** | `0.9957` | [PDF (pt-BR)](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_pt_BR.pdf) | [Pasta](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Máquinas Elétricas — Temperatura Estacionária de Enrolamentos sob Convecção Forçada** | VALIDADO (Domínio e Extrapolação Avaliada) | `3` | **`0.9998`** | `0.8980` | [PDF (pt-BR)](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_pt_BR.pdf) | [Pasta](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica** | VALIDADO (Domínio e Extrapolação Avaliada) | `2` | **`1.0000`** | `0.2261` | [PDF (pt-BR)](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_pt_BR.pdf) | [Pasta](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |
| **Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão** | CORRELAÇÃO TENDENCIAL LIMITADA | `4` | **`0.6154`** | `0.4275` | [PDF (pt-BR)](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_pt_BR.pdf) | [Pasta](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |

---

### 3. Simulação CAE 3D, Hidráulica de Tubulações e Destilação de Modelos

Sub-rogados analíticos de elementos finitos 3D (individuais e acoplados de 4 saídas), perda de carga em tubulações e destilação de um modelo GBDT sobre ensaios aeroacústicos NASA RP-1218 para equação fechada C99.

| Caso de Engenharia | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Monografia PDF | Pacote Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular** | VALIDADO (Domínio e Extrapolação Avaliada) | `6` | **`0.9767`** | `0.8073` | [PDF (pt-BR)](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf) | [Pasta](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **Tubulações Industriais — Perda de Carga em Linhas de Processo** | VALIDADO APENAS EM INTERPOLAÇÃO (Guarda Ativa) | `2` | **`0.9823`** *(interp.)* | `0.0678` *(interp.)* | [PDF (pt-BR)](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_pt_BR.pdf) | [Pasta](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Destilação de ML em Equação Fechada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | CORRELAÇÃO TENDENCIAL LIMITADA | `4` | **`0.7948`** | `0.8650` | [PDF (pt-BR)](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_pt_BR.pdf) | [Pasta](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Simulação CAE / Elementos Finitos — Sub-rogado Multissaída Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)** | VALIDADO (Domínio e Extrapolação Avaliada) | `4 ec.` | **`0.972–0.988`** | `0.807` | [4 PDFs](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) | [Explorar](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |

---

### 4. Comporta de Segurança e Integridade Científica (Abstenção Preventiva)

Casos em que os sensores disponíveis não observam os graus de liberdade físicos governantes ou o ajuste falha sob extrapolação severa fora da amostra: a Formuladora SASUD documenta a causa raiz na monografia e bloqueia preventivamente toda emissão de código executável.

| Caso de Engenharia | Parecer | Parâm. | $R^2$ Equação | $R^2$ GBM | Monografia PDF | Pacote Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)** | NÃO VALIDADO — Emissão Executável Bloqueada | `5` | **`0.2565`** | `0.5513` | [PDF (pt-BR)](./04-compuerta-seguridad-no-validado/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_pt_BR.pdf) | [Pasta](./04-compuerta-seguridad-no-validado/concrete-compressive-strength/) |
| **Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de NOx na Exaustão** | NÃO VALIDADO — Emissão Executável Bloqueada | `1` | **`-0.1532`** | `-0.2822` | [PDF (pt-BR)](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_pt_BR.pdf) | [Pasta](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **Aeroacústica NASA RP-1218 — Pressão Acústica RMS em Pascais (Extrapolação para Corda c = 0.3048 m)** | NÃO VALIDADO — Emissão Executável Bloqueada | `6` | **`-0.7624`** | `0.6963` | [PDF (pt-BR)](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_pt_BR.pdf) | [Pasta](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |

---

## Rastreabilidade Criptográfica (`SHA-256`)

Todos os arquivos de um mesmo pacote compartilham o identificador `dossier_sha256` calculado sobre `formuladora_dossier.json` e gravado no rodapé das monografias `.pdf` e nos cabeçalhos de `.st`, `.h`, `.c`, `.fmu`, `.py`, `.m` e `.bas`, garantindo correspondência exata entre a equação auditada no documento e o código implantado.

---
© **SASUD** · Tecnologia **Formuladora SASUD**. Todos os direitos reservados.
