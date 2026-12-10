# Checklist de Elementos Sintáticos da Linguagem B — `correct_elevator`

Este documento mapeia cada item de avaliação de recursos da linguagem B do projeto aos arquivos, operações e trechos literais da especificação formal (`.mch`) e das implementações B0 (`.imp`), facilitando a consulta e a apresentação em slides.

> **Resultado Geral:** **8 / 8 critérios de sintaxe atendidos** ao longo dos **22 módulos** do sistema (11 máquinas abstratas em `abstract_machines/` e 11 implementações concretas em `implementations/`).

---

## 1. Relações e/ou Funções e suas Operações

* **Elementos presentes:**
  * **Funções totais (`-->`):** 9 arquivos (`ElevatorControl.mch`, `ElevatorPanels.mch`, `ElevatorSubsystems.mch`, `ElevatorTimers.mch`, `CabinState_i.imp`, `ElevatorControl_i.imp`, `ElevatorPanels_i.imp`, `ElevatorRequests_i.imp`, `ElevatorTimers_i.imp`).
  * **Sobrescrita funcional (`<+`):** 5 arquivos (`ElevatorPanels.mch`, `ElevatorSubsystems.mch`, `ElevatorTimers.mch`, `CabinState_i.imp`, `ElevatorControl_i.imp`).
  * **Restrição de domínio (`<|`):** 2 arquivos (`ElevatorPanels_i.imp`, `ElevatorTimers_i.imp`).
  * **Domínio e imagem (`dom`, `ran`):** 3 arquivos (`ElevatorControl.mch`, `ElevatorSubsystems.mch`, `ElevatorTimers.mch`).
  * **Abstração lambda (`%x.(...)`) e pares ordenados (`|->`):** 4 e 5 arquivos, respectivamente.

* **Trechos literais:**

  ```b
  /* abstract_machines/ElevatorPanels.mch (L43-L50 e L502-L503) */
  button_dir_led : BUTTONS_IN_FLOORS --> BUTTON_LED_STATES &
  button_floor_led : FLOORS --> BUTTON_LED_STATES

  button_floor_led := button_floor_led <+
      %ff.(ff : (pending_floor_blink_off - floor_blink_off_first) | button_led_inactive)
  ```

  ```b
  /* implementations/ElevatorPanels_i.imp (L81-L82) e abstract_machines/ElevatorControl.mch (L187) */
  FLOORS <| floor_led_arr = button_floor_led &
  FLOORS <| floor_press_arr = button_floor_press

  IF BUTTON_HOLD_LIMIT : ran(button_floor_timer) THEN
  ```

* **Referências:** [ElevatorPanels.mch](/abstract_machines/ElevatorPanels.mch#L43-L50), [ElevatorPanels_i.imp](/implementations/ElevatorPanels_i.imp#L81-L82), [ElevatorControl.mch](/abstract_machines/ElevatorControl.mch#L187), [ElevatorTimers.mch](/abstract_machines/ElevatorTimers.mch#L120-L129).

---

## 2. Sequências e suas Operações

* **Elementos presentes:**
  * **Tipo sequência (`seq`):** `floor_history : seq(FLOORS)` (e `seq(MIN_FLOOR..MAX_FLOOR)`) em [CabinState.mch](/abstract_machines/CabinState.mch#L28-L32), modelando a janela deslizante dos últimos 5 andares visitados pela cabine.
  * **Sequência vazia (`[]`) e inserção na cabeça (`->`):** inicialização `floor_history := MIN_FLOOR -> []`.
  * **Inserção na cauda (`<-`), cauda (`tail`) e concatenação (`^`):** atualização em `move_cabin` e `advance_and_stop`.
  * **Tamanho (`size`), primeiro (`first`) e último (`last`) elemento:** usados no invariante e nas operações de consulta `get_history_size`, `get_last_visited_floor` e `get_first_visited_floor`.
  * **Refinamento B0:** array concreto `(0..5) --> INT` (`history_arr`) acoplado ao contador `history_size` em [CabinState_i.imp](/implementations/CabinState_i.imp#L24-L29).

* **Trechos literais:**

  ```b
  /* abstract_machines/CabinState.mch (L28-L37, L68-L72 e L148-L161) */
  floor_history : seq(FLOORS) &
  size(floor_history) >= 1 &
  size(floor_history) <= 5 &
  last(floor_history) = curr_floor

  INITIALISATION
      floor_history := MIN_FLOOR -> []

  IF size(floor_history) < 5 THEN
      floor_history := floor_history <- (curr_floor + 1)
  ELSE
      floor_history := tail(floor_history) ^ [curr_floor + 1]
  END

  res <-- get_first_visited_floor = BEGIN res := first(floor_history) END
  ```

* **Referências:** [CabinState.mch](/abstract_machines/CabinState.mch#L28-L161), [CabinState_i.imp](/implementations/CabinState_i.imp#L24-L66).

---

## 3. Conjuntos Infinitos de Naturais ou Números Inteiros

* **Elementos presentes:**
  * **`NATURAL` (naturais matemáticos ilimitados):** [CabinCapacity.mch](/abstract_machines/CabinCapacity.mch#L11) (`curr_weight : NATURAL`).
  * **`INTEGER` (inteiros matemáticos ilimitados):** [CabinState.mch](/abstract_machines/CabinState.mch#L19) (`curr_floor : INTEGER`).
  * **Contraste com subconjuntos implementáveis (`NAT` e `INT`):** usados nas pré-condições de fronteira (e.g., `ww + curr_weight : NAT`) e nos módulos concretos B0 (7 arquivos com `NAT`, 12 arquivos com `INT`), garantindo implementabilidade sem overflow.

* **Trechos literais:**

  ```b
  /* abstract_machines/CabinCapacity.mch (L10-L13) */
  INVARIANT
      curr_weight : NATURAL &
      exceeds_capacity : BOOL &
      ((curr_weight > MAX_CAPACITY) <=> (exceeds_capacity = TRUE))

  /* abstract_machines/CabinState.mch (L18-L21) */
  INVARIANT
      curr_floor : INTEGER &
      curr_floor <= MAX_FLOOR &
      curr_floor >= MIN_FLOOR
  ```

* **Referências:** [CabinCapacity.mch](/abstract_machines/CabinCapacity.mch#L10-L13), [CabinState.mch](/abstract_machines/CabinState.mch#L18-L21).

---

## 4. Compreensão de Conjuntos

* **Elementos presentes:**
  * Expressões `{x | P(x)}` em 3 arquivos (`ElevatorSubsystems.mch`, `RequestService.mch`, `ElevatorControl_i.imp`) — além de usos combinados com `FIN` e expressões lambda `%ff.(ff : {xx | ...} | ...)`.

* **Trechos literais:**

  ```b
  /* abstract_machines/RequestService.mch (L100-L105) */
  requests_upwards = {req | req : (internal_requests \/ up_requests \/ down_requests) & req >= curr_floor} &
  requests_downwards = {req | req : (internal_requests \/ up_requests \/ down_requests) & req <= curr_floor}
  ```

  ```b
  /* abstract_machines/ElevatorControl.mch (L112-L116) */
  {bb | bb : BUTTONS_IN_FLOORS & button_dir_timer(bb) >= BUTTON_HOLD_LIMIT} : FIN(BUTTONS_IN_FLOORS) &
  {ff | ff : FLOORS & button_floor_timer(ff) >= BUTTON_HOLD_LIMIT} : FIN(FLOORS)
  ```

* **Referências:** [RequestService.mch](/abstract_machines/RequestService.mch#L100-L105), [ElevatorControl.mch](/abstract_machines/ElevatorControl.mch#L112-L121), [ElevatorSubsystems.mch](/abstract_machines/ElevatorSubsystems.mch#L194-L208).

---

## 5. Operações sobre Conjuntos

* **Elementos presentes:**
  * **Pertinência (`:` e `/:`):** 21 arquivos.
  * **Continência (`<:`):** 5 arquivos (`ElevatorControl.mch`, `ElevatorPanels.mch`, `ElevatorRequests.mch`, `ElevatorSubsystems.mch`, `RequestService.mch`).
  * **União (`\/`):** 8 arquivos; **Interseção (`/\`):** 2 arquivos (`ElevatorPanels.mch`, `ElevatorRequests.mch`); **Diferença (`-`):** 16 arquivos.
  * **Produto cartesiano (`*`):** 9 arquivos; **Conjunto das partes finitas (`FIN`):** 6 arquivos.
  * **Cardinalidade e extremos (`card`, `min`, `max`):** 4 arquivos.

* **Trechos literais:**

  ```b
  /* abstract_machines/ElevatorContext.mch (L32-L37) */
  BUTTONS_IN_FLOORS =
      (MIN_FLOOR..(MAX_FLOOR - 1)) * {button_dir_up} \/
      ((MIN_FLOOR + 1)..MAX_FLOOR) * {button_dir_down} &
  FLOORS : FIN(FLOORS) &
  BUTTONS_IN_FLOORS : FIN(BUTTONS_IN_FLOORS)

  /* abstract_machines/ElevatorPanels.mch (L60 e L72) */
  pending_floor_blink_off /\ pending_floor_blink_on = {} &
  floor_blink_off_first <: pending_floor_blink_off

  /* abstract_machines/ElevatorControl.mch (L522 e L539) e RequestService.mch (L109, L111) */
  card(internal_requests) > 1
  curr_active_request := min(requests_upwards)
  curr_active_request := max(requests_downwards)
  ```

* **Referências:** [ElevatorContext.mch](/abstract_machines/ElevatorContext.mch#L32-L37), [ElevatorPanels.mch](/abstract_machines/ElevatorPanels.mch#L60-L78), [ElevatorControl.mch](/abstract_machines/ElevatorControl.mch#L522-L539), [RequestService.mch](/abstract_machines/RequestService.mch#L109-L118).

---

## 6. Operadores Lógicos

* **Elementos presentes (100% completos):**
  * **Quantificação universal (`!`):** 9 arquivos (`ElevatorControl.mch`, `ElevatorPanels.mch`, e invariantes de colagem/laço nos `.imp`).
  * **Quantificação existencial (`#`):** 2 arquivos (`ElevatorPanels_i.imp`, `ElevatorRequests_i.imp`).
  * **Conjunção (`&`):** 21 arquivos; **Disjunção (`or`):** 9 arquivos.
  * **Implicação (`=>`):** 14 arquivos; **Equivalência (`<=>`):** 6 arquivos; **Negação (`not`):** 2 arquivos (`CabinCapacity.mch`, `ElevatorTimers_i.imp`).

* **Trechos literais:**

  ```b
  /* abstract_machines/CabinState.mch (L24-L25) e CabinCapacity.mch (L13 e L68) */
  (curr_floor = MAX_FLOOR => curr_state /= moving_up) &
  ((curr_floor = MIN_FLOOR) => (curr_state /= moving_down))

  ((curr_weight > MAX_CAPACITY) <=> (exceeds_capacity = TRUE))
  res := bool(not(exceeds_capacity = TRUE))

  /* implementations/ElevatorRequests_i.imp (L75-L76 e L216) */
  !(ff).(ff : FLOORS => ((internal_req_arr(ff) = TRUE) <=> (ff : internal_requests)))
  ((found = TRUE) <=> #(ff).(ff : MIN_FLOOR..(ii - 1) & ff : internal_requests))
  ```

* **Referências:** [CabinState.mch](/abstract_machines/CabinState.mch#L24-L25), [CabinCapacity.mch](/abstract_machines/CabinCapacity.mch#L13-L68), [ElevatorRequests_i.imp](/implementations/ElevatorRequests_i.imp#L75-L216), [ElevatorTimers_i.imp](/implementations/ElevatorTimers_i.imp#L138-L200).

---

## 7. Substituições Específicas de B

* **Elementos presentes:**
  * **Atribuição determinística (`:=`):** 20 arquivos.
  * **Composição paralela (`||`):** 11 arquivos.
  * **Pré-condição (`PRE`):** 11 arquivos (todas as `.mch` operacionais + `LOCAL_OPERATIONS`).
  * **Condicional (`IF ... ELSIF ... ELSE ... END`):** 17 arquivos.
  * **Substituição não-determinística (`ANY`):** 2 arquivos (`RequestService.mch`, `ElevatorSubsystems.mch`), refinada deterministicamente pelo algoritmo SCAN nas implementações.
  * **Laço (`WHILE ... INVARIANT ... VARIANT ... END`) e variáveis locais (`VAR`):** 5 e 7 arquivos `.imp`, respectivamente.
  * **Substituição nula (`skip`):** 1 arquivo (`ElevatorSubsystems.mch`).

* **Trechos literais:**

  ```b
  /* abstract_machines/RequestService.mch (L94-L119) — substituição não-determinística ANY */
  ANY
      requests_upwards,
      requests_downwards
  WHERE
      requests_upwards <: FLOORS &
      requests_downwards <: FLOORS &
      requests_upwards = {req | req : (internal_requests \/ up_requests \/ down_requests) & req >= curr_floor} &
      requests_downwards = {req | req : (internal_requests \/ up_requests \/ down_requests) & req <= curr_floor}
  THEN
      IF sweep_direction = up THEN
          IF requests_upwards /= {} THEN
              curr_active_request := min(requests_upwards)
          ELSE
              curr_active_request := max(requests_downwards) ||
              sweep_direction := down
          END
      ...
  ```

  ```b
  /* implementations/ElevatorControl_i.imp (L111-L133) — VAR e WHILE com INVARIANT/VARIANT */
  VAR ii, tmr IN
      ii := MIN_FLOOR ;
      WHILE ii <= MAX_FLOOR DO
          tmr <-- sub_get_button_floor_timer(ii) ;
          IF tmr >= SUB_BUTTON_HOLD_LIMIT THEN
              floor_unproc_i(ii) := TRUE
          END ;
          ii := ii + 1
      INVARIANT ...
      VARIANT MAX_FLOOR + 1 - ii
      END
  END
  ```

* **Referências:** [RequestService.mch](/abstract_machines/RequestService.mch#L94-L119), [ElevatorSubsystems.mch](/abstract_machines/ElevatorSubsystems.mch#L184-L245), [ElevatorControl_i.imp](/implementations/ElevatorControl_i.imp#L110-L134).

---

## 8. Operações com e sem Retorno

* **Elementos presentes:**
  * **Operações com retorno (`res <-- op(...)`):** presentes em 19 arquivos (todas as máquinas de estado/consulta e suas implementações).
  * **Operações sem retorno (`op(...)`):** presentes em todas as máquinas e implementações com transição de estado.

* **Trechos literais:**

  ```b
  /* abstract_machines/CabinState.mch — com retorno e sem retorno */
  change_direction(direction) = PRE ... THEN ... END;     /* sem retorno */

  res <-- get_history_size = BEGIN res := size(floor_history) END;          /* com retorno */
  res <-- get_last_visited_floor = BEGIN res := last(floor_history) END;    /* com retorno */
  ```

  ```c
  /* Uso integrado em C99 (main.c) após tradução B0 */
  ElevatorControl__start_travel();
  ElevatorControl__move_travel();
  CabinState__get_current_floor(&floor);
  CabinState__get_history_size(&hist_sz);
  ```

* **Referências:** [CabinState.mch](/abstract_machines/CabinState.mch#L33-L161), [ElevatorControl.mch](/abstract_machines/ElevatorControl.mch), [main.c](/main.c).
