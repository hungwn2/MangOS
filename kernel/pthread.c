#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "proc.h"
#include "defs.h"
#include "pthread.h"
int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                   void *(*routine)(void *), void *arg);

int pthread_join(pthread_t thread, void **retval);
void pthread_exit(void *retval);
pthread_t pthread_self(void);
int pthread_detach(pthread_t thread);

int
pthread_mutex_lock(pthread_mutex_t *mutex)
{
  while (__atomic_exchange_n(&lk->locked, 1, __ATOMIC_ACQUIRE) != 0) {
    futex_wait(&mutex->locked, 1);
  }
  return 0;
}

int
pthread_mutex_unlock(pthread_mutex_t *mutex)
{
  __atomic_store_n(&lk->locked, 0, __ATOMIC_RELEASE);

  futex_wake(&mutex->locked, 1);
  return 0;
}
int pthread_mutex_trylock(pthread_mutex_t *mutex);
int pthread_mutex_destroy(pthread_mutex_t *mutex);

int pthread_cond_init(pthread_cond_t *cond, const pthread_condattr_t *attr);

int
pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex)
{
  unsigned int seq = __atomic_load_n(&cond->seq, __ATOMIC_RELAXED);

  pthread_mutex_unlock(mutex);

  futex_wait(&cond->seq, seq);

  pthread_mutex_lock(mutex);

  return 0;
}

int
pthread_cond_signal(pthread_cond_t *cond)
{
  __atomic_add_fetch(&cond->seq, 1, __ATOMIC_RELAXED);

  futex_wake(&cond->seq, 1);
  return 0;
}

int
pthread_cond_broadcast(pthread_cond_t *cond)
{
  __atomic_add_fetch(&cond->seq, 1, __ATOMIC_RELAXED);

  futex_wake(&cond->seq, 0x7fffffff);

  return 0;
}