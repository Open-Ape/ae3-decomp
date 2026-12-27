#include "common.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Turns the action into the visibility 0 to 9, which decides how far away monkeys notice him. */
s32 MGSPlayerInterface_getVisibility(void *arg0)
{
  s32 temp_t6;
  s32 var_v0;
  temp_t6 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 4)))) + 0x700));
  var_v0 = 9;
  if (temp_t6 < 0x2B)
  {
    var_v0 = 8;
    if (temp_t6 < 0x22)
    {
      var_v0 = 7;
      if (temp_t6 < 0x1F)
      {
        var_v0 = 6;
        if (temp_t6 < 0x1A)
        {
          var_v0 = 5;
          if (temp_t6 < 0x15)
          {
            var_v0 = 4;
            if (temp_t6 < 0x11)
            {
              var_v0 = 3;
              if (temp_t6 < 0xE)
              {
                var_v0 = 2;
                if (temp_t6 < 0xA)
                {
                  var_v0 = 1;
                  if (temp_t6 < 7)
                  {
                    var_v0 = (temp_t6 = (temp_t6 <= 0) ? (3) : (0));
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  return var_v0;
}
