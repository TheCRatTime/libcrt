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

#ifndef LIBCRT_LIBCRT_H_
# error "This file can only included by crt.h"
#endif

#ifdef CRT_ENABLE_ALL
# define CRT_MEM_ATEXIT
# define CRT_MEM_DBG_ALLOC
# define CRT_MEM_BLOCK_ALLOC
# define CRT_MEM_GC
# define CRT_MEM_ARENA
# define CRT_ENCODINGS_HEX
# define CRT_ENCODINGS_RLE
# define CRT_ERRORS_CERRORS
# define CRT_ERRORS_CALLBACK
# define CRT_TOOLS_EVAL
# define CRT_TOOLS_HASHMAP
# define CRT_TOOLS_TESTING
# define CRT_TOOLS_IWASHERE
# define CRT_TOOLS_BETTER
# define CRT_TOOLS_TUI
# define CRT_TOOLS_DOTENV
# define CRT_TYPES_CINT
#endif

#ifdef CRT_NOT_USE_NAMESPACE
# define ATEXIT_INC_PATH      "unsafe/mem/atexit.h"
# define DBG_ALLOC_INC_PATH   "unsafe/mem/dbg_alloc.h"
# define GC_INC_PATH          "unsafe/mem/gc.h"
# define BLOCK_ALLOC_INC_PATH "unsafe/mem/block_alloc.h"
# define ARENA_INC_PATH       "unsafe/mem/arena.h"
# define HEX_INC_PATH         "unsafe/encodings/hex.h"
# define RLE_INC_PATH         "unsafe/encodings/RLE.h"
# define CERRORS_INC_PATH     "unsafe/errors/cerrors.h"
# define CALLBACK_INC_PATH    "unsafe/errors/callback.h"
# define EVAL_INC_PATH        "unsafe/tools/eval.h"
# define HASHMAP_INC_PATH     "unsafe/tools/hashmap.h"
# define TESTING_INC_PATH     "unsafe/tools/testing.h"
# define IWASHERE_INC_PATH    "unsafe/tools/iwashere.h"
# define BETTER_INC_PATH      "unsafe/tools/better.h"
# define TUI_INC_PATH         "unsafe/tools/tui.h"
# define DOTENV_INC_PATH      "unsafe/tools/dotenv.h"
# define CINT_INC_PATH        "unsafe/types/cint.h"
#else
# define ATEXIT_INC_PATH      "mem/atexit.h"
# define DBG_ALLOC_INC_PATH   "mem/dbg_alloc.h"
# define GC_INC_PATH          "mem/gc.h"
# define BLOCK_ALLOC_INC_PATH "mem/block_alloc.h"
# define ARENA_INC_PATH       "mem/arena.h"
# define HEX_INC_PATH         "encodings/hex.h"
# define RLE_INC_PATH         "encodings/RLE.h"
# define CERRORS_INC_PATH     "errors/cerrors.h"
# define CALLBACK_INC_PATH    "errors/callback.h"
# define EVAL_INC_PATH        "tools/eval.h"
# define HASHMAP_INC_PATH     "tools/hashmap.h"
# define TESTING_INC_PATH     "tools/testing.h"
# define IWASHERE_INC_PATH    "tools/iwashere.h"
# define BETTER_INC_PATH      "tools/better.h"
# define TUI_INC_PATH         "tools/tui.h"
# define DOTENV_INC_PATH      "tools/dotenv.h"
# define CINT_INC_PATH        "types/cint.h"
#endif

#ifdef CRT_SOURCE
# define ATEXIT_SOURCE
# define DBG_ALLOC_SOURCE
# define GC_SOURCE
# define BLOCK_ALLOC_SOURCE
# define ARENA_SOURCE

# if !defined(DEBUG) || defined(NDEBUG)
#  define FAST_ARENA
# else
#  define DEBUG_ARENA
# endif

# define LIBHEX_SOURCE
# define RLE_SOURCE
# define CERRORS_SOURCE
# define EVAL_SOURCE
# define HASHMAP_SOURCE
# define BETTER_SOURCE
# define TUI_SOURCE
# define CALLBACK_SOURCE
# define CINT_SOURCE
# define DOTENV_SOURCE
#endif

#ifdef CRT_MEM_ATEXIT
# include ATEXIT_INC_PATH
#endif

#ifdef CRT_MEM_DBG_ALLOC
# include DBG_ALLOC_INC_PATH
#endif

#ifdef CRT_MEM_GC
# include GC_INC_PATH
#endif

#ifdef CRT_MEM_BLOCK_ALLOC
# include BLOCK_ALLOC_INC_PATH
#endif

#ifdef CRT_MEM_ARENA
# include ARENA_INC_PATH
#endif

#ifdef CRT_ENCODINGS_HEX
# include HEX_INC_PATH
#endif

#ifdef CRT_ENCODINGS_RLE
# include RLE_INC_PATH
#endif

#ifdef CRT_ERRORS_CERRORS
# include CERRORS_INC_PATH
#endif

#ifdef CRT_ERRORS_CALLBACK
# include CALLBACK_INC_PATH
#endif

#ifdef CRT_TOOLS_EVAL
# include EVAL_INC_PATH
#endif

#ifdef CRT_TOOLS_HASHMAP
# include HASHMAP_INC_PATH
#endif

#ifdef CRT_TOOLS_TESTING
# include TESTING_INC_PATH
#endif

#ifdef CRT_TOOLS_IWASHERE
# include IWASHERE_INC_PATH
#endif

#ifdef CRT_TOOLS_BETTER
# include BETTER_INC_PATH
#endif

#ifdef CRT_TOOLS_TUI
# include TUI_INC_PATH
#endif

#ifdef CRT_TOOLS_DOTENV
# include DOTENV_INC_PATH
#endif

#ifdef CRT_TYPES_CINT
# include CINT_INC_PATH
#endif
