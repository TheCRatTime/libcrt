/*
 * Copyright (C) 2026 TheCRatTime
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
 
#ifdef CRT_NOT_USE_NAMESPACE
# error "Not using namespace. Include from unsafe/ instead."
#endif

#ifndef LIBCRT_LIBCRT_MEM_GC_H_
#define LIBCRT_LIBCRT_MEM_GC_H_

#include <stddef.h>

#define GC_MARK   1
#define GC_DELETE 2

#define GC_DFL    NULL

typedef void (*crt_gc_handler)(void*, int);

/* GC Package */
typedef struct {
  /* Allocate memory.
     Object will be root. */
  void* (*alloc)(size_t);

  /* Allocate memory.
     Object don't be root and will be cleared at next GC collect.
     You can register own object marker and object don't be deleted. */
  void* (*alloc_raw)(size_t);

  /* Mark object.
     Warning: if provided "bad pointer" (non GC object) the behaivor
     is undefined. */
  void (*mark)(void*);

  /* Set handler.
     This is a handler that marks object and calls when object removes.
     Two arguments:
       1. void* ptr -> pointer to object
       2. int mode -> GC_MARK: mark object, GC_DELETE: delete object.

     Warning: if PTR is not GC object the behaivor is undefined. */
  void (*set_handle)(void*, crt_gc_handler);
  
  /* Run GC */
  void (*run)(void);

  /* Run only roots stage */
  void (*run_roots)(void);
  
  /* Run only sweep stage */
  void (*run_sweep)(void);

  /* Get current value of GC root */
  void* (*get_root)(void);

  /* Load pointer that saved by gc.save_root() to roots. */
  void (*load_root)(void*);
} crt_gc_pkg;

/* GC package */
extern crt_gc_pkg crt_gc;

/* GC Object */
typedef struct crt_gc_obj crt_gc_obj;

#define gc_init()    void* gc__saved = gc.get_root()
#define gc_deinit()  gc.load_root(gc__saved)
#define gc_reset()   gc.load_root(NULL)

#endif /* LIBCRT_LIBCRT_MEM_GC_H_ */

#if (defined(GC_SOURCE) || defined(CRT_SOURCE)) && !defined(WAS_GC)
#define WAS_GC

#include <stdlib.h>

struct crt_gc_obj {
  crt_gc_obj* next_root;
  crt_gc_obj* next;
  crt_gc_handler helper;
  int marked;
};

/* GC internal state */
static struct {
  crt_gc_obj* root;
  crt_gc_obj* all;
} gcstat;

#define gc_align(x)    (((x) + (size_t)15) & (size_t)~15)
#define gc_to_obj(x) \
  ((crt_gc_obj*)(void*)((char*)(x) - gc_align(sizeof(crt_gc_obj))))
#define gc_from_obj(x) ((void*)((char*)(x) + gc_align(sizeof(crt_gc_obj))))

static void gc_reg_root(crt_gc_obj* obj) {
  if (obj) {
    obj->next_root = gcstat.root;
    gcstat.root = obj;
  }
}

static void gc_reg_all(crt_gc_obj* obj) {
  if (obj) {
    obj->next = gcstat.all;
    gcstat.all = obj;
  }
}

static void gc_mark_obj(crt_gc_obj* obj) {
  if (!obj) return;

  obj->marked = 1;
}

static void gc_mark(void* ptr) {
  if (!ptr) return;
  if (gc_to_obj(ptr)->marked) return;

  gc_mark_obj(gc_to_obj(ptr));
  gc_to_obj(ptr)->helper(ptr, GC_MARK);
}

static void gc_unmark_obj(crt_gc_obj* obj) {
  if (!obj) return;

  obj->marked = 0;
}

/* GC Helper example */
static void gc_std_handle(void* ptr, int mode) {
  if (!ptr) return;

  switch (mode) {
    case GC_MARK:
      /* ... */
      break;
    case GC_DELETE:
      /* ... */
      break;
    default: break;
  }
}

static void gc_set_handle(void* ptr, crt_gc_handler func) {
  if (!ptr) return;
  if (func == GC_DFL) { gc_to_obj(ptr)->helper = gc_std_handle; return; }
  if (!func) return; /* If GC_DFL currently not NULL */

  gc_to_obj(ptr)->helper = func;
}

static void* gc_alloc_raw(size_t size) {
  crt_gc_obj* obj = NULL;
  
  if (size == 0) return NULL;

  obj = (crt_gc_obj*)calloc(1, gc_align(sizeof(crt_gc_obj)) + size);
  if (!obj) return NULL;

  gc_reg_all(obj);
  gc_set_handle(gc_from_obj(obj), gc_std_handle);
  gc_unmark_obj(obj);

  return gc_from_obj(obj);
}

static void* gc_alloc(size_t size) {
  void* ret = gc_alloc_raw(size);
  if (ret) {
    gc_reg_root(gc_to_obj(ret));
  }
  return ret;
}

static void gc_run_roots(void) {
  crt_gc_obj* cur = gcstat.root;

  for (; cur != NULL; cur = cur->next_root) {
    gc_mark_obj(cur);
    cur->helper(gc_from_obj(cur), GC_MARK);
  }
}

static void gc_run_sweep(void) {
  crt_gc_obj** cur = &gcstat.all;
  
  while (*cur) {
    if (!(*cur)->marked) {
      crt_gc_obj* saved = *cur;
      saved->helper(gc_from_obj(saved), GC_DELETE);
      
      *cur = (*cur)->next;
      free(saved);
    } else {
      gc_unmark_obj(*cur);

      cur = &(*cur)->next;
    }
  }
}

static void gc_run(void) {
  gc_run_roots();
  gc_run_sweep();
}

static void gc_load_root(void* ptr) {
  if (!ptr) { gcstat.root = NULL; return; }
  gcstat.root = gc_to_obj(ptr);
}

static void* gc_get_root(void) {
  if (gcstat.root) {
    return gc_from_obj(gcstat.root);
  }

  return NULL;
}

crt_gc_pkg gc = {
  gc_alloc,
  gc_alloc_raw,
  gc_mark,
  gc_set_handle,
  gc_run,
  gc_run_roots,
  gc_run_sweep,
  gc_get_root,
  gc_load_root,
};

#endif /* GC_SOURCE */
