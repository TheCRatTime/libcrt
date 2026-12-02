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

#ifndef LIBCRT_LIBCRT_TOOLS_TUI_H_
#define LIBCRT_LIBCRT_TOOLS_TUI_H_

#include <stdarg.h>
#include <stdio.h>

#define TUI_YES 1
#define TUI_NO  0

typedef struct {
  /* Yes/No menu. */
  int  (*yn)(const char*);
  
  /* [TAG]: MSG */
  void (*info)(const char*, const char*);
  
  /* [TAG]: MSG */
  void (*finfo)(FILE*, const char*, const char*);
  
  /* [MMM dd hh:mm:ss ZZZ]: MSG */
  void (*log)(const char*);
  
  /* [MMM dd hh:mm:ss]: MSG */
  void (*flog)(FILE*, const char*);
  
  /* Format string parser.
     %T -> [...]
     %D -> [MMM dd hh:mm:ss ZZZ]
     %s -> like printf("%s", ...)
     %% -> '%'
     any other -> '%' */
  void (*logf)(const char*, ...);
  
  /* FILE version */
  void (*flogf)(FILE*, const char*, ...);
  
  /* VA LIST version */
  void (*vlogf)(const char*, va_list);
  
  /* FILE VA LIST version */
  void (*vflogf)(FILE*, const char*, va_list);
  
  /* <-= [NAME] =-> */
  void (*header)(const char*);
  
  /* <-= [NAME] =-> */
  void (*fheader)(FILE*, const char*);
  
  /* like printf(...), but prints '\n' at end */
  int (*println)(const char*, ...);
  
  /* FILE version */
  int (*fprintln)(FILE*, const char*, ...);
  
  /* VA LIST version */
  int (*vprintln)(const char*, va_list);
  
  /* FILE VA LIST version */
  int (*vfprintln)(FILE*, const char*, va_list);
  
  /* Print error function.
     Variadic arguments like printf(...). */
  void (*error)(const char* fmt, ...);
  
  /* VA LIST version */
  void (*verror)(const char* fmt, va_list);
  
  /* FILE version */
  void (*ferror)(FILE*, const char* fmt, ...);
  
  /* FILE VA LIST version */
  void (*vferror)(FILE*, const char* fmt, va_list);

  /* End of header. (========================) */
  void (*eoh)(void);
  
  /* FILE version */
  void (*feoh)(FILE*);

  /* Get input from stdin */
  int (*input)(char*, char*, int);
} crt_tuiapi;

extern crt_tuiapi crt_tui;

#endif /* LIBCRT_LIBCRT_TOOLS_TUI_H_ */

#if (defined(TUI_SOURCE) || defined(CRT_SOURCE)) && !defined(WAS_TUI)
#define WAS_TUI

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int tui_yn(const char* msg) {
  char buf[512] = {0};
  fputs((msg ? msg : "(none)"), stdout);
  fputs(" [Y/N] ", stdout);
  fflush(stdout);
  fgets(buf, 512, stdin);

  switch (*buf) {
    case 'y': return 1;
    case 'Y': return 1;
    case 'n': return 0;
    case 'N': return 0;
    default:  return 0;
  }
}

static void tui_finfo(FILE* out, const char* tag, const char* msg) {
  if (!tag) tag = "none";
  if (!msg) msg = "(none)";
  
  fprintf(out, "[%s]: %s\n", tag, msg);
}

static void tui_info(const char* tag, const char* msg) {
  tui_finfo(stdout, tag, msg);
}

static void tui_flog(FILE* out, const char* msg) {
  char timebuf[128] = {0};
  size_t code = 0;
  time_t t = time(NULL);
  
  if (!msg) msg = "(none)";
  if (t == (time_t)-1) goto no_date;

  code = strftime(timebuf, 128, "[%b %d %H:%M:%S %Z]: ", localtime(&t));
  if (!code) {
  no_date:
    fputs("[no date]: ", out);
  } else {
    fputs(timebuf, out);
  }

  fputs(msg, out);
  fputc('\n', out);
}

static void tui_log(const char* msg) {
  tui_flog(stdout, msg);
}

static void tui_vflogf(FILE* out, const char* fmt, va_list ap) {
  char buf[128] = {0};
  time_t t = 0;
  char* s = NULL;
  size_t code = 0;

  if (!fmt) { fputs("(none)\n", out); return; }

  while (*fmt) {
    if (*fmt != '%') {
      fputc(*fmt++, out);
      continue;
    }

    fmt++;

    switch (*fmt) {
      case 'T':
        s = (char*)va_arg(ap, char*);
        if (!s) { fputs("[none]", out); fmt++; break; }

        fputc('[', out);
        fputs(s, out);
        fputc(']', out);

        fmt++;
        
        break;
      case 'D':
        t = time(NULL);
        if (t == (time_t)-1) { fputs("[no date]", out); fmt++; break; }

        memset(buf, 0, 128);
        
        code = strftime(buf, 128, "[%b %d %H:%M:%S %Z]", localtime(&t));
        if (!code) { fputs("[no date]", out); fmt++; break; }

        fputs(buf, out);
        fmt++;
        
        break;
      case 's':
        s = (char*)va_arg(ap, char*);
        if (!s) { fputs("(null)", out); fmt++; break; }

        fputs(s, out);
        fmt++;

        break;
      case '%':
        fputc(*fmt++, out);
        break;
      default: fputc('%', out); break;
    }
  }
}

static void tui_flogf(FILE* out, const char* fmt, ...) {
  va_list ap;
  
  va_start(ap, fmt);
  tui_vflogf(out, fmt, ap);
  va_end(ap);
}

static void tui_vlogf(const char* fmt, va_list ap) {
  tui_vflogf(stdout, fmt, ap);
}

static void tui_logf(const char* fmt, ...) {
  va_list ap;
  
  va_start(ap, fmt);
  tui_vlogf(fmt, ap);
  va_end(ap);
}

static void tui_toupper(char* buf, const char* str) {
  size_t i = 0;
  size_t len = strlen(str);
  if (len > 64) len = 64;

  for (; i < len && *str; i++) {
    *buf = (unsigned char)toupper((unsigned char)*str);
    str++;
    buf++;
  }
}

static void tui_fheader(FILE* out, const char* name) {
  char buf[64] = {0};
  if (!name) name = "NULL";

  tui_toupper(buf, name);

  fprintf(out, "<-= [%s] =->\n", buf);
}

static void tui_header(const char* name) {
  tui_fheader(stdout, name);
}

/* Clang's warnings includes -Wformat-nonliteral.
   This is false positive (how to write vfprintf(stdout, fmt, ap)?)
   Disable it. */
#ifdef __clang__
# pragma clang diagnostic push
# pragma clang diagnostic ignored "-Wformat-nonliteral"
#endif

/* ...there is pop some lines down... */

static int tui_vfprintln(FILE* out, const char* fmt, va_list ap) {
  int ret = vfprintf(out, fmt, ap);
  
  if (!fmt || fmt[strlen(fmt)-1] != '\n') {
    ret += !!fputc('\n', out);
  }

  return ret;
}

static int tui_vprintln(const char* fmt, va_list ap) {
  return tui_vfprintln(stdout, fmt, ap);
}

static int tui_fprintln(FILE* out, const char* fmt, ...) {
  va_list ap;
  int ret = 0;

  va_start(ap, fmt);
  ret = tui_vfprintln(out, fmt, ap);
  va_end(ap);

  return ret;
}

static int tui_println(const char* fmt, ...) {
  va_list ap;
  int ret = 0;

  va_start(ap, fmt);
  ret = tui_vprintln(fmt, ap);
  va_end(ap);

  return ret;
}

static void tui_vferror(FILE* out, const char* fmt, va_list ap) {
  fputs("error: ", out);
  vfprintf(out, fmt, ap);
  fputc('\n', out);

#ifdef __clang__
/* There is pop */
# pragma clang diagnostic pop
#endif
  
#ifndef TUI_NOEXIT
  exit(EXIT_FAILURE);
#endif /* TUI_NOEXIT */
}

static void tui_verror(const char* fmt, va_list ap) {
  tui_vferror(stderr, fmt, ap);
}

static void tui_ferror(FILE* out, const char* fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  tui_vferror(out, fmt, ap);
  va_end(ap);
}

static void tui_error(const char* fmt, ...) {
  va_list ap;

  va_start(ap, fmt);
  tui_verror(fmt, ap);
  va_end(ap);
}

static void tui_feoh(FILE* out) {
  /* 24 '=' */
  fputs("========================\n", out);
}

static void tui_eoh(void) {
  tui_feoh(stdout);
}

static int tui_input(char* desc, char* buf, int len) {
  int code = 0;

  if (desc) {
    fputs(desc, stdout);
    putchar(' ');
  }
  
  code = !fgets(buf, len, stdin);
  buf[strcspn(buf, "\r\n")] = '\0';
  return code;
}

crt_tuiapi crt_tui = {
  tui_yn,
  tui_info,
  tui_finfo,
  tui_log,
  tui_flog,
  tui_logf,
  tui_flogf,
  tui_vlogf,
  tui_vflogf,
  tui_header,
  tui_fheader,
  tui_println,
  tui_fprintln,
  tui_vprintln,
  tui_vfprintln,
  tui_error,
  tui_verror,
  tui_ferror,
  tui_vferror,
  tui_eoh,
  tui_feoh,
  tui_input,
};

#endif /* TUI_SOURCE */
