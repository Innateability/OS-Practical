# Operating Systems Practicals

## Practical 1
Mutex Lock Demonstration using POSIX Threads.

## Practical 2
Producer-Consumer Problem using POSIX Semaphores.

## Practical 3
Semaphore implementation protecting a shared counter.

## Practical 4
Shared Memory communication between parent and child processes using System V Shared Memory.

## Compilation

### Linux

```bash
gcc practical1_mutex.c -o p1 -pthread
gcc practical2_producer_consumer.c -o p2 -pthread
gcc practical3_semaphore.c -o p3 -pthread
gcc practical4_shared_memory.c -o p4 -pthread
```

Run:

```bash
./p1
./p2
./p3
./p4
```