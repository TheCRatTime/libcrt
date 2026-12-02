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

#ifndef DOTENV_DOTENV_H_
#define DOTENV_DOTENV_H_

typedef struct envmem envmem;

typedef struct envobj {
  char* name;
  char* value;
  struct envobj* next;
} envobj;

typedef struct dotenv {
  char* copy;
  char* cur;
  envmem* mem;
  envobj* objs;
} dotenv;
  
/* .env namespace */
typedef struct {
  void (*free)(dotenv*);
  dotenv* (*parse)(const char*);
} dotenv_pkg;

/* .env package */
extern dotenv_pkg crt_denv;

#define denv_foreach(e, o) for ((o) = (e)->objs; (o) != NULL; (o) = (o)->next)
#define denv_name(o)       (!(o) ? NULL : (o)->name)
#define denv_value(o)      (!(o) ? NULL : (o)->value)

#endif /* DOTENV_DOTENV_H_ */

#if (defined(DOTENV_SOURCE) || defined(CRT_SOURCE)) && !defined(WAS_DOTENV)
#define WAS_DOTENV

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

struct envmem {
  struct envmem* next;
};

static void* dotenv_alloc(dotenv* env, size_t size) {
  void* ret = NULL;
  envmem* mem = NULL;
  
  if (!env || !size) return NULL;

  ret = calloc(1, sizeof(envmem) + size);
  if (!ret) return NULL;

  mem = (envmem*)(void*)(ret);
  ret = (void*)((char*)ret + sizeof(envmem));

  mem->next = env->mem;
  env->mem = mem;
    
  return ret;
}

static void dotenv_free(dotenv* e) {
  if (e) {
    envmem* cur = e->mem;
    envmem* saved = NULL;

    while (cur) {
      saved = cur->next;
      free(cur);
      cur = saved;
    }

    free(e->copy);
    free(e);
  }
}

static void dotenv_skip_spaces(dotenv* e) {
  if (e)
    while (isspace((unsigned char)*(e->cur)))
      (e->cur)++;
}

static int dotenv_line(dotenv* e) {
  envobj* obj = NULL;
  char* ptr1 = NULL;
  char* ptr2 = NULL;
  
  if (!e) return 1;

  dotenv_skip_spaces(e);

  ptr1 = strchr(e->cur, '=');
  ptr2 = strchr(e->cur, '\n');

  if (!ptr1 || !ptr2 || ptr2 < ptr1) return 1;

  obj = (envobj*)dotenv_alloc(e, sizeof(envobj));
  if (!obj) return 1;

  obj->name = e->cur;
  obj->value = ptr1+1;

  obj->next = e->objs;
  e->objs = obj;

  *ptr1 = '\0';
  *ptr2 = '\0';

  e->cur = ptr2+1;

  return 0;
}

static dotenv* dotenv_init(const char* s) {
  dotenv* ret = NULL;
  char* dup = NULL;
  
  if (!s) return NULL;

  ret = (dotenv*)calloc(1, sizeof(dotenv));
  if (!ret) return NULL;

  /* 2 -> '\n'(1) '\0'(1)   (1 + 1 = 2) */
  dup = (char*)calloc(strlen(s)+2, 1);
  if (!dup) { free(ret); return NULL; }

  memcpy(dup, s, strlen(s));

  dup[strlen(s)] = '\n';

  ret->copy = dup;
  ret->cur = dup;

  return ret;
}

static dotenv* dotenv_parse(const char* s) {
  dotenv* e = NULL;

  if (!s) return NULL;

  e = dotenv_init(s);
  if (!e) return NULL;
  
  if (isspace((unsigned char)*(e->cur))) dotenv_skip_spaces(e);
  
  while (*(e->cur)) {
    if (dotenv_line(e)) { dotenv_free(e); return NULL; }
    if (isspace((unsigned char)*(e->cur))) dotenv_skip_spaces(e);
  }

  return e;
}

dotenv_pkg crt_denv = {
  dotenv_free,
  dotenv_parse,
};

#endif /* DOTENV_SOURCE */
