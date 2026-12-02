#define CRT_SOURCE
#define CRT_NOT_USE_NAMESPACE
#define CRT_IMPORT unsafe/tools/dotenv
#include "../include/libcrt/crt.h"

#include <stdio.h>

int main(void) {
  const char* s =
    "malloc=foo\n"
    "UB=foo\n"
    "compiler=foo\n"
    "I=best\n";

  envobj* o = NULL;
  dotenv* e = denv.parse(s);
  if (!e) return 1;

  denv_foreach(e, o) {
    printf("{%s}=%s\n", denv_name(o), denv_value(o));
  }

  denv.free(e);

  return 0;
}
