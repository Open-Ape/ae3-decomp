#include "common.h"

s32 strlen(const char *);                                    /* extern */
char *strncpy(char *, const char *, s32);                     /* extern */

char *func_003514D8(char *buf, u32 pos, const char *src, u8 term)
{
  s32 n;
  int new_var;
  s32 avail;
  s32 fits;
  if (pos >= 32)
  {
    pos = 31;
  }
  term = term != 0;
  n = strlen(src) + term;
  fits = (pos + n) < 32;
  ;
  new_var = !fits;
  if (new_var)
  {
    avail = 31 - pos;
    n = avail;
  }
  if (n > 0)
  {
    strncpy((char *) ((u32) (buf + pos)), src, n);
  }
  return buf;
}
