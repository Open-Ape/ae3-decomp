/* matching device: -fno-strict-aliasing and --param max-pending-list-length=11 order the frame saves. */
#include "common.h"

typedef struct { u128 a, b; } Name;
extern const Name D_006E71D0, D_006E71F0;
extern char D_006E7210[], D_006E7228[];
void ***i3rTable(void);
int I3rTable_find(void ***, const Name *);
void *_Znwj(u32);
void PackDirectory_construct(void *, const char *);

/* Loads the small models of the two heroes that are not loaded yet, for real-time demos in which both appear. */
void DemoHeroModels_construct(void **self)
{
    Name name;
    __builtin_memcpy(&name, &D_006E71D0, sizeof(name));
    /* matching device: finish copying the key before clearing the slots. */
    __asm__("" : "+m"(name) : "r"(self));
    self[0] = 0;
    self[1] = 0;
    if (I3rTable_find(i3rTable(), &name) < 0) {
        void *obj = _Znwj(0x40);
        PackDirectory_construct(obj, D_006E7210);
        self[0] = obj;
    }
    name = D_006E71F0;
    if (I3rTable_find(i3rTable(), &name) < 0) {
        void *obj = _Znwj(0x40);
        PackDirectory_construct(obj, D_006E7228);
        self[1] = obj;
    }
}
