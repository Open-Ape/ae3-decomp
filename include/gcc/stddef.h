/* GCC's stddef.h, reduced (the compiler packages don't include GCC's headers). Like GCC's, it
   honours __need_size_t and friends from libc headers. */
#if !defined(__need_size_t) && !defined(__need_ptrdiff_t) && !defined(__need_wchar_t) && \
    !defined(__need_wint_t) && !defined(__need_NULL)
#define _GCC_STDDEF_ALL
#endif
#if defined(_GCC_STDDEF_ALL) || defined(__need_size_t)
#ifndef _GCC_SIZE_T
#define _GCC_SIZE_T
typedef __SIZE_TYPE__ size_t;
#endif
#endif
#if defined(_GCC_STDDEF_ALL) || defined(__need_ptrdiff_t)
#ifndef _GCC_PTRDIFF_T
#define _GCC_PTRDIFF_T
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#endif
#endif
#if defined(_GCC_STDDEF_ALL) || defined(__need_wchar_t)
#if !defined(_GCC_WCHAR_T) && !defined(__cplusplus)
#define _GCC_WCHAR_T
typedef __WCHAR_TYPE__ wchar_t;
#endif
#endif
#if defined(__need_wint_t)
#ifndef _GCC_WINT_T
#define _GCC_WINT_T
typedef __WINT_TYPE__ wint_t;
#endif
#endif
#if defined(_GCC_STDDEF_ALL) || defined(__need_NULL)
#undef NULL
#ifdef __cplusplus
#define NULL __null
#else
#define NULL ((void *)0)
#endif
#endif
#ifdef _GCC_STDDEF_ALL
#ifndef offsetof
#define offsetof(TYPE, MEMBER) ((size_t) &((TYPE *)0)->MEMBER)
#endif
#endif
#undef _GCC_STDDEF_ALL
#undef __need_size_t
#undef __need_ptrdiff_t
#undef __need_wchar_t
#undef __need_wint_t
#undef __need_NULL
