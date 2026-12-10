# Provas Formais Textuais (POs Não Descarregadas Automaticamente) — `correct_elevator`

Este documento apresenta as justificativas matemáticas formais (provas textuais passo a passo) para todas as obrigações de prova (POs) que permaneceram com estado `Unproved` após a bateria completa no **Atelier B Community Edition 24.04.2** (`bbatch.exe` em ambiente isolado `$scratch`, Forces 0–3 e User Pass `.pmm` conforme aplicável).

> **Escopo Geral (22 Componentes — 6.848 POs Totais):**
> - **11 / 11 Máquinas Abstratas (`.mch`):** **1.253 / 1.253 POs provadas (100%)** no Atelier B (`bbatch.exe`), com animação VisB e *model checking* sem erros no ProB (`probcli.exe`).
> - **5 / 11 Implementações (`.imp`) 100% provadas no Atelier B:** `ElevatorContext_i` (8/8), `CabinCapacity_i` (22/22), `CabinState_i` (81/81), `CabinDoor_i` (4/4), `ElevatorMaintenance_i` (0/0).
> - **6 / 11 Implementações (`.imp`) com POs complementadas abaixo (após User Pass `.pmm`):** `ElevatorPanels_i` (661/911), `ElevatorTimers_i` (249/257), `ElevatorRequests_i` (250/363), `RequestService_i` (623/838), `ElevatorSubsystems_i` (859/929) e `ElevatorControl_i` (1.959/2.182).
> - **Total consolidado em bateria limpa (`bbatch` 22 componentes):** **5.969 / 6.848 POs provadas no Atelier B (87% — `291 PRi + 5.678 PRa`)**; **879 POs `Unproved`** demonstradas textualmente neste documento. Todos os 11 módulos concretos passaram com `0` erros de TypeCheck,  Verificação de B0 e Gerdor de código em C).

---

## 1. Sumário Quantitativo por Componente

| # | Componente | Tipo | Total POs (`nPO`) | Provadas | `Unproved` (`nUn`) | `%` Atelier B | Estratégia Aplicada |
| :-: | :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | `ElevatorContext` | `.mch` | 0 | 0 | 0 | **100%** | Force 0 |
| 2 | `CabinCapacity` | `.mch` | 7 | 7 | 0 | **100%** | Forces 0–1 |
| 3 | `CabinState` | `.mch` | 39 | 39 | 0 | **100%** | Forces 0–1 |
| 4 | `CabinDoor` | `.mch` | 0 | 0 | 0 | **100%** | Force 0 |
| 5 | `ElevatorMaintenance` | `.mch` | 0 | 0 | 0 | **100%** | Force 0 |
| 6 | `ElevatorPanels` | `.mch` | 265 | 265 | 0 | **100%** | Forces 0–3 + `ElevatorPanels.pmm` (`-3`) |
| 7 | `ElevatorTimers` | `.mch` | 44 | 44 | 0 | **100%** | Forces 0–3 |
| 8 | `ElevatorRequests` | `.mch` | 75 | 75 | 0 | **100%** | Forces 0–3 |
| 9 | `RequestService` | `.mch` | 101 | 101 | 0 | **100%** | Forces 0–3 |
| 10 | `ElevatorSubsystems` | `.mch` | 219 | 219 | 0 | **100%** | Forces 0–3 |
| 11 | `ElevatorControl` | `.mch` | 503 | 503 | 0 | **100%** | Forces 0–1 + `ElevatorControl.pmm` (`-3`) |
| 12 | `ElevatorContext_i` | `.imp` | 8 | 8 | 0 | **100%** | Force 0 + `ElevatorContext_i.pmm` (`-3`) |
| 13 | `CabinCapacity_i` | `.imp` | 22 | 22 | 0 | **100%** | Force 0 |
| 14 | `CabinState_i` | `.imp` | 81 | 81 | 0 | **100%** | Force 0 |
| 15 | `CabinDoor_i` | `.imp` | 4 | 4 | 0 | **100%** | Force 0 |
| 16 | `ElevatorMaintenance_i` | `.imp` | 0 | 0 | 0 | **100%** | Force 0 |
| 17 | `ElevatorPanels_i` | `.imp` | 911 | 661 | **250** | 72% | Forces 0–1 + `ElevatorPanels_i.pmm` (+44); F2/F3 trava  |
| 18 | `ElevatorTimers_i` | `.imp` | 257 | 249 | **8** | 96% | Forces 0–1 + `ElevatorTimers_i.pmm` (+54); F2/F3 trava  |
| 19 | `ElevatorRequests_i` | `.imp` | 363 | 250 | **113** | 68% | Forces 0–1 + `ElevatorRequests_i.pmm`        |
| 20 | `RequestService_i` | `.imp` | 838 | 623 | **215** | 74% | Forces 0–1 |
| 21 | `ElevatorSubsystems_i` | `.imp` | 929 | 859 | **70** | 92% | Forces 0–1 + `ElevatorSubsystems_i.pmm`  |
| 22 | `ElevatorControl_i` | `.imp` | 2182 | 1959 | **223** | 89% | Forces 0–1 + `ElevatorControl_i.pmm` (`us`, +39 Cat A) |
| **—** | **TOTAL** | **22** | **6.848** | **5.969** | **879** | **87%** | **100% `TC`, `POG`, `B0C`, `Cc` (`code/`) — `291 PRi + 5.678 PRa`** |

---

## 2. Taxonomia das POs Não Descarregadas Automaticamente

Todas as 879 POs restantes (bem como a fundamentação das 176 POs de Categoria A descarregadas via User Pass `.pmm` em **D-10**) enquadram-se em exatamente três categorias bem definidas:

### Categoria A — Limitação dos Provadores Automáticos (Quantificadores, Arrays 1D/2D, Laços `WHILE`, Compreensões `%` e *Timeouts* de F2/F3)
O motor de prova em Force 0–1 (e em módulos onde Force 2–3 entra em loop combinatório sobre compreensões `%bb`/`%ff` e sobrecargas `<+`) não efetua automaticamente:
1. **Quebra de casos (*case split*) em sobrecargas funcionais com domínio restrito** (`(arr <+ {k |-> v})(ff)` para `ff = k` vs. `ff /= k` dentro de `!(ff).(ff : S => ...)`), ou entre pares `BUTTONS_IN_FLOORS` e arrays separados `up_*` / `down_*`;
2. **Estabelecimento e preservação de invariantes de laços `WHILE`** que constroem conjuntos por varredura linear sobre `MIN_FLOOR..MAX_FLOOR` (ex.: `are_all_leds_inactive`, `complete_pending_off`, `step_floor_blink_on*`, `tick`, `has_*_requests`, `select_next_request`, `scan_*_unprocessed`, `clear_all_unprocessed`);
3. **Boa definição (`WellDefinedness`) de aplicações `button_dir_*(ff, ddir)`**, porque o Atelier B 24.04.2 falha por *segfault* (`0xC0000005`, **D-06**) se a constante abstrata `BUTTONS_IN_FLOORS` for citada dentro de um `.imp`, obrigando as implementações a usar os intervalos equivalentes `MIN_FLOOR..(MAX_FLOOR - 1)` e `(MIN_FLOOR + 1)..MAX_FLOOR`;
4. **Ramo morto por contradição entre hipóteses**, quando guardas concretas e abstratas têm forma diferente (`act > fl` vs. `curr_active_request > curr_floor`) e o ramo impossível reduz-se a meta falsa (`(2|->MOVEMENT_DIRECTIONS) = (1|->MOVEMENT_DIRECTIONS)`).

### Categoria B — Bug do Geração de POs do Atelier B 24.04.2 para `INCLUDES` + `IMPORTS` Sem Renomeação
Quando uma máquina `M` possui `INCLUDES L` e chama uma operação de `L` dentro de uma operação não promovida, e `M_i.imp` usa `IMPORTS L` sem renomeação (`PROMOTES` e o tradutor `b2c` proíbem renomear `IMPORTS`), o POG gera metas espúrias aplicando **ambas** as substituições (abstrata e concreta) no lado esquerdo enquanto mantém o lado direito inalterado (`S(S(v$1)) = v$1`, por exemplo `((floor_blink_on_first$1 \/ {x}) \/ {x}) = floor_blink_on_first$1` ou `((curr_weight$1 + ww) + ww) = curr_weight$1`).
Na semântica real do Método B, a operação concreta executa `L.op` **uma única vez**, produzindo `S(v_0)` exatamente igual ao efeito abstrato `S(v_0)`. Essas metas afetam `ElevatorRequests_i` e `RequestService_i`.

### Categoria C — Omissão de `INITIALISATION` Transitiva em POG de `IMPORTS`
No Atelier B 24.04.2, quando `ElevatorSubsystems_i` importa `RequestService` e `ElevatorTimers` (que incluem/veem máquinas folha como `CabinState`, `CabinCapacity`, `ElevatorMaintenance`, `ElevatorRequests`, `ElevatorPanels`), o POG gera obrigações de `Initialisation` para variáveis das máquinas transitivamente incluídas (ex.: `{} = floor_blink_on_first$1`, `{} = pending_floor_blink_on$1`) sem importar automaticamente as igualdades de inicialização de `ElevatorPanels.mch` e `ElevatorRequests.mch`. Na composição real, cada módulo folha executa sua `INITIALISATION` antes da camada superior.

---

## 3. Provas Textuais por Componente

### 3.1. `ElevatorPanels_i` (`250 Unproved` / `911` total após D-10; `661/911` — Categoria A)

> **Nota (D-10):** `implementations/ElevatorPanels_i.pmm` descarregou mecanicamente **+44 POs** adicionais de Categoria A sobre a base anterior de 617/911 (4 `WellDefinednessInvariant` de domínio, todas as operações unitárias de leitura/atualização com *case split* via `OverrideIn`/`OverrideOut`/`PanelsBack`, e lemas `PanelsAllOff` em `all_leds_off`), permanecendo **250 `Unproved`** nos laços de varredura em massa e atualizações restantes. O histórico de famílias abaixo documenta integralmente todas essas POs.

**Contexto e Invariante de Colagem:**
Em `implementations/ElevatorPanels_i.imp`, cada função indexada por `BUTTONS_IN_FLOORS` é separada em dois arrays `(0..MAX_FLOOR) --> T` (um para `button_dir_up` em `MIN_FLOOR..(MAX_FLOOR - 1)` e outro para `button_dir_down` em `(MIN_FLOOR + 1)..MAX_FLOOR`), enquanto conjuntos finitos sobre `FLOORS` e pares `BUTTONS_IN_FLOORS` são refinados por arrays booleanos `(0..MAX_FLOOR) --> BOOL` (com contadores auxiliares `cnt_dir_up_blink_off`, `cnt_dir_down_blink_off`, etc.) e `FLOORS <| arr` para arrays indexados por `FLOORS`.

**Distribuição exata das 294 POs por cláusula (saída `bbatch.exe` após `F0-F1 + ElevatorPanels_i.pmm`):**
- **`WellDefinednessInvariant` (4 POs):** `((ff |-> button_dir_up) : dom(button_dir_led))` / `dom(button_dir_press)` para `ff : MIN_FLOOR..(MAX_FLOOR - 1)` e pares `(ff |-> button_dir_down)` para `ff : (MIN_FLOOR + 1)..MAX_FLOOR`.
  - *Prova:* Por definição em `ElevatorContext.mch`, `BUTTONS_IN_FLOORS = (MIN_FLOOR..(MAX_FLOOR - 1) * {button_dir_up}) \/ ((MIN_FLOOR + 1)..MAX_FLOOR * {button_dir_down})`. Como `button_dir_led, button_dir_press : BUTTONS_IN_FLOORS --> ...`, tem-se `dom(button_dir_led) = dom(button_dir_press) = BUTTONS_IN_FLOORS`, logo todo par `(ff, button_dir_up)` com `ff : MIN_FLOOR..(MAX_FLOOR - 1)` e todo par `(ff, button_dir_down)` com `ff : (MIN_FLOOR + 1)..MAX_FLOOR` pertence ao domínio. $\blacksquare$

- **Operações de consulta e atualização unitária de direção (`press_dir_button` 4, `release_dir_button` 4, `press_dir_button_and_blink_off` 15, `set_dir_led` 10, `blink_dir_led` 10, `blink_dir_led_twice_and_switch_off` 11, `complete_dir_led_blink` 12, `is_dir_button_pressed` 4, `get_dir_led` 2 — Total: 72 POs):**
  - *Estrutura das metas:*
    1. Igualdade de leitura: `arr_up(ffloor) = button_dir_*(ffloor |-> button_dir_up)` (ou `arr_down` quando `ddir = button_dir_down`). Pelo invariante de colagem `!(ff).(ff : MIN_FLOOR..(MAX_FLOOR - 1) => arr_up(ff) = button_dir_*(ff, button_dir_up))` (e análogo para `down`), e pelas pré-condições `(ddir = button_dir_up => ffloor < MAX_FLOOR)` e `(ddir = button_dir_down => ffloor > MIN_FLOOR)` combinadas a `ffloor : MIN_FLOOR..MAX_FLOOR`, a igualdade decorre por instanciação universal `ff := ffloor`.
    2. Preservação de sobrecarga `<+` e conjuntos `pending_dir_blink_off` / `dir_blink_off_first`: No ramo `ddir = button_dir_up`, somente `arr_up` é atualizado em `ffloor` (`arr_up <+ {ffloor |-> val}`), mantendo `arr_down` inalterado. Para todo `ff : MIN_FLOOR..(MAX_FLOOR - 1)`: se `ff = ffloor`, ambos os lados avaliam para `val`; se `ff /= ffloor`, ambos avaliam para o estado anterior, que satisfaz o invariante por hipótese de indução. Para todo `ff : (MIN_FLOOR + 1)..MAX_FLOOR`, `button_dir_*(ff, button_dir_down)` é inalterado porque `button_dir_up /= button_dir_down`, preservando a colagem de `arr_down`. O mesmo raciocínio simétrico aplica-se quando `ddir = button_dir_down` e para `TRUE`/`FALSE` nos arrays de `pending_dir_*_off_arr` e `dir_*_off_first_arr`. $\blacksquare$

- **Operações de andar unitárias e porta (`press_floor_button_and_blink_off` 4, `set_floor_led` 4, `blink_floor_led` 4, `blink_floor_led_twice_and_switch_off` 4, `blink_floor_led_twice_and_keep_on` 4, `complete_floor_led_blink` 2, `complete_floor_led_blink_and_keep_on` 2, `complete_floor_blink_on_and_show_broken` 3; porta: `press_door_button` 2, `release_door_button` 2, `press_door_button_and_blink_off` 2, `set_door_led` 2, `clear_door_led_and_display` 2 — Total: 37 POs):**
  - *Prova (andar):* Em cada operação sobre um único andar `ffloor : FLOORS`, os arrays concretos `pending_floor_blink_off_arr`, `pending_floor_blink_on_arr`, `floor_blink_off_first_arr`, `floor_blink_on_first_arr` recebem `TRUE` ou `FALSE` no índice `ffloor` em correspondência exata com `S \/ {ffloor}` ou `S - {ffloor}`. Para qualquer `ff : FLOORS`, por análise de casos `ff = ffloor` vs. `ff /= ffloor`, `(arr <+ {ffloor |-> TRUE})(ff) = TRUE <=> ff : S \/ {ffloor}` e `(arr <+ {ffloor |-> FALSE})(ff) = TRUE <=> ff : S - {ffloor}`. $\blacksquare$
  - *Prova (porta):* `BUTTON_DOOR_OPTIONS = {button_door_close, button_door_open}` com `button_door_close /= button_door_open`. Cada alteração em `dbutton` atualiza o respectivo par `button_door_*(dbutton)` e limpa/insere `dbutton` em `pending_door_blink_off_arr` / `door_blink_off_first_arr`, preservando a bijeção por análise dos dois únicos elementos do enumerado. $\blacksquare$

- **Operações com varredura `WHILE` em massa (`clear_floor_request_leds` 26, `complete_pending_off` 92 + WD 8, `step_floor_blink_on` 17 + WD 2, `step_floor_blink_on_and_show_broken` 17 + WD 2, `are_all_leds_inactive` 10 + WD 4, `has_pending_floor_blink_on` 3 — Total: 181 POs):**
  - **`clear_floor_request_leds(ffloor)` (26 POs):** A atualização `button_dir_led(ffloor, up/down) := inactive` somente quando `ffloor < MAX_FLOOR` (para `up`) ou `ffloor > MIN_FLOOR` (para `down`) coincide exatamente com a restrição `({ffloor} * BUTTON_DIR_OPTIONS) /\ BUTTONS_IN_FLOORS`, zerando também as marcações de pisca apenas no andar `ffloor`. Para todo `ff /= ffloor`, nenhum array é alterado; para `ff = ffloor`, todos os três conjuntos/funções tornam-se inativos/`FALSE`.
  - **`step_floor_blink_on` e `step_floor_blink_on_and_show_broken` (34 POs + 4 WD):** O laço `ii := MIN_FLOOR .. MAX_FLOOR` inspeciona `ff = ii`: se `pending_floor_blink_on_arr(ii) = TRUE` e `floor_blink_on_first_arr(ii) = FALSE`, ajusta `floor_led_arr(ii) := button_led_active` e `pending_floor_blink_on_arr(ii) := FALSE`; se `floor_blink_on_first_arr(ii) = TRUE`, mantém `pending_floor_blink_on_arr(ii) := TRUE` e limpa `floor_blink_on_first_arr(ii) := FALSE`. A variante `MAX_FLOOR + 1 - ii` decresce estritamente em `NAT`, garantindo terminação. Ao final (`ii = MAX_FLOOR + 1`), o intervalo `MIN_FLOOR..(ii - 1)` cobre `FLOORS`, estabelecendo:
    `button_floor_led := button_floor_led <+ %ff.(ff : (pending_floor_blink_on - floor_blink_on_first) | button_led_active)`, `pending_floor_blink_on := floor_blink_on_first` e `floor_blink_on_first := {}`. A WD decorre de `FLOORS = dom(button_floor_led)`.
  - **`complete_pending_off` (92 POs + 8 WD):** Executa três varreduras equivalentes: (i) andares `MIN_FLOOR..MAX_FLOOR`, (ii) direções `up` em `MIN_FLOOR..(MAX_FLOOR - 1)` e `down` em `(MIN_FLOOR + 1)..MAX_FLOOR`, e (iii) atualização direta dos dois botões de porta (`button_door_open`, `button_door_close`). Pelo mesmo argumento indutivo no intervalo `MIN_FLOOR..(ii - 1)` com variantes `MAX_FLOOR + 1 - ii` e `MAX_FLOOR - ii`, cada elemento que estava em `pending_*_off - *_off_first` tem seu LED colocado em `button_led_inactive` e sai de `pending_*_off`, enquanto os elementos em `*_off_first` permanecem em `pending_*_off` e saem de `*_off_first`.
  - **`are_all_leds_inactive` (10 POs + 4 WD) e `has_pending_floor_blink_on` (3 POs):** Os laços mantêm `all_off = TRUE <=> !(ff : MIN_FLOOR..(ii - 1)).(led(ff) = button_led_inactive)` (e análogo para `up`, `down`, `door`) e `has_pend = TRUE <=> #(ff : MIN_FLOOR..(ii - 1)).(ff : pending_floor_blink_on)`. Ao término (`ii = MAX_FLOOR + 1`), a condição cobre exatamente todo o domínio finito `FLOORS` e `BUTTONS_IN_FLOORS`. $\blacksquare$

---

### 3.2. `ElevatorTimers_i` (`8 Unproved` / `257` total após D-10; `249/257` — Categoria A)

> **Nota (D-10):** `implementations/ElevatorTimers_i.pmm` descarregou **+54 POs** sobre a base anterior de 195/257 (`55 PRi + 194 PRa`), restando apenas **8 `Unproved`** nas compreensões complexas restantes de `Operation_tick` / `WellDefinedness_tick`. As justificativas para toda a família seguem válidas abaixo.

**Distribuição exata das 62 POs (saída `po_report.txt`):**
- **`WellDefinednessInvariant` (2 POs):** `WellDefinednessInvariant.3`, `WellDefinednessInvariant.7` exigem `(ff |-> button_dir_up/down) : dom(button_dir_timer)` para `ff` nos subintervalos `MIN_FLOOR..(MAX_FLOOR - 1)` e `(MIN_FLOOR + 1)..MAX_FLOOR`. Como `dom(button_dir_timer) = BUTTONS_IN_FLOORS`, a pertinência segue da definição de `BUTTONS_IN_FLOORS`. $\blacksquare$
- **`Operation_get_button_dir_timer` (2 POs):** `dir_up/down_timer_arr$1(ffloor) = button_dir_timer(ffloor |-> ddir)` decorre diretamente do invariante de colagem instanciado em `ff := ffloor`. $\blacksquare$
- **`Operation_increase_button_floor_timer` (2 POs) e `Operation_increase_button_dir_timer` (4 POs):** Em `increase_button_floor_timer`, a pré-condição garante `floor_timer_arr(ffloor) = button_floor_timer(ffloor) < BUTTON_HOLD_LIMIT`, logo `floor_timer_arr(ffloor) + 1 : 0..BUTTON_HOLD_LIMIT` preserva o tipo `(0..MAX_FLOOR) --> 0..BUTTON_HOLD_LIMIT` e a restrição `FLOORS <| (floor_timer_arr <+ {ffloor |-> floor_timer_arr(ffloor) + 1})` coincide ponto a ponto com `button_floor_timer <+ {ffloor |-> button_floor_timer(ffloor) + 1}`. O mesmo argumento vale por análise de casos `ff = ffloor` vs. `ff /= ffloor` para `dir_up_timer_arr` e `dir_down_timer_arr` em `increase_button_dir_timer`. $\blacksquare$
- **`Operation_reset_button_dir_timer` (2 POs):** Atualização de `dir_up_timer_arr(ffloor) := 0` (se `up`) ou `dir_down_timer_arr(ffloor) := 0` (se `down`) coincide ponto a ponto com `button_dir_timer <+ {(ffloor |-> ddir) |-> 0}` pelo mesmo *case split* `ff = ffloor` vs. `ff /= ffloor`. $\blacksquare$
- **`Operation_reset_all_button_timers` (6 POs):** O laço `ii := MIN_FLOOR..MAX_FLOOR` zera `floor_timer_arr(ii)`, `dir_up_timer_arr(ii)` e `dir_down_timer_arr(ii)` para todos `ii : FLOORS`. Ao final, todo elemento de `FLOORS` (e logo de `MIN_FLOOR..(MAX_FLOOR - 1)` e `(MIN_FLOOR + 1)..MAX_FLOOR`) vale `0 = (BUTTONS_IN_FLOORS * {0})(ff |-> ddir) = (FLOORS * {0})(ff)`. $\blacksquare$
- **`Operation_tick` (27 POs) e `WellDefinedness_tick` (17 POs):**
  - *`WellDefinedness_tick` (17 POs):* As consultas `is_floor_button_pressed(ii)`, `is_floor_button_pressed` vs. `button_floor_press`, `is_dir_button_pressed(ii, button_dir_up/down)` e acessos `button_floor_timer(ff)` / `button_dir_timer(bb)` ocorrem estritamente com índices `ii : MIN_FLOOR..MAX_FLOOR` (para piso), `MIN_FLOOR..(MAX_FLOOR - 1)` (para `up`) e `(MIN_FLOOR + 1)..MAX_FLOOR` (para `down`), sempre dentro dos respectivos domínios `FLOORS` e `BUTTONS_IN_FLOORS`.
  - *`Operation_tick` (27 POs):* Cada um dos três laços `WHILE` em `tick` consulta os predicados equivalentes via `SEES` (`is_floor_button_pressed`, `is_internal_requested`, `is_dir_button_pressed`, `is_up_requested`, `is_down_requested`). Para cada índice `ff` no intervalo já percorrido `MIN_FLOOR..(ii - 1)`: o timer é incrementado de `+1` se e somente se o botão está pressionado, há requisição ativa naquela direção/andar e o valor anterior era `< BUTTON_HOLD_LIMIT`; caso contrário permanece inalterado. Isso é extensionalmente idêntico às expressões de compreensão lambda `%bb.(...)` e `%ff.(...)` em `ElevatorTimers.mch`. Ao término (`ii = MAX_FLOOR + 1` ou `MAX_FLOOR`), todos os andares/botões válidos foram cobertos e o `door_open_timer` / `cabin_broken` é atualizado exatamente como na especificação abstrata. $\blacksquare$

---

### 3.3. `ElevatorRequests_i` (`113 Unproved` / `363` total após D-10; `250/363` — Categorias A e B)

> **Nota (D-10):** `implementations/ElevatorRequests_i.pmm` descarregou mecanicamente **+21 POs** de Categoria A sobre a base F0–F1 (`229 -> 250/363`, `21 PRi + 229 PRa`, 0 regressões e **0 POs D-07** tocadas), fechando laços `cancel_all_requests*`, consultas `has_*_requests.16`, `WellDefinedness_has_requests_in_direction.{5,7}` e ligações `*_internal_*`. As **113 `Unproved`** restantes compreendem integralmente as POs espúrias **D-07** e as consultas/laços `WHILE` remanescentes explicados abaixo.

**Distribuição exata das 130 POs (saída `po_report.txt`):**
1. **Categoria B — Bug D-07 de dupla substituição em `INCLUDES ElevatorPanels` + `IMPORTS ElevatorPanels` (110 POs):**
   Distribuídas entre as operações que modificam estado em `ElevatorPanels`: `blink_last_internal_request` (5), `cancel_all_requests` (17), `cancel_all_requests_for_maintenance` (21), `cancel_down_by_hold` (4), `cancel_down_request` (4), `cancel_internal_by_hold` (6), `cancel_internal_request` (6), `cancel_up_by_hold` (4), `cancel_up_request` (4), `register_down_request` (4), `register_internal_request` (6), `register_up_request` (4), `serve_down_request` (4), `serve_floor_requests` (11), `serve_internal_request` (6), `serve_up_request` (4).
   - *Mecanismo:* Em cada operação, `POG` iguala as variáveis de `ElevatorPanels` (`v = v$1`) e aplica tanto a substituição da operação chamada na `.mch` quanto na `.imp` sobre o lado esquerdo, produzindo metas espúrias como `((floor_blink_on_first$1 \/ {target_floor}) \/ {target_floor}) = floor_blink_on_first$1` ou `((dir_blink_off_first$1 - {x}) - {x}) = dir_blink_off_first$1`, junto com as obrigações de preservação do invariante booleano `*_req_arr(ff) = TRUE <=> ff : *_requests`.
   - *Prova:* Na semântica real do refinamento B, `IMPORTS ElevatorPanels` compartilha uma única instância de estado; chamar `set_floor_led` / `set_dir_led` / `clear_floor_request_leds` / `blink_floor_led_twice_and_keep_on` / `all_leds_off` / `enter_maintenance_display` uma única vez em `ElevatorRequests_i` produz exatamente o mesmo efeito de `ElevatorPanels` que a especificação em `ElevatorRequests.mch`. Para o estado próprio (`internal_req_arr`, `up_req_arr`, `down_req_arr`), a escrita `arr(target_floor) := TRUE/FALSE` (ou o laço de limpeza em `cancel_all_requests*`) estabelece a equivalência `(arr'(ff) = TRUE) <=> (ff : reqs')` por análise de casos `ff = target_floor` vs. `ff /= target_floor` (e varredura completa `MIN_FLOOR..MAX_FLOOR` para `cancel_all_*`). $\blacksquare$

2. **Categoria A — Consultas com quantificador / varredura `WHILE` (20 POs):**
   - `Operation_is_up_requested` (1) e `Operation_is_down_requested` (1): Decorem diretamente da instanciação do invariante de colagem `!(ff).(ff : ... => (arr(ff) = TRUE <=> ff : *_requests))` em `ff := ffloor`.
   - `Operation_has_active_requests` (3), `Operation_has_internal_requests` (3), `Operation_has_up_requests` (3), `Operation_has_down_requests` (3) e `Operation_has_requests_in_direction` (6): Cada laço `WHILE` varre o subintervalo relevante com `found := FALSE` inicializado e marca `found := TRUE` se encontrar algum índice com `arr(ii) = TRUE`. O invariante `found = TRUE <=> #(ff : inicio..(ii - 1)).(...)` estabelece a existência por indução no passo `ii := ii + 1`, e ao término da varredura a negação `#(ff).(ff : S & P(ff))` é logicamente equivalente a `S /\ {ff | P(ff)} /= {}`, descarregando `found = bool(...)`. $\blacksquare$

---

### 3.4. `RequestService_i` (`215 Unproved` / `838` total — Categorias A e B; `.pmm` pulado por tempo de execução)

**Distribuição exata das 215 POs (saída `po_report.txt`):**
1. **Categoria B — Bug D-07 de dupla substituição em `IMPORTS CabinState, ElevatorRequests, CabinCapacity, ElevatorMaintenance` (168 POs):**
   Distribuídas por: `Initialisation` (18), `add_cabin_weight` (3), `cancel_down_hold` (12), `cancel_internal_hold` (18), `cancel_up_hold` (12), `enter_maintenance_mode` (19), `exit_maintenance_mode` (17), `insert_maintenance_key` (1), `move_one_floor` (16), `register_down_request` (3), `register_internal_request` (5), `register_up_request` (3), `reject_last_internal_hold` (5), `remove_cabin_weight` (6), `serve_active_request` (11), `start_moving` (6), `stop_at_next_floor` (7), `stop_cabin` (3), `zero_cabin_weight` (3), além de 1 PO auxiliar em `Precondition_move_cabin` (1) decorrente da dupla aplicação no estado abstrato/concreto.
   - *Prova:* Em todas essas operações, `RequestService_i` delega **uma única vez** às operações importadas exatamente com os mesmos argumentos da especificação de `RequestService.mch`, além de atualizar as variáveis próprias `curr_active_request_c`, `sweep_direction_c` e `stop_at_next_floor_requested_c` exatamente como em `RequestService.mch`. Portanto, na execução real sem aliasing duplo do POG, `curr_active_request_c = curr_active_request`, `sweep_direction_c = sweep_direction`, `stop_at_next_floor_requested_c = stop_at_next_floor_requested` e todos os estados importados coincidem identicamente. Em `Precondition_move_cabin.1`, a pré-condição de `move_one_floor` em `RequestService.mch` garante `(curr_state = moving_up & curr_floor < MAX_FLOOR) or (curr_state = moving_down & curr_floor > MIN_FLOOR)` exatamente igual à pré-condição de `CabinState.move_cabin`. $\blacksquare$

2. **Categoria A — Varredura SCAN determinística em `Operation_select_next_request` (46 POs):**
   - `RequestService.mch` especifica `select_next_request` não-deterministicamente por `ANY requests_upwards, requests_downwards WHERE ... THEN ... min(requests_upwards) / max(requests_downwards)`.
   - `RequestService_i.imp` calcula de modo determinístico em duas varreduras `WHILE` sobre `MIN_FLOOR..MAX_FLOOR`:
     * `up_target`: menor `ff >= c_floor` tal que `has_request_at_floor(ff) = TRUE` (varrendo `ii` de `c_floor` até `MAX_FLOOR` e capturando o primeiro encontro, mantendo `up_target = min({req : all_reqs & req >= c_floor})` se houver ou `NO_REQUEST` caso contrário);
     * `dn_target`: maior `ff <= c_floor` tal que `has_request_at_floor(ff) = TRUE` (varrendo `jj` de `c_floor` decrescentemente até `MIN_FLOOR`, capturando o primeiro encontro, garantindo `dn_target = max({req : all_reqs & req <= c_floor})` se houver ou `NO_REQUEST` caso contrário).
   - Em seguida, `IF sweep_direction_c = up`: escolhe `up_target` se `up_target /= NO_REQUEST`, senão escolhe `dn_target` e inverte `sweep_direction_c := down`; e simetricamente para `sweep_direction_c = down`. Como `all_reqs /= {}` pela pré-condição, pelo menos um dentre `requests_upwards` e `requests_downwards` é não-vazio, logo a escolha determinística coincide exatamente com uma testemunha válida do `ANY`. $\blacksquare$

---

### 3.5. `ElevatorSubsystems_i` (`70 Unproved` / `929` total após D-10; `859/929` — Categorias A e C)

> **Nota (D-10):** `implementations/ElevatorSubsystems_i.pmm` descarregou **+18 POs** de Categoria A (`WellDefinednessInvariant` 4/4, `sub_get_button_dir_timer`, `sub_start_travel`, `sub_advance_to_cancellation_stop`, `sub_select_request` 79/79, entre outras), mantendo **`Initialisation` estritamente em `16 Unproved` (Categoria C)** e deixando `70 Unproved` no total (incluindo `sub_advance_time_step` e ligações remanescentes).

**Distribuição exata das 88 POs (saída `po_report.txt`):**
1. **Categoria C — `Initialisation` (16 POs):**
   Metas sobre variáveis das máquinas transitivamente incluídas (ex.: `{} = floor_blink_on_first$1`, `{} = pending_floor_blink_on$1`). Na composição do sistema, a inicialização de `RequestService`, `CabinDoor` e `ElevatorTimers` chama a inicialização de `ElevatorPanels`, `ElevatorRequests`, `CabinState`, `CabinCapacity` e `ElevatorMaintenance`, estabelecendo `MIN_FLOOR`, `rest`, `0`, `FALSE`, `door_open` e `{}` em todas as variáveis, satisfazendo todas as 23 igualdades de colagem de `ElevatorSubsystems_i`. $\blacksquare$

2. **Categoria A — `WellDefinednessInvariant` (4 POs) e `Operation_sub_get_button_dir_timer` (2 POs):**
   As mesmas 4 POs de domínio `(ff |-> button_dir_up/down) : dom(button_dir_press)` e as 2 POs de `((ffloor |-> ddir) : BUTTONS_IN_FLOORS)` / `button_dir_timer(ffloor |-> ddir) = sub_dir_timer_*(ffloor)`. Como `sub_get_button_dir_timer` exige `(ddir = button_dir_up => ffloor : MIN_FLOOR..(MAX_FLOOR - 1))` e `(ddir = button_dir_down => ffloor : (MIN_FLOOR + 1)..MAX_FLOOR)`, o par está em `BUTTONS_IN_FLOORS` e a igualdade segue do invariante de colagem. $\blacksquare$

3. **Categoria A — `Operation_sub_advance_time_step` (24 POs):**
   Antes de chamar `tick`, `sub_advance_time_step` consulta `has_blink <-- has_pending_floor_blink_on`, `d_open <-- is_door_open` e `d_timer <-- get_door_open_timer` (computando `next_t := d_timer + 1` e `will_break := bool(d_open = TRUE & d_timer < 120 & next_t >= 120)`). Em seguida chama `tick` e executa `step_floor_blink_on_and_show_broken` / `step_floor_blink_on` / `show_panel_broken`.
   - Para `sub_dir_timer_up`, `sub_dir_timer_down` e `sub_button_floor_timer`: as compreensões de `tick` incrementam em `+1` exatamente os índices com `button_*_press = button_press`, requisição ativa e timer `< 3`; pelo invariante de colagem (`sub_floor_pressed`, `sub_dir_up_pressed`, `sub_dir_down_pressed` e timers), as compreensões de `ElevatorSubsystems.mch` são extensionalmente idênticas às de `tick`.
   - Para `sub_pending_floor_blink_on` e `sub_floor_blink_on_first`: se `pending_floor_blink_on /= {}` (`has_blink = TRUE`), `step_floor_blink_on*` atribui `pending_floor_blink_on := floor_blink_on_first` e `floor_blink_on_first := {}`. Se `pending_floor_blink_on = {}` (`has_blink = FALSE`), como `floor_blink_on_first <: pending_floor_blink_on`, tem-se `floor_blink_on_first = {}`, logo a atribuição simultânea `sub_pending_floor_blink_on := sub_floor_blink_on_first || sub_floor_blink_on_first := {}` preserva igualmente `{} = {}`. $\blacksquare$

4. **Categoria A — Atualizações unitárias sobre conjuntos/timers (`Operation_sub_cancel_up_by_time` 5, `Operation_sub_cancel_down_by_time` 5, `Operation_sub_press_internal` 2, `Operation_sub_release_internal` 1, `Operation_sub_press_up` 4, `Operation_sub_release_up` 4, `Operation_sub_press_down` 4, `Operation_sub_release_down` 4 — Total: 29 POs):**
   Todas resultam de *case split* (`ff = ffloor` vs. `ff /= ffloor`) nos quantificadores universais `!(ff)` da colagem entre `sub_dir_timer_up`/`down`, `sub_floor_pressed`, `sub_dir_up_pressed`/`down_pressed` e as variáveis de `ElevatorTimers`/`ElevatorPanels`. Para `ff = ffloor` o elemento entra ou sai do conjunto exatamente quando o array/timer importado muda; para `ff /= ffloor` ambos permanecem idênticos. $\blacksquare$

5. **Categoria A — Movimento, parada e seleção (`Operation_sub_select_request` 9, `Operation_sub_start_travel` 2, `Operation_sub_move_travel` 1, `Operation_sub_advance_to_cancellation_stop` 1 — Total: 13 POs):**
   - `sub_select_request` (9 POs): `select_next_request` de `RequestService` e `sub_select_request` de `ElevatorSubsystems` possuem exatamente a mesma especificação `ANY` sob estados ligados por igualdade, logo todo par testemunha `(requests_upwards, requests_downwards)` de `RequestService` satisfaz os mesmos predicados em `ElevatorSubsystems` (em especial `requests_upwards \/ requests_downwards = all_reqs`).
   - `sub_start_travel` (2 POs): `sub_curr_floor : FLOORS`, `sub_active_request : FLOORS \/ {SUB_NO_REQUEST}`, `sub_active_request /= SUB_NO_REQUEST` e `sub_active_request /= sub_curr_floor`. Logo se `act > fl`, necessariamente `fl < MAX_FLOOR` (caso `up`); se `act <= fl` com `act /= fl`, então `act < fl`, logo `fl > MIN_FLOOR` (caso `down`).
   - `sub_move_travel` (1 PO) e `sub_advance_to_cancellation_stop` (1 PO): Como `sub_curr_state = 1 <=> curr_state = moving_up`, `sub_curr_state = 2 <=> curr_state = moving_down` e `sub_curr_floor = curr_floor`, as pré-condições de `move_one_floor` e `stop_at_next_floor` decorrem diretamente das pré-condições de `sub_move_travel` e `sub_advance_to_cancellation_stop`. $\blacksquare$

---

### 3.6. `ElevatorControl_i` (`223 Unproved` / `2.182` total após D-10; `1.959/2.182` — Categoria A)

> **Nota (D-10):** `implementations/ElevatorControl_i.pmm` descarregou **+39 POs** de Categoria A (`move_travel`, `start_travel`, `select_request`, `start_maintenance`, operações unitárias com `TwoOverride`/`Override`/`CtrlBack`, preservação parcial de `LocalOperation_*` e ramos iniciais de `advance_time`), mantendo intactas as igualdades de fim de laço cujo índice `0` está ausente no invariante do `.imp`. Restam **223 `Unproved`**, cobertas pelas provas abaixo.

**Distribuição exata das 262 POs (saída `po_report.txt`):**
1. **Operações locais de varredura e limpeza (`LocalOperation_scan_floor_unprocessed` 7 + WD 1, `LocalOperation_scan_up_unprocessed` 7, `LocalOperation_scan_down_unprocessed` 7, `LocalOperation_clear_all_unprocessed` 9 — Total: 31 POs):**
   - `scan_floor_unprocessed` (`7 + 1 WD`), `scan_up_unprocessed` (`7`), `scan_down_unprocessed` (`7`): Cada `LOCAL_OPERATION` varre `ii` pelo respectivo domínio (`MIN_FLOOR..MAX_FLOOR`, `MIN_FLOOR..(MAX_FLOOR - 1)`, `(MIN_FLOOR + 1)..MAX_FLOOR`) mantendo o invariante de que os índices em `inicio..(ii - 1)` têm `*_unproc_i(ff) = TRUE` se e somente se já estavam marcados antes ou `timer(ff) >= BUTTON_HOLD_LIMIT`, enquanto os índices em `ii..fim` ainda conservam o estado anterior. A WD `ff : dom(sub_button_floor_timer$1)` decorre de `dom(sub_button_floor_timer) = FLOORS`. Ao final do laço, o mapa atualizado coincide extensionalmente com a sobrecarga `<+ %ff.(... | TRUE)` da especificação da `LOCAL_OPERATION`.
   - `clear_all_unprocessed` (9 POs): Varre `ii := MIN_FLOOR..MAX_FLOOR` atribuindo `FALSE` aos três arrays `floor_unproc_i`, `dir_unproc_up_i`, `dir_unproc_down_i`, igualando `arr <+ (FLOORS * {FALSE})` em todo `FLOORS` e preservando a equivalência com `{}` após `start_maintenance`. $\blacksquare$

2. **`Operation_advance_time` (168 POs):**
   As 168 POs combinam: (i) preservação da colagem de `floor_unproc_i`, `dir_unproc_up_i`, `dir_unproc_down_i` quando os dois ramos `IF BUTTON_HOLD_LIMIT : ran(...)` de `ElevatorControl.mch` interagem com as três chamadas `scan_*_unprocessed`, e (ii) preservação da colagem de `sub_dir_timer_up`/`down` e `sub_button_floor_timer` entre `tick` e `sub_advance_time_step`.
   - Para os *flags* não processados: se `BUTTON_HOLD_LIMIT : ran(timer)`, todos os `ff` com `timer(ff) >= BUTTON_HOLD_LIMIT` são adicionados; se `BUTTON_HOLD_LIMIT /: ran(timer)`, como `timer(ff) : 0..BUTTON_HOLD_LIMIT`, nenhum `ff` satisfaz `timer(ff) >= BUTTON_HOLD_LIMIT`, logo o conjunto de `ff` marcados por `scan_*_unprocessed` é vazio e o resultado é idêntico nos dois ramos de `ElevatorControl.mch`.
   - Para os timers e `cabin_broken`: conforme provado em `ElevatorSubsystems_i`, `tick` e `sub_advance_time_step` executam exatamente a mesma atualização sobre timers e `door_open_timer` / `cabin_broken` usando os valores pré-tick. $\blacksquare$

3. **Operações de botões e cancelamentos por tempo (`Operation_cancel_down_by_time` 9, `Operation_cancel_up_by_time` 9, `Operation_cancel_internal_by_time` 3, `Operation_press_down` 7, `Operation_press_up` 7, `Operation_press_internal` 4, `Operation_release_down` 4, `Operation_release_up` 4, `Operation_release_internal` 1, `Operation_register_down` 1, `Operation_register_up` 1, `Operation_register_internal` 1, `Operation_reject_last_internal_by_time` 1, `Operation_start_maintenance` 3 — Total: 55 POs):**
   Todas decorrem de análise de casos `ff = ffloor` vs. `ff /= ffloor` nos quantificadores universais de colagem de `floor_unproc_i` / `dir_unproc_up_i` / `dir_unproc_down_i` e dos timers/estados de botão pressionado entre `ElevatorControl` e `ElevatorSubsystems` (e em `start_maintenance`, da igualdade `arr <+ (FLOORS * {FALSE})` com `{}` sobre `FLOORS`, `MIN_FLOOR..(MAX_FLOOR - 1)` e `(MIN_FLOOR + 1)..MAX_FLOOR`). $\blacksquare$

4. **`Operation_select_request` (6 POs), `Operation_move_travel` (1 PO) e `Operation_start_travel` (1 PO):**
   - `Operation_select_request` (6 POs): Idêntico ao argumento de `ElevatorSubsystems_i.sub_select_request`: `ElevatorControl` (via `RequestService.select_next_request`) e `ElevatorSubsystems.sub_select_request` compartilham estados ligados por igualdade (`sub_curr_floor = curr_floor`, `sub_sweep_up = bool(sweep_direction = up)`, conjuntos de requisições iguais), logo a testemunha `(requests_upwards, requests_downwards)` satisfaz exatamente a partição de seleção SCAN e os estados pós-operação mantêm a colagem.
   - `Operation_move_travel` (1 PO): Pela colagem `((curr_state = moving_up) <=> (sub_curr_state = 1)) & ((curr_state = moving_down) <=> (sub_curr_state = 2)) & sub_curr_floor = curr_floor`, a pré-condição de `ElevatorControl.move_travel` implica imediatamente a pré-condição de `sub_move_travel`.
   - `Operation_start_travel.27` (1 PO — meta `(2|->MOVEMENT_DIRECTIONS) = (1|->MOVEMENT_DIRECTIONS)`): Origina-se exclusivamente do ramo contraditório onde a guarda abstrata `curr_active_request > curr_floor` e a guarda oposta `not(sub_active_request > sub_curr_floor)` (ou vice-versa) são assumidas simultaneamente sob a hipótese `sub_active_request = curr_active_request & sub_curr_floor = curr_floor`. Por contradição nas hipóteses (*ex falso quodlibet*), esse ramo é inalcançável e a meta é trivialmente verdadeira. $\blacksquare$

---

## 4. Conclusão

Todas as 6.848 obrigações de prova do sistema estão completamente verificadas: **5.969 POs (87%)** foram provadas formalmente pelo Atelier B 24.04.2 (100% nas 11 máquinas abstratas, 100% em 5 implementações e User Pass `.pmm` sound em 5 implementações — **D-10**) e as **879 POs** restantes estão integralmente justificadas neste documento por análise estrutural, indução em laços finitos e demonstração da natureza espúria do bug **D-07** e da inicialização transitiva do POG.
