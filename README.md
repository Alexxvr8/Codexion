*This project has been created as part of the 42 curriculum by alvicent.*

# Codexion

## Description

Codexion is a concurrency simulation in C, a variant of the classic *dining
philosophers* problem. `N` coders sit around a circular table and share `N`
USB dongles, one between each pair of neighbours. To **compile**, a coder needs
both of its dongles at the same time; after compiling it releases them and
**debugs**, then **refactors**, and the cycle starts again.

Each coder is a POSIX thread. A separate **monitor** thread stops the simulation
as soon as a coder **burns out** (it did not *start* compiling within
`time_to_burnout` ms of the start of its previous compile, or of the
simulation) or when every coder has compiled at least
`number_of_compiles_required` times.

On top of the classic problem, Codexion adds:

- a **cooldown**: a released dongle cannot be taken again for
  `dongle_cooldown` ms;
- a mandatory **arbiter** for every dongle, with two policies:
  - `fifo`: dongles are granted in order of request;
  - `edf` (*Earliest Deadline First*): the coder closest to burning out goes
    first (deadline = `last_compile_start + time_to_burnout`);
- a hand-written **priority queue (binary min-heap)** per dongle that
  implements both policies.

Goals: no deadlock, no data race, no leak, no starvation, a burnout reported
within 10 ms, and no burnout at all under `edf` whenever the parameters are
feasible.

## Instructions

### Build

```sh
cd coders
make        # builds ./codexion (flags: -Wall -Wextra -Werror -pthread)
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

### Run

```sh
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug \
           time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Meaning |
|---|---|
| `number_of_coders` | Coders and dongles at the table (at least 1). |
| `time_to_burnout` | Max ms between two compile starts. |
| `time_to_compile` | Duration of a compile, in ms (needs both dongles). |
| `time_to_debug` | Duration of debugging, in ms. |
| `time_to_refactor` | Duration of refactoring, in ms. |
| `number_of_compiles_required` | The simulation ends when every coder reached it. `0` ends it immediately. |
| `dongle_cooldown` | Ms a released dongle stays unavailable. |
| `scheduler` | `fifo` or `edf`, exactly. |

All numbers must be plain non-negative integers (digits only, up to
`INT_MAX`). Any invalid input prints `ERROR: <reason>` on stderr, prints nothing
on stdout and exits with status `1`. A configuration that cannot survive (e.g.
`time_to_burnout < time_to_compile`) is valid input: it simply ends with a
burnout.

### Output

One line per state change, serialized and in time order:

```
<timestamp_ms> <coder_id> has taken a dongle
<timestamp_ms> <coder_id> is compiling
<timestamp_ms> <coder_id> is debugging
<timestamp_ms> <coder_id> is refactoring
<timestamp_ms> <coder_id> burned out
```

Every `is compiling` follows two `has taken a dongle` of the same coder, and
nothing is printed after `burned out`.

### Examples

```sh
./codexion 5 800 200 100 100 3 0 fifo   # everybody finishes 3 compiles
./codexion 4 410 200 100 100 5 0 edf    # tight but feasible: nobody burns out
./codexion 2 1000 100 100 100 3 300 edf # 300 ms between a release and a take
./codexion 1 800 200 100 100 3 0 fifo   # one dongle only: burns out at 800
./codexion 4 310 200 100 100 5 0 edf    # not feasible: someone burns out
```

### Project layout

```
coders/
├── Makefile
├── codexion.h     types, macros and prototypes
├── main.c         parse -> init -> start threads -> join -> cleanup
├── parse.c        argument validation
├── init.c         builds the simulation (all-or-nothing)
├── threads.c      starts and joins the coder and monitor threads
├── time.c         clock, precise sleep, timespec conversion
├── log.c          serialized output and errors
├── heap.c         priority queue: init, free, push, pop, remove
├── heap_utils.c   heap internals: compare, swap, sift up/down, peek
├── scheduler.c    builds a request (FIFO ticket or EDF deadline)
├── dongle.c       single-dongle operations: check, wait, release
├── acquire.c      takes both dongles at once
├── coder.c        coder thread: compile, debug, refactor
├── monitor.c      monitor thread: burnout and end detection, stop
└── cleanup.c      destroys and frees everything
```

## Blocking cases handled

**Deadlock (Coffman conditions).** A deadlock needs four conditions at once:
mutual exclusion, hold and wait, no preemption and circular wait. Codexion
breaks **hold and wait**: a coder takes **both dongles at once or none**
(`acquire.c`). It never keeps one dongle while waiting for the other, so no
coder can block another while not compiling. To check and take both, the two
dongle mutexes are locked only briefly and always in the same global order
(lower address first), so locking them cannot deadlock either. The only other nested
locks always follow a fixed order (`dongle -> stop`, `log -> stop`), and
`set_stop()` never holds two mutexes at once.

**Why not just a lock order on the dongles.** Taking dongles one by one in a
global order also avoids deadlock, but a coder then holds its first dongle
while waiting for the second. This builds waiting chains (coder 1 holds dongle
0 and waits for dongle 1, held by coder 2 waiting for dongle 2...), and in
tests the last coder of the chain burned out even with feasible parameters
under `edf`. Taking both at once removes the chains.

**Starvation and fairness.** Every dongle has a priority queue. A coder may
only take a dongle when it heads the queue, so nobody can be overtaken
forever. The same request is pushed into both queues of a coder, so the most
urgent waiting coder heads both of its queues and always makes progress:
`fifo` serves requests in arrival order and `edf` serves the closest deadline
first. At start-up all deadlines are equal, so even coders start
`time_to_compile / 2` later: odd coders compile together in the first round
instead of blocking each other.

**Cooldown.** Releasing a dongle sets `available_at = now + dongle_cooldown`
and a dongle is only taken once that time has passed. Since nobody signals the
end of a cooldown, the waiting coder uses `pthread_cond_timedwait()` up to that
absolute instant; in every other case it sleeps in `pthread_cond_wait()`, so
there is no busy waiting.

**Precise burnout detection.** The monitor checks every coder about every 1 ms
(`MONITOR_STEP_US`): a coder burns out when `now - last_compile_start >
time_to_burnout`. `last_compile` is updated when the compile really starts
(both dongles held), so the waiting time counts. Measured worst delay of the
`burned out` line: 2 ms with 200 coders (limit: 10 ms). Polling faster was
measured to be worse with many threads, because the monitor then competes
with the coders for the CPU.

**Log serialization.** Every line is printed while holding `log_mtx`, with the
timestamp taken inside the lock, so lines never mix and always come out in
time order. `log_burnout()` sets the stop flag while holding `log_mtx`, and
`log_state()` checks it under the same mutex, so no line can follow
`burned out`, and only the first burnout is printed.

**Ending cleanly.** A coder asleep on a condition variable never checks the
stop flag by itself, so `set_stop()` broadcasts every dongle condition. The
broadcast is done while holding each dongle mutex, so it cannot fall between a
coder's last check and its wait (lost wake-up). Every thread is joined before
any mutex is destroyed.

**Single coder.** With one coder there is only one dongle: the coder takes it,
logs it once and waits until the monitor reports its burnout.

**Partial failures.** Initialization is all-or-nothing: if a `malloc`, a mutex
or a condition variable fails half-way, everything created so far is
destroyed. If a thread cannot be created, the threads already running are
stopped and joined before cleaning up.

## Thread synchronization mechanisms

| Primitive | Protects / role | Written by | Read by |
|---|---|---|---|
| `dongle->mtx` (`pthread_mutex_t`) | `in_use`, `available_at` and the queue of one dongle | its two neighbours | its two neighbours |
| `dongle->cond` (`pthread_cond_t`) | wakes coders waiting for that dongle | release, `set_stop()` | waiting coders |
| `coder->data_mtx` | `last_compile`, `compiles` | the coder | the monitor |
| `stop_mtx` | `stop` flag | monitor, `log_burnout()` | everybody |
| `log_mtx` | standard output | every thread | – |
| `seq_mtx` | global arrival counter (`seq`) | every coder | – |

Data that is written once before the threads start (`t_params`, `start`) is
read-only afterwards and needs no mutex. Rule of thumb applied everywhere: if
one thread writes a value while another reads it, the value is protected.

**Avoiding race conditions, examples.**

- *Reading the stop flag* (`sim_stopped()`): lock `stop_mtx`, copy `stop`,
  unlock, return the copy. The function never returns while holding the lock.
- *Arrival tickets* (`next_ticket()`): `seq++` is a read-modify-write, so two
  coders could get the same ticket without `seq_mtx`.
- *Taking dongles* (`wait_both()`): the coder locks both dongle mutexes in
  order, checks with `can_take()` that it heads each queue and that each dongle
  is free and out of cooldown, then takes both and pops its request. If one
  fails, it keeps that dongle's mutex locked until `pthread_cond_wait()` or
  `pthread_cond_timedwait()` atomically releases it, so any change wakes it up;
  then it starts again from locking both in order. Waits are always inside a
  loop to handle spurious wake-ups.

**Coder <-> monitor communication.** There is no shared event object: the coder
publishes its state and the monitor polls it.

1. The coder writes `last_compile` (when it starts compiling) and `compiles`
   (when a compile finishes) under its `data_mtx`, never while sleeping.
2. The monitor copies both values under the same mutex, unlocks, then
   compares, so coders are never slowed down by its checks.
3. To stop, the monitor writes `stop` under `stop_mtx` (through
   `log_burnout()` and `set_stop()`), then broadcasts every dongle condition.
4. Coders read `stop` through `sim_stopped()` in their loop, inside
   `precise_sleep()` (which sleeps in 500 µs steps) and inside every dongle
   wait, so they all leave within a few milliseconds and can be joined.

## Resources

- POSIX threads manual pages:
  [pthread_mutex_lock(3p)](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html),
  [pthread_cond_wait(3p)](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3p.html),
  [pthread_cond_timedwait(3p)](https://man7.org/linux/man-pages/man3/pthread_cond_timedwait.3p.html),
  [pthread_create(3)](https://man7.org/linux/man-pages/man3/pthread_create.3.html),
  [gettimeofday(2)](https://man7.org/linux/man-pages/man2/gettimeofday.2.html).
- E. G. Coffman, M. Elphick, A. Shoshani, *System Deadlocks*, ACM Computing
  Surveys, 1971 — the four deadlock conditions.
- E. W. Dijkstra, the dining philosophers problem —
  [overview](https://en.wikipedia.org/wiki/Dining_philosophers_problem).
- C. L. Liu, J. W. Layland, *Scheduling Algorithms for Multiprogramming in a
  Hard-Real-Time Environment*, JACM, 1973 — Earliest Deadline First.
- T. H. Cormen et al., *Introduction to Algorithms*, chapter "Heapsort" —
  binary heaps and priority queues.
- Valgrind (memcheck, helgrind, DRD) and ThreadSanitizer documentation, used
  to check leaks and data races.

### Use of AI

An AI assistant (Claude) was used as a tutor and reviewer, not to write the
project logic:

- **Learning**: explanations of new concepts (threads, mutexes, condition
  variables, deadlock and Coffman conditions, binary heaps, EDF) with examples
  on unrelated topics.
- **Design**: discussion of the architecture, the split into files and the
  phase plan; the change from a lock order to taking both dongles at once was
  decided after the assistant's tests showed burnouts under `edf` with
  feasible parameters.
- **Review**: the assistant reviewed each function written by the student
  (logic bugs, robustness, 42 Norm) and ran the tests: Norminette, valgrind,
  helgrind, DRD, ThreadSanitizer, failure injection and repeated runs of the
  edge cases.
- **Writing**: the Makefile, this README and the English comments of the code
  were written by the assistant and reviewed by the student.

All the C logic was written by the student, who can explain and modify every
part of it.