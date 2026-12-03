*This project has been created as part of the 42 curriculum by hfandino.*

# Codexion

Domina la carrera por los recursos antes de que la fecha límite te domine a ti.

## Descripción

Codexion es una simulación de concurrencia escrita en C con POSIX Threads. Un grupo de **coders** comparte un número limitado de **dongles**: hay un dongle entre cada pareja de coders vecinos, y cada coder necesita **dos dongles distintos** para compilar.

Cada coder se ejecuta en su propio hilo y alterna tres actividades: **compilar**, **depurar** (*debugging*) y **refactorizar** (*refactoring*). Durante la compilación mantiene reservados ambos dongles; al finalizar los libera y estos entran en un periodo de **cooldown**. Un monitor independiente controla el tiempo transcurrido desde el inicio de la última compilación de cada coder y detecta su agotamiento (*burnout*).

El acceso a los dongles se coordina mediante un planificador centralizado y una **cola de prioridad implementada como heap**, con dos políticas:

- **FIFO (First In, First Out):** prioridad para la solicitud que entró primero en la cola, mediante un número de secuencia creciente.
- **EDF (Earliest Deadline First):** prioridad para la solicitud cuyo deadline sea anterior; `deadline = last_compile_start + time_to_burnout`. En caso de empate, se utiliza la secuencia de llegada.

La simulación termina cuando un coder se agota o cuando todos han alcanzado el número requerido de compilaciones. El objetivo es coordinar recursos compartidos sin condiciones de carrera, evitar interbloqueos y respetar las prioridades y límites temporales.

## Instrucciones

### Requisitos

- Compilador de C (`cc`) y entorno con POSIX Threads.
- `make`.

No se utiliza `libft`.

### Compilación

Desde la raíz del repositorio:

```sh
cd coders
make
```

El Makefile utiliza `cc -Wall -Wextra -Werror -pthread` y proporciona estas reglas:

| Comando | Función |
| --- | --- |
| `make` o `make all` | Genera el ejecutable `codexion`. |
| `make clean` | Elimina los archivos objeto. |
| `make fclean` | Elimina los objetos y el ejecutable. |
| `make re` | Reconstruye todo el proyecto. |

### Ejecución

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

Los ocho argumentos son obligatorios:

| Argumento | Significado |
| --- | --- |
| `number_of_coders` | Número de coders e igual número de dongles. |
| `time_to_burnout` | Tiempo máximo, en ms, desde el inicio de la última compilación (o desde el comienzo de la simulación) hasta el siguiente inicio de compilación. |
| `time_to_compile` | Duración de la compilación, en ms; requiere dos dongles. |
| `time_to_debug` | Duración del debugging, en ms. |
| `time_to_refactor` | Duración del refactoring, en ms. |
| `number_of_compiles_required` | Compilaciones mínimas por coder para terminar correctamente la simulación. |
| `dongle_cooldown` | Tiempo, en ms, que un dongle permanece indisponible tras su liberación. |
| `scheduler` | `fifo` o `edf`, exactamente en minúsculas. |

Ejemplo:

```sh
./codexion 5 2000 20 10 10 3 5 edf
```

Los eventos se muestran con el formato obligatorio `timestamp_en_ms id_del_coder mensaje`:

```text
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
20 1 is debugging
30 1 is refactoring
```

Los mensajes posibles son `has taken a dongle`, `is compiling`, `is debugging`, `is refactoring` y `burned out`. El ejemplo ilustra el formato; el orden concreto depende de la planificación de los hilos.

## Blocking cases handled

- **Prevención de interbloqueos (*deadlocks*):** los dongles se reservan por pares y se adquieren sus mutexes en orden ascendente de índice. Este orden evita una espera circular entre las operaciones que utilizan esos mismos mutexes. El mutex general serializa las modificaciones del scheduler.
- **Condiciones de Coffman:** la solución evita una situación de *hold-and-wait* de dongles —no concede una reserva parcial a un coder— y rompe la posibilidad de espera circular de mutexes mediante un orden de adquisición consistente. La exclusión mutua sigue siendo necesaria para proteger los recursos; no se presupone que los mutexes puedan ser expropiados.
- **Contención y prioridades:** el planificador verifica la disponibilidad de ambos dongles y el solapamiento con solicitudes pendientes de mayor prioridad antes de conceder una petición. La solicitud no se elimina del heap ni se marca como concedida hasta confirmar la reserva.
- **Inanición (*starvation*):** FIFO y EDF establecen un criterio explícito de prioridad, con desempate determinista para EDF. Esto reduce las decisiones arbitrarias, pero **no constituye una garantía general de ausencia de inanición** bajo todos los parámetros o patrones de contención; los deadlines pueden hacer que una simulación no sea viable.
- **Cooldown:** cada dongle conserva `last_release_ms` y `in_use`. La disponibilidad exige que el dongle esté libre y que se haya cumplido `now - last_release_ms >= dongle_cooldown`.
- **Detección de burnout:** un hilo monitor independiente calcula el deadline de cada coder a partir de `compile_start + time_to_burnout`. El subject exige notificar el burnout dentro de los 10 ms posteriores a su instante real. Esta restricción se ha ensayado, pero las mediciones de prueba no son una garantía absoluta bajo cualquier carga del sistema.
- **Serialización del log:** las escrituras de eventos están coordinadas con el mutex compartido para impedir que los mensajes de distintos hilos se mezclen.
- **Parada coordinada:** el estado `finish` se comparte bajo mutex y se comunica a los hilos que esperan mediante `pthread_cond_broadcast()`. También se contemplan rutas de limpieza ante fallos de inicialización y creación parcial de hilos.

## Thread synchronization mechanisms

### Hilos y estado compartido

`pthread_create()` crea un hilo por coder y otro para el monitor. `pthread_join()` se utiliza para esperar su terminación antes de la limpieza habitual. Cada coder mantiene su identificador, contador de compilaciones y referencia temporal; todos acceden a una estructura de simulación compartida.

### `pthread_mutex_t`

El mutex general `sim->mutex` protege el estado del planificador (heap y concesiones), la bandera de finalización, las referencias temporales compartidas y los cambios de estado que afectan a otros hilos. Cada dongle también tiene un mutex propio para sus campos `in_use` y `last_release_ms`.

**Ejemplo de exclusión mutua:** dos coders que compiten por un mismo dongle no pueden reservarlo simultáneamente. El scheduler comprueba y modifica la disponibilidad dentro de secciones críticas; la reserva se realiza para los dos dongles o no se concede.

### `pthread_cond_t` y espera temporizada

Los coders que esperan una concesión utilizan una variable de condición compartida, `sim->cond`, asociada a `sim->mutex`. `pthread_cond_timedwait()` libera temporalmente el mutex mientras espera y lo vuelve a adquirir antes de regresar. Los hilos vuelven a comprobar su estado porque un despertar no equivale por sí solo a una concesión.

El scheduler ejecuta `pthread_cond_broadcast()` cuando concede recursos; también se notifica a los hilos en una parada global. La espera temporizada permite reevaluar periódicamente la disponibilidad y los cooldowns, incluso si no llega una nueva notificación.

### Comunicación segura con el monitor

El monitor inspecciona el estado de cada coder bajo el mutex general. Cuando detecta burnout, registra el evento y activa la finalización de la simulación. Los coders comprueban `finish` bajo la misma sincronización, evitando lecturas y escrituras concurrentes no protegidas de esa bandera.

### Orden de adquisición y liberación

Las operaciones que combinan dos dongles ordenan sus índices antes de adquirir los mutexes individuales y los liberan después de actualizar el estado. Esto establece un orden común entre hilos y reduce el riesgo de interbloqueo. Los cambios de concesión del heap y el indicador `granted` se coordinan bajo `sim->mutex`.

## Recursos

- **Subject oficial de Codexion (42):** requisitos, formato de entrada y salida, restricciones y criterios de evaluación.
- **POSIX Threads / manuales del sistema:** `pthread_create(3)`, `pthread_join(3)`, `pthread_mutex_lock(3)`, `pthread_cond_timedwait(3)` y `pthread_cond_broadcast(3)` para comprender creación, sincronización y comunicación entre hilos.
- **`gettimeofday(2)` y `usleep(3)`:** medición del tiempo y esperas breves.
- **GNU Make:** reglas, dependencias, recompilación incremental y objetivos `all`, `clean`, `fclean` y `re`.
- **Valgrind:** herramientas Memcheck, DRD y Helgrind para revisar memoria y comportamiento concurrente.
- **Algoritmos y estructuras:** colas de prioridad mediante heap binario y políticas de planificación FIFO/EDF.

### Uso de inteligencia artificial

Durante el desarrollo se utilizó **ChatGPT** para estudiar conceptos de concurrencia (hilos, mutexes, condiciones y planificación), revisar implementaciones, proponer y corregir código, analizar errores, preparar el Makefile, diseñar pruebas unitarias y de inyección de fallos, interpretar resultados de Valgrind y redactar documentación.

La IA también generó **fragmentos y funciones completas** que se integraron y probaron en el proyecto; su uso no se limitó a consultas teóricas. La comprensión de esas decisiones y la responsabilidad sobre el código entregado corresponden al autor.

## Pruebas realizadas

Se han ejecutado pruebas funcionales de FIFO/EDF, contención, cooldown y burnout; verificaciones de Norminette y Makefile; y ejecuciones con Valgrind Memcheck y DRD. También se ensayaron fallos simulados del reloj, `malloc()`, inicialización de mutexes y variables de condición, y creación de hilos.

Los resultados favorables corresponden a los escenarios ejecutados: no constituyen una prueba formal de todas las intercalaciones concurrentes. Se investigaron advertencias de Helgrind relacionadas con variables de condición; algunas se reprodujeron en un ejemplo mínimo independiente. El tratamiento de fallos auténticos de `pthread_join()` que no hayan esperado al hilo sigue siendo un caso excepcional no completamente verificado.
