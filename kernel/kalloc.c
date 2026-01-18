// Physical memory allocator, for user processes,
// kernel stacks, page-table pages,
// and pipe buffers. Allocates whole 4096-byte pages.

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"

void freerange(void *pa_start, void *pa_end);
void freesprange(void *pa_start, void *pa_end);
void kspfree(void *pa);
void *kspalloc(void);

extern char end[]; // first address after kernel.
                   // defined by kernel.ld.

struct run {
  struct run *next;
};

struct {
  struct spinlock lock;
  struct run *freelist;
} kmem;

struct {
  struct spinlock lock;
  struct run *freesupperlist;
} ksupermem;

#define NSPG 10

void
kinit()
{
  initlock(&kmem.lock, "kmem");
  initlock(&ksupermem.lock, "ksupermem");
  freerange(end, (void*)(PHYSTOP - NSPG * SUPERPGSIZE));
  freesprange((void*)(PHYSTOP - NSPG * SUPERPGSIZE), (void*)PHYSTOP);
}

void
freerange(void *pa_start, void *pa_end)
{
  char *p;
  p = (char*)PGROUNDUP((uint64)pa_start);
  for(; p + PGSIZE <= (char*)pa_end; p += PGSIZE)
    kfree(p);
}

void
freesprange(void *pa_start, void *pa_end) {
  char *p;
  p = (char*)SUPERPGROUNDUP((uint64)pa_start);
  for(; p + SUPERPGSIZE <= (char*)pa_end; p += SUPERPGSIZE)
    kspfree(p);
}

// Free the page of physical memory pointed at by pa,
// which normally should have been returned by a
// call to kalloc().  (The exception is when
// initializing the allocator; see kinit above.)
void
kfree(void *pa)
{
  struct run *r;

  if(((uint64)pa % PGSIZE) != 0 || (char*)pa < end || (uint64)pa >= PHYSTOP)
    panic("kfree");

  // Fill with junk to catch dangling refs.
  memset(pa, 1, PGSIZE);

  r = (struct run*)pa;

  acquire(&kmem.lock);
  r->next = kmem.freelist;
  kmem.freelist = r;
  release(&kmem.lock);
}

void
kspfree(void *pa) {
  struct run *r;
  
  if(((uint64)pa % SUPERPGSIZE != 0 || (char*)pa < (char*)(PHYSTOP - NSPG * SUPERPGSIZE) || (uint64)pa >= PHYSTOP)) {
    printf("%p\n", pa);
    panic("kspfree");
  }

  memset(pa, 1, SUPERPGSIZE);

  r = (struct run*)pa;

  acquire(&ksupermem.lock);
  r->next = ksupermem.freesupperlist;
  ksupermem.freesupperlist = r;
  release(&ksupermem.lock);
}

// Allocate one 4096-byte page of physical memory.
// Returns a pointer that the kernel can use.
// Returns 0 if the memory cannot be allocated.
void *
kalloc(void)
{
  struct run *r;

  acquire(&kmem.lock);
  r = kmem.freelist;
  if(r)
    kmem.freelist = r->next;
  release(&kmem.lock);

  if(r)
    memset((char*)r, 5, PGSIZE); // fill with junk
  return (void*)r;
}

void *
kspalloc(void) {
  struct run *r;

  acquire(&ksupermem.lock);
  r = ksupermem.freesupperlist;
  if(r)
    ksupermem.freesupperlist = r->next;
  release(&ksupermem.lock);

  if(r)
    memset((char*)r, 5, SUPERPGSIZE);
  return (void*)r;
}