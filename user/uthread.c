//
// User-space helpers for kernel threads.
//
// thread_create() and thread_join() are thin wrappers over the clone()
// and join() system calls.  They mirror the spirit of pthread_create()
// and pthread_join():

#include "kernel/types.h"
#include "kernel/riscv.h"
#include "user/user.h"
#include "user/uthread.h"


//• arg – single opaque pointer, like pthread_create. Pack multiple values via a struct
// • n_pages – size of the user stack, in pages. The kernel uses it to set the new thread’s sp
// • The library (thread_create) malloc’s (n_pages * PGSIZE); The kernel does not allocate the stack.
int
thread_create(void (*fn)(void *), void *arg, int n_pages)
{
  void *stack;
  int tid;

  stack = malloc(n_pages * PGSIZE);
  if(stack == 0)
    return -1;

  tid = clone(fn, arg, stack, n_pages, CLONE_VM);
  if(tid < 0){
    free(stack);
    return -1;
  }

  return tid;
}

int
thread_join(void)
{
  void *stack;
  int tid;

  tid = join(&stack);
  if(tid < 0)
    return -1;

  if(stack)
    free(stack);
  return tid;
}
