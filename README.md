*This project has been created as part of the 42 curriculum by rovnania.*

# Codexion

## Description

Codexion is a C simulation of the dining philosophers problem. Coders sit in a circle with one USB dongle between neighbors. Each coder runs in a thread, takes both adjacent dongles to compile, releases them, then debugs and refactors before requesting another turn. The simulation ends when everyone reaches the compile target or a coder burns out.

## Instructions

Build from the repository root with `make`, `cc`, and POSIX threads.

```sh
make
./codexion 4 500 75 50 50 4 30 edf
```

This runs four coders for four compilations each. All eight arguments are mandatory, in the order below. Use nonnegative decimal integers for the first seven. Times are in milliseconds.

| Argument | Meaning |
| --- | --- |
| `number_of_coders` | Number of coders and dongles, at least one |
| `time_to_burnout` | Deadline interval measured from the last compile start or initially from simulation start |
| `time_to_compile` | Time holding both dongles |
| `time_to_debug` | Debugging duration |
| `time_to_refactor` | Refactoring duration before requesting dongles again |
| `number_of_compiles_required` | Target per coder |
| `dongle_cooldown` | Delay before a released dongle can be reused |
| `scheduler` | Exactly `fifo` or `edf` |

Each log line shows elapsed milliseconds, coder ID, and action. To test burnout, run a single coder. One dongle cannot form a pair, so expect `100 1 burned out` or a slightly later timestamp.

```sh
./codexion 1 100 25 10 10 1 0 fifo
```

Use `make run` for the default example, `make fclean` to remove build artifacts, and `make re` to rebuild.

## Blocking cases handled

One shared min-heap holds up to one pending request per coder. The scheduler checks requests in priority order. A blocked request keeps priority on both dongles for that pass while unrelated pairs can proceed.

- **Deadlock.** Granting both dongles together eliminates hold-and-wait, one of Coffman's necessary conditions for deadlock.
- **Starvation.** FIFO serves the oldest ticket first. EDF favors the earliest burnout deadline, breaking ties by ticket. Blocked requests retain their tickets. Starting a compilation renews the coder's deadline. Meeting every deadline still depends on feasible timings.
- **Cooldown.** Each release records when the dongles become reusable. A waiter checks the later of the two availability times.
- **Burnout.** A separate monitor checks unfinished coders and sleeps 1 ms between scans. The reporting target is within 10 ms of burnout. OS scheduling can affect latency.
- **Logging.** The output lock prevents interleaved lines and keeps the burnout message last.

## Thread synchronization mechanisms

- `schedule_mutex` protects the heap and all dongles. Checking and granting a pair under one lock prevents neighbors from taking the same dongle.
- Each coder waits on a `ready` condition variable. Normal and timed waits release the scheduler mutex while sleeping and reacquire it before rechecking the grant. Releases signal neighbors. Shutdown wakes all waiters.
- Each coder's mutex lets the monitor read the deadline and completion count together while the coder updates them under the same lock.
- `stop_mutex` protects the stop flag and finished count. The monitor holds `log_mutex` while setting the flag and printing burnout. Ordinary logs check the flag under the same lock order.

## Resources

- [POSIX threads overview](https://man7.org/linux/man-pages/man7/pthreads.7.html)
- [Condition variables and timed waits](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3p.html)
- [Princeton Algorithms, Priority Queues](https://algs4.cs.princeton.edu/24pq/)
