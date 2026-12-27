#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 lo, hi; } Name;
void *_Znwj(u32);
void Entity_construct_base(void *, const void *, s32, const Name *, s32);
Name Octaword_fromText(const char *);
void MGSMonicaCamera_construct(void *, s32, s128, s128, s128, f32, f32, f32);
extern M2C_UNK **D_00693C80;
extern M2C_UNK **D_00693C84;
extern s32 D_00693C88;
extern s32 D_00693C8C;
extern M2C_UNK MGSMonicaEntity_vtable;
extern const char D_006FB750[];
extern M2C_UNK D_006FB760;

M2C_UNK **MGSMonicaEntity_create(s32 arg0, s128 arg1, s128 arg2, s128 arg3, f32 fparg0, f32 fparg1, f32 fparg2) {
    Name name;
    M2C_UNK **manager;
    M2C_UNK **node;

    if (D_00693C80 == NULL) {
        manager = _Znwj(0x60);
        name = Octaword_fromText(D_006FB750);
        Entity_construct_base(manager, &D_006FB760, 0x60, &name, 4);
        D_00693C80 = manager;
        *manager = &MGSMonicaEntity_vtable;
        D_00693C84 = NULL;
        D_00693C88 = 0;
    }

    node = _Znwj(0xF0);
    MGSMonicaCamera_construct(node, arg0, arg1, arg2, arg3, fparg0, fparg1, fparg2);
    M2C_UNK **result = D_00693C80;
    M2C_UNK **previous = D_00693C84;
    /* matching device: increment in t7 before restoring the first packed argument. */
    register s32 count asm("t7") = D_00693C8C + 1;
    M2C_FIELD(node, M2C_UNK ***, 0xE0) = previous;
    /* matching device: load the manager before publishing the new list head. */
    asm("" : "+r"(result) : "r"(count));
    D_00693C84 = node;
    D_00693C8C = count;
    return result;
}
