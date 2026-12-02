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

#ifndef LIBCRT_LIBCRT_ERRORS_CALLBACK_H_
#define LIBCRT_LIBCRT_ERRORS_CALLBACK_H_

#include <signal.h>

/* Callback package struct */
typedef struct {
  void (*sigint)(int);
  void (*sigsegv)(int);
  void (*sigill)(int);
  void (*sigterm)(int);
  void (*sigfpe)(int);
  void (*sigabrt)(int);
} crt_cbackpkg;

/* Callbacks */
extern const crt_cbackpkg crt_cback;

#define cback_insert \
  signal(SIGINT, cback.sigint);   \
  signal(SIGSEGV, cback.sigsegv); \
  signal(SIGILL, cback.sigill);   \
  signal(SIGTERM, cback.sigterm); \
  signal(SIGFPE, cback.sigfpe);   \
  signal(SIGABRT, cback.sigabrt)

#endif /* LIBCRT_LIBCRT_ERRORS_CALLBACK_H_ */

#if (defined(CALLBACK_SOURCE) || defined(CRT_SOURCE)) && \
    !defined(WAS_CALLBACK)
#define WAS_CALLBACK

#ifdef CALLBACK_NORAISE
# define cback_noraise(x)
#else
# define cback_noraise(x) x
#endif

#ifdef CALLBACK_NORESET
# define cback_noreset(x)
#else
# define cback_noreset(x) x
#endif

#ifndef CALLBACK_RESET
# define CALLBACK_RESET SIG_DFL
#endif

#ifndef cback_puts
# define cback_puts(x) fputs(x, stderr)
#endif

#ifndef cback_putc
# define cback_putc(x) fputc(x, stderr)
#endif

#ifndef cback_flush
# define cback_flush() fflush(stderr)
#endif

#ifndef cback_sleep_ms
# define cback_sleep_ms cback_intrl_sleep_ms
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MS_SCALE 1000

static void cback_intrl_sleep_ms(const int ms) {
  clock_t start = clock();
  clock_t end = start + (clock_t)(ms * (CLOCKS_PER_SEC / MS_SCALE));
  
  if (ms == 0 || start == (clock_t)-1) return;

  while (clock() < end);
}

static void sigsegv_handle(int s) {
  int i = 0;
  
  static const char* frames[] = {
    "[#_______________] DATA ",
    "[##______________] DATA ",
    "[###_____________] DATA ",
    "[####____________] DATA ",
    "[#####___________] DATA ",
    "[######__________] DATA ",
    "[########________] DATA ",
    "[############____] DATA ",
    "[################] DATA ",
    "[1#=#*&#'%#}#(}#.#\"#A7A ",
    "[**********************]",
    "[......................]",
    "[  Segmentation fault  ]",
  };

  static int durations[] = {
    200,
    200,
    200,
    200,
    200,
    300,
    100,
    100,
    100,
    150,
    50,
    50,
    5,
  };

  static int total = 13;

  cback_putc('\n');
  
  for (; i < total; i++) {
    cback_putc('\r');
    cback_puts(frames[i]);
    cback_flush();
    cback_sleep_ms(durations[i]);
  }
  
  (void)s;

  cback_putc('\n');
  
  cback_noreset(signal(SIGSEGV, CALLBACK_RESET));
  cback_noraise(raise(SIGSEGV));
}

static void spell_print230(const char* s) {
  while (*s) {
    cback_putc(*s++);
    cback_flush();
    cback_sleep_ms(230);
  }
}

static void spell_print100(const char* s) {
  while (*s) {
    cback_putc(*s++);
    cback_flush();
    cback_sleep_ms(100);
  }
}

static void abort_handle(int s) {
  cback_putc('\n');
  
  spell_print230("We falling to save program...");
  cback_sleep_ms(300);
  
  cback_puts("\r[    Aborted (core dumped)    ]\n");
  cback_flush();

  (void)s;
  
  cback_noreset(signal(SIGABRT, CALLBACK_RESET));
  cback_noraise(abort());
}

static void int_handle(int s) {
  (void)s;
  
  cback_putc('\n');
  spell_print100("One user had got a Ctrl+C...");
  cback_sleep_ms(300);
  cback_puts("\r                            ");
  spell_print230("\rHe called... ");
  cback_sleep_ms(300);
  spell_print100("SIGINT!");
  cback_sleep_ms(100);
  cback_puts("\r                    \r[ Signal interrupt ]\n");
  cback_noreset(signal(SIGINT, CALLBACK_RESET));
  cback_noraise(raise(SIGINT));
}

static void term_handle(int s) {
  (void)s;
  
  cback_putc('\n');
  spell_print230("Terminated.");
  cback_sleep_ms(300);
  cback_puts("\r             \r[ Signal terminate ]\n");
  cback_noreset(signal(SIGTERM, CALLBACK_RESET));
  cback_noraise(raise(SIGTERM));
}

static void fpe_handle(int s) {
  (void)s;
  cback_putc('\n');
  spell_print100("0 / 0 = ?");
  cback_sleep_ms(1000);
  cback_puts("\r         \r");
  spell_print100("yes, ");
  cback_sleep_ms(300);
  spell_print230("SIGFPE");
  cback_puts("\r           \r[ Floating-point exception ]\n");
  cback_noreset(signal(SIGFPE, CALLBACK_RESET));
  cback_noraise(raise(SIGFPE));
}

static void ill_handle(int s) {
  (void)s;
  fputc('\n', stderr);
  spell_print100("GCC too optimized code?");
  cback_sleep_ms(1000);
  cback_puts("\r                       \r[ Illegal instruction ]\n");
  cback_noreset(signal(SIGILL, CALLBACK_RESET));
  cback_noraise(raise(SIGILL));
}

const cbackpkg cback = {
  int_handle,
  sigsegv_handle,
  ill_handle,
  term_handle,
  fpe_handle,
  abort_handle,
};

#endif /* CALLBACK_SOURCE */
