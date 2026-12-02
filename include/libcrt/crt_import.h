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

#ifndef CRT_IMPORT_NOERROR
# if !defined(CRT_IMPORT) && \
     !defined(CRT_IMPORT2) && \
     !defined(CRT_IMPORT3) && \
     !defined(CRT_IMPORT4) && \
     !defined(CRT_IMPORT5) && \
     !defined(CRT_IMPORT6) && \
     !defined(CRT_IMPORT7) && \
     !defined(CRT_IMPORT8)
#  error "Nothing imported, remove include or import something."
# endif
#endif

#undef CRT_IMPORT_NOERROR

#define crt_str1(x)   #x
#define crt_str(x)    crt_str1(x)

#ifdef CRT_IMPORT
# include crt_str(CRT_IMPORT.h)
#endif

#ifdef CRT_IMPORT2
# include crt_str(CRT_IMPORT2.h)
#endif

#ifdef CRT_IMPORT3
# include crt_str(CRT_IMPORT3.h)
#endif

#ifdef CRT_IMPORT4
# include crt_str(CRT_IMPORT4.h)
#endif

#ifdef CRT_IMPORT5
# include crt_str(CRT_IMPORT5.h)
#endif

#ifdef CRT_IMPORT6
# include crt_str(CRT_IMPORT6.h)
#endif

#ifdef CRT_IMPORT7
# include crt_str(CRT_IMPORT7.h)
#endif

#ifdef CRT_IMPORT8
# include crt_str(CRT_IMPORT8.h)
#endif

#undef crt_str1
#undef crt_str
#undef CRT_IMPORT
#undef CRT_IMPORT2
#undef CRT_IMPORT3
#undef CRT_IMPORT4
#undef CRT_IMPORT5
#undef CRT_IMPORT6
#undef CRT_IMPORT7
#undef CRT_IMPORT8
