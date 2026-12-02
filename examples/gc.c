#define CRT_SOURCE
#define CRT_NOT_USE_NAMESPACE
#define NEEDED_BIND
#define CRT_IMPORT unsafe/mem/gc
#include "../include/libcrt/crt.h"

#include <stdio.h>

static int del_garbage = 0;

static void handler(void* p, int m) {
  if (p == NULL) return;

  if (m == GC_DELETE) del_garbage = 1;
  if (m == GC_MARK) /* marking by gc.mark internal objects... */(void)0;
}

int main(void) {
  int* data;
  int* garbage;
  int* data2;
  /* Init GC frame */
  gc_init();

  /* alloc -> make root, alloc_raw -> not make root */
  data = (int*)gc.alloc(sizeof(int));
  garbage = (int*)gc.alloc_raw(sizeof(int));
  data2 = (int*)gc.alloc(sizeof(int));

  /* set handler */
  gc.set_handle(garbage, handler);

  *data = 123;
  *garbage = 456;
  *data2 = 789;

  gc.run();

  if (!del_garbage) printf("garbage: %d\n", *garbage);
  else printf("garbage collected!\n");

  gc_deinit();
  gc.run();
  
  return 0;
}
