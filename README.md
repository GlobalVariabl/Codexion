
<i> This project has been created as part of the 42 curriculum by MAGRAM<i>

# Codexion

## Description

**Codexion** is a multithreaded simulation, inspired by the classic Dining Philosophers problem, featuring competing coders requiring "dongles" to compile code.  
The project demonstrates robust handling of concurrency challenges such as deadlock, starvation, resource timing, and thread signaling, using POSIX threads and low-level synchronization primitives.

**Goal:**  
To safely and efficiently simulate multiple coder threads, each requiring access to shared dongles, with compile/burnout logic and a central monitor ensuring simulation correctness.

---

## Instructions

### Compilation

```
make
```

This produces the `codexion` executable.

### Usage

```
./codexion NUM_CODERS TIME_TO_BURNOUT TIME_TO_COMPILE TIME_TO_DEBUG TIME_TO_REFACTOR COMPILES_REQUIRED DONGLE_COOLDOWN [fifo|edf]
```
- `fifo` = first-come first-served; `edf` = earliest deadline first
- Example:
  ```
  ./codexion 3 800 50 30 20 5 100 edf
  ```
## Example Output

```
15 1 has taken a dongle
23 1 has taken a dongle
23 1 is compiling
30 1 is debugging
33 1 is refactoring
50 2 burned out
```

---


### Cleaning

```
make clean       # Removes object files
make fclean      # Removes object files and binary
```

---

## Blocking cases handled

This project directly addresses and prevents classic concurrency hazards and blocking situations:

- **Deadlock Prevention:**  
  Every coder (thread) acquires dongles (resources) in a fixed global order. This prevents circular wait and disallows deadlock in the spirit of Coffman's conditions.

- **Starvation Prevention:**  
  Starvation is avoided using a bounded queue per dongle, served FIFO or EDF, ensuring no thread is perpetually bypassed.

- **Cooldown Handling:**  
  Dongles become unavailable for a specified cooldown after use. This is enforced with timestamp tracking and conditional waits, guaranteeing correct timing semantics.

- **Precise Burnout Detection:**  
  If a coder exceeds the allowed time between compiles (`TIME_TO_BURNOUT`), the monitor detects this and logs coder burnout exactly once.

- **Log Serialization:**  
  All operations that produce output are wrapped by a dedicated mutex, guaranteeing non-interleaved log lines across threads.

---

## Thread synchronization mechanisms

The project uses standard POSIX threading primitives for concurrency control:

- **pthread_mutex_t:**  
  - Guards all shared state (dongle status, coder state, print/log access, simulation stop flag).
  - Each dongle and each coder struct has its own mutex for fine-grained locking.
  - Example:
    ```c
    pthread_mutex_lock(&dongle->dongle_mutex);
    // manipulate dongle or queue, check in_use, etc.
    pthread_mutex_unlock(&dongle->dongle_mutex);
    ```

- **pthread_cond_t:**  
  - Used for dongle wait queues: coders unable to acquire a dongle wait on a condition variable, woken when the resource is released or the simulation stops.
  - Example:
    ```c
    pthread_cond_timedwait(&dongle->cond, &dongle->dongle_mutex, &timeout);
    ```

- **Custom Priority Queue:**  
  - Each dongle has a queue (`pqueue.c`) which ensures either FIFO or EDF ordering for resource assignment, further preventing starvation.

- **Atomic Simulation Stop:**  
  - All threads regularly check a shared `stop` flag, with access serialized by its mutex, enabling safe and prompt shutdown.

**Race condition prevention:**  
- All shared memory is touched only with the relevant mutex locked.
- Both coders and monitor operate on data through properly locked guards, e.g., no two threads can simultaneously read/write `compile_count` or `dongle->in_use`.

**Thread-safe coder-monitor communication:**  
- The monitor and coders interact only through visible, mutex-guarded state or via conditional wakeups; no busy-wait or polling on unprotected variables.

**No data races:**  
- Exhaustively checked with Helgrind; neither shared state nor logs are ever written concurrently.

---

## Resources

- [Dining Philosophers Problem - Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [Hints and Tips for Effective Use of Helgrind](https://valgrind.org/docs/manual/hg-manual.html)
- [Valgrind/Helgrind Documentation](https://valgrind.org/docs/manual/hg-manual.html#hg-manual.faq)
- 42 School's Multi-threaded project specifications

**AI usage for this project:**  
AI  was used to:
- Help brainstorm deadlock/starvation strategies
- Optimize resource queue logic (FIFO/EDF handling)
- Refactor code for thread safety and race detection
- Draft project documentation sections, ensuring coverage of all evaluation points

---

