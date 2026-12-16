/* matching device: -fno-strict-aliasing and --param max-pending-list-length=11 order the frame saves. */
#include "common.h"

typedef struct { u128 a, b; } Name;
extern const Name D_006E71D0, D_006E71F0;
extern char D_006E7210[], D_006E7228[];
void ***func_00253074(void);
int func_00253260(void ***, const Name *);
void *_Znwj(u32);
void func_00254E68(void *, const char *);

void func_004F0668(void **self)
{
    Name name;
    __builtin_memcpy(&name, &D_006E71D0, sizeof(name));
    /* matching device: finish copying the key before clearing the slots. */
    __asm__("" : "+m"(name) : "r"(self));
    self[0] = 0;
    self[1] = 0;
    if (func_00253260(func_00253074(), &name) < 0) {
        void *obj = _Znwj(0x40);
        func_00254E68(obj, D_006E7210);
        self[0] = obj;
    }
    name = D_006E71F0;
    if (func_00253260(func_00253074(), &name) < 0) {
        void *obj = _Znwj(0x40);
        func_00254E68(obj, D_006E7228);
        self[1] = obj;
    }
}
