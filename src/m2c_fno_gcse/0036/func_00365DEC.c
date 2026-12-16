/* matching device: -fno-gcse preserves instruction order and register allocation. */
#include "common.h"

typedef struct { s128 lo, hi; } Name;
typedef struct { Name *first, *end, *limit; } Names;
typedef struct SHandle SHandle;
SHandle *func_001E11E8(const char *);
s32 func_003704E8(s32);
void func_001E0D74(void *, const char *, ...);
void func_00462F48(Names *, Name *, Name *);
extern Names D_00698100;
extern char D_007149D0;
extern const char D_007149D8[];

void func_00365DEC(const s128 *input)
{
    Names *names;
    Name key;
    Name *end;

    key.lo = input[0];
    key.hi = input[1];
    func_001E0D74((void *)func_003704E8((s32)func_001E11E8(&D_007149D0)), D_007149D8, &key);
    names = &D_00698100;
    end = names->end;
    if (end != names->limit) {
        if (end != NULL) {
            end->lo = key.lo;
            end->hi = key.hi;
        }
        names->end = end + 1;
    } else {
        func_00462F48(&D_00698100, end, &key);
    }
}
