# Concurrency Analysis — C and Pthreads

Laboratory exploring concurrency problems and solutions in C 
using POSIX threads, progressing from unsafe code to proper 
synchronization techniques.

## Built with
- C
- Pthreads
- Valgrind (Helgrind)

## Project structure

### desastre.c — Unsafe operation
4 threads increment a shared global counter 10 million times 
each without any synchronization. Demonstrates classic race 
conditions where the final value is almost never the expected 
40 million.

### busy_waiting.c — Busy-Waiting lock
Solves the race condition using a manual volatile integer flag 
as a spinlock. Correct results but wastes CPU cycles as waiting 
threads continuously spin checking the lock.

### solucion_mutex.c — Mutex synchronization
Proper synchronization using pthread_mutex_t. Blocked threads 
yield the CPU instead of spinning, making this significantly 
more efficient than busy-waiting.

### reentrante.c — Reentrant functions
Demonstrates reentrant function design with calcular_cuadrado_local 
— a function that uses only local stack variables and can be 
safely called by multiple threads simultaneously without locks.

## Compilation
```bash
gcc -pthread desastre.c -o desastre
gcc -pthread busy_waiting.c -o busy_waiting
gcc -pthread solucion_mutex.c -o solucion_mutex
gcc -pthread reentrante.c -o reentrante
```

## Performance comparison
```bash
time ./desastre
time ./busy_waiting
time ./solucion_mutex
```

## Debugging with Valgrind
```bash
valgrind --tool=helgrind ./desastre
```

## Key observations
- desastre: final counter almost never equals expected 40,000,000
- busy_waiting: correct results but user time grows 
  disproportionately with more iterations
- solucion_mutex: correct results and efficient CPU usage
- reentrante: calcular_cuadrado_local is reentrant because it 
  uses only local stack variables with no shared state

## Author
- Wilson Chavarría Miranda
- Fabricio Padilla Madrigal