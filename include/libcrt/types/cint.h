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

#ifndef LIBCRT_LIBCRT_TYPES_CINT_H_
#define LIBCRT_LIBCRT_TYPES_CINT_H_

#include <limits.h> /* Sizes */
#include <stddef.h> /* size_t and ptrdiff_t */

/* cint's helpers */
#define cint_concat(a, b) a ## b
#define cint_concat2(a, b) cint_concat(a, b)

/* Static assert */
#define cint__sassert(expr) \
  typedef char cint_concat2(cintsa_, __LINE__)[!(expr) ? -1 : 1]

/* Prefixes */
#define cint_ul unsig
#define cint_sl sig
#define cint_u  ui
#define cint_i  i

/* cintdef(...) */

#ifdef WRAP_C99_STDINT
# define cintdef(sign, sign2, type, num) \
typedef cint_concat2(sign, ned) type \
  cint_concat2(cint_concat2(cint_concat2(sign2, nt), num), _t)

/* cintdef(unsi, u, int, 16) -> typedef [unsig]ned [int] [ui]nt[16]_t */
#else
# define cintdef(sign, sign2, type, num) \
typedef cint_concat2(sign, ned) type \
  cint_concat2(cint_concat2(sign2, nt), num)

/* cintdef(unsi, u, int, 16) -> typedef [unsig]ned [int] [ui]nt[16] */
#endif /* wrap stdint.h */

/* cintdef8/16/32 */
# define cintdef8(type) \
  cintdef(cint_ul, cint_u, type, 8); \
  cintdef(cint_sl, cint_i, type, 8)
  
# define cintdef16(type) \
  cintdef(cint_ul, cint_u, type, 16); \
  cintdef(cint_sl, cint_i, type, 16)
  
# define cintdef32(type) \
  cintdef(cint_ul, cint_u, type, 32); \
  cintdef(cint_sl, cint_i, type, 32)

/* int8 */

/* Needed 8 bits in 'char'. */
cint__sassert(CHAR_BIT == 8);
cintdef8(char);

/* int16 */
#if SHRT_MAX == 32767
cintdef16(short);

# ifdef WRAP_C99_STDINT
#  define UINT16_MAX USHRT_MAX
#  define INT16_MIN SHRT_MIN
#  define INT16_MAX SHRT_MAX
# endif /* wrap stdint.h */

#define PFu16 "%hu"
#define PFi16 "%hd"

#elif INT_MAX == 32767
cintdef16(int);

# ifdef WRAP_C99_STDINT
#  define UINT16_MAX UINT_MAX
#  define INT16_MIN INT_MIN
#  define INT16_MAX INT_MAX
# endif /* wrap stdint.h */

#define PFu16 "%u"
#define PFi16 "%d"

#else
# error "Haven't 16-bit type on this platform"
#endif /* int16 */

/* int32 */

#if UINT_MAX == 4294967295UL
cintdef32(int);

# define PFu32 "%u"
# define PFi32 "%d"

# ifdef WRAP_C99_STDINT
#  define UINT32_MAX UINT_MAX
#  define INT32_MIN INT_MIN
#  define INT32_MAX INT_MAX
# endif /* wrap stdint.h */

#elif ULONG_MAX == 4294967295UL
cintdef32(long);

# define PFu32 "%lu"
# define PFi32 "%ld"

# ifdef WRAP_C99_STDINT
#  define UINT32_MAX ULONG_MAX
#  define INT32_MIN LONG_MIN
#  define INT32_MAX LONG_MAX
# endif /* wrap stdint.h */

#else
# error "Haven't 32-bit type on this platform"
#endif /* int32 */

/* usize + ssize */
typedef size_t usize;
typedef ptrdiff_t ssize;

#ifdef WRAP_C99_STDINT
# define PRIu16 PFu16
# define PRIi16 PFi16
# define PRIu32 PFu32
# define PRIi32 PFi32
# ifdef NEEDED_INT64
#  define PRIu64 PFu64
#  define PRIi64 PFi64
# endif /* int64 */

#define INT8_MAX SCHAR_MAX
#define INT8_MIN SCHAR_MIN
#define UINT8_MAX UCHAR_MAX

#endif /* wrap stdint.h */

#ifdef NEEDED_INT64
cint__sassert(sizeof(long) == 8);

# ifdef WRAP_C99_STDINT
typedef unsigned long uint64_t;
typedef signed long int64_t;
# else
typedef unsigned long uint64;
typedef signed long int64;

# define INT64_MAX LONG_MAX
# define INT64_MIN LONG_MIN
# define UINT64_MAX ULONG_MAX

# endif /* wrap stdint.h */

# define PFu64 "%lu"
# define PFi64 "%ld"
#endif /* int64 */

/* Aliases.
   uint8 -> u8 */
#ifdef CINT_ALIASES
# ifdef WRAP_C99_STDINT
#  define CINT_PREFIX _t
# endif /* prefix */

#ifdef CINT_PREFIX
# define cint__alias(sign, sign2, num) \
typedef cint_concat2(cint_concat2(cint_concat2(sign, nt), num), CINT_PREFIX) \
  cint_concat2(sign2, num)
#else
# define cint__alias(sign, sign2, num) \
typedef cint_concat2(cint_concat2(sign, nt), num) \
  cint_concat2(sign2, num)
#endif /* prefix */
#define cint_alias(num) \
  cint__alias(ui, u, num); \
  cint__alias(i, i, num)

cint_alias(8);
cint_alias(16);
cint_alias(32);
# ifdef NEEDED_INT64
cint_alias(64);
# endif /* int64 */

# undef cint_alias
# undef cint__alias
# undef CINT_PREFIX
#endif /* cint's aliases */

#ifdef CINT_TYPE_ALIAS
# define cint__typea(sign, sign2, type) \
  typedef cint_concat2(sign, igned) type cint_concat2(sign2, type)
# define cint_typea(type) \
  cint__typea(uns, u, type); \
  cint__typea(s, i, type)

cint_typea(char);
cint_typea(short);
cint_typea(int);
cint_typea(long);

# undef cint_typea
# undef cint__typea
#endif /* cint's type aliases */

/* Needed 32 bit in float. */
cint__sassert(sizeof(float) == (32 / CHAR_BIT));
typedef float f32;

#ifdef NEEDED_F64
/* 64 bit in double. */
cint__sassert(sizeof(double) == (64 / CHAR_BIT));
typedef double f64;
#endif /* f64 */

/* undef */
#undef cintdef32
#undef cintdef16
#undef cintdef8
#undef cintdef
#undef cint_i
#undef cint_u
#undef cint_sl
#undef cint_ul
#undef cint_concat2
#undef cint_concat

#endif /* LIBCRT_LIBCRT_TYPES_CINT_H_ */
