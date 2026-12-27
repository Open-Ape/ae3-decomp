#include "common.h"

#ifdef VERSION_SCPS_15096
/* size() of a std::vector of 32-byte records; the later versions keep them in a std::deque */
typedef struct { s128 lo, hi; } Name;
typedef struct { Name *begin, *end, *limit; } Names;

/* Number of keys in the list; the credits use it as the number of their lines. */
u32 TextKeyList_getCount(void **owner)
{
    Names *v = *owner;
    return v->end - v->begin;
}
#else
/* Number of keys in the list; the credits use it as the number of their lines. */
u32 TextKeyList_getCount(void **arg0)
{
  void *temp_t4;
  int new_var;
  void *temp_t5;
  void *temp_t6;
  temp_t5 = *arg0;
  new_var = 1;
  temp_t6 = temp_t5 + 0x18;
  temp_t4 = temp_t5 + 8;
  return ((((((s32) ((*((s32 *) (((s8 *) temp_t6) + 0xC))) - (*((s32 *) (((s8 *) temp_t4) + 0xC))))) >> 2) - new_var) * 0x10) + (((s32) ((*((s32 *) (((s8 *) temp_t5) + 0x18))) - (*((s32 *) (((s8 *) temp_t6) + 4))))) >> 5)) + (((s32) ((*((s32 *) (((s8 *) temp_t4) + 8))) - (*((s32 *) (((s8 *) temp_t5) + 8))))) >> 5);
}
#endif
