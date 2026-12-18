#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 lo, hi; } Name;
void *_Znwj(u32);
void func_0020AE70(void *, const void *, s32, const Name *, s32);
Name func_0035AB88(const char *);
void func_0054AC58(void *, s32, s128, s128, s128, f32, f32, f32);
extern M2C_UNK **D_00693C80;
extern M2C_UNK **D_00693C84;
extern s32 D_00693C88;
extern s32 D_00693C8C;
extern M2C_UNK D_006B0720;
extern const char D_006FB750[];
extern M2C_UNK D_006FB760;

M2C_UNK **func_002CA608(s32 arg0, s128 arg1, s128 arg2, s128 arg3, f32 fparg0, f32 fparg1, f32 fparg2) {
    Name name;
    M2C_UNK **manager;
    M2C_UNK **node;

    if (D_00693C80 == NULL) {
        manager = _Znwj(0x60);
        name = func_0035AB88(D_006FB750);
        func_0020AE70(manager, &D_006FB760, 0x60, &name, 4);
        D_00693C80 = manager;
        *manager = &D_006B0720;
        D_00693C84 = NULL;
        D_00693C88 = 0;
    }

    node = _Znwj(0xF0);
    func_0054AC58(node, arg0, arg1, arg2, arg3, fparg0, fparg1, fparg2);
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
