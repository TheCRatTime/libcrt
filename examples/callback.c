#define CRT_SOURCE
#define CALLBACK_NORAISE
#define CRT_NOT_USE_NAMESPACE
#define CRT_IMPORT unsafe/errors/callback
#include "../include/libcrt/crt.h"

#include <stdio.h>

#define msg(x) do { fputs(x"\n", stdout); fflush(stdout); } while (0)

int main(void) {
  msg("SIGSEGV: ");
  cback.sigsegv(0);
  msg("SIGINT: ");
  cback.sigint(0);
  msg("SIGILL: ");
  cback.sigill(0);
  msg("SIGTERM: ");
  cback.sigterm(0);
  msg("SIGABRT: ");
  cback.sigabrt(0);
  msg("SIGFPE: ");
  cback.sigfpe(0);

  return 0;
}
