#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  if(argaddr(0, &p) < 0)
    return -1;
  return wait(p);
}

uint64 //hw4
sys_sbrk(void)
{

  int n;
  struct proc *p = myproc();
  uint64 oldsz = p->sz;
  if(argaddr(0, (uint64*)&n) < 0)
    return -1;

  if(n >= 0){
    uint64 add = (uint64)n;
    if(oldsz + add < oldsz) return -1;   // wrap guard
    p->sz = oldsz + add;                 // LAZY: do not map pages
  } else {
    uint64 newsz = oldsz + n;            // n is negative
    if(newsz > oldsz) return -1;         
    uvmdealloc(p->pagetable, oldsz, newsz);
    p->sz = newsz;

  }

  return oldsz;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// return the number of active processes in the system
// fill in user-provided data structure with pid,state,sz,ppid,name
uint64
sys_getprocs(void)
{
  uint64 addr;  // user pointer to struct pstat

  if (argaddr(0, &addr) < 0)
    return -1;
  return(procinfo(addr));
}

uint64
sys_getpriority(void){
  struct proc *p = myproc();
  return p->priority;
}

uint64
sys_setpriority(void){
  int pr;
  if(argint(0, &pr) < 0) return -1;
  if(pr < 0 || pr > 49)  return -1; // enforce user-set range
  struct proc *p = myproc();
  p->priority = pr;
  return 0;
}

uint64
sys_freepmem(void)
{
  return freepmem();
}
