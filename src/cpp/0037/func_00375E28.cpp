#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Key;
struct _Rb_tree;
struct iterator {
    s32 node;
    iterator() {}
    iterator(const iterator &other) : node(other.node) {}
};

extern "C" {

void func_00375B04(void *, void *);
iterator func_005D8BF4(_Rb_tree *, const void *);
void *func_005D9348(s32);
s32 *func_005D94A0(s32 *, void *);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(s32, void *);
void func_00627128(void *, void *, void *);

void *func_00375E28(void *arg0, void *arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *var_s1;
    s32 *temp_t7;
    void *var_s2;
    s32 temp_t6;
    void *var_s0;
    void *var_v0;

    var_s0 = arg0;
    var_s1 = (sp + 0x30);
    var_s2 = (sp + 0x20);
    *(Key *)sp = *(const Key *)arg1;
    func_00375B04(arg0, sp);
    {
        /* matching device: keep the a2 argument live during call setup. */
        __typeof__(var_s1) arg = var_s1;
        __asm__("" : "+r"(arg));
        func_00627128(var_s2, sp, arg);
    }
    iterator found = func_005D8BF4(M2C_FIELD(var_s0, _Rb_tree **, 4), var_s2);
    temp_t7 = M2C_FIELD(var_s0, s32 **, 4);
    temp_t6 = *temp_t7;
    iterator end;
    end.node = temp_t6;
    if (found.node != temp_t6) {
        var_s0 = func_005D9348(*func_005D94A0(temp_t7, var_s2));
        func_00626D48(M2C_FIELD(sp, s32 *, 0x20) - 0xC, var_s1);
        func_00626C70(var_s1);
        func_00626C68(var_s2);
        var_v0 = var_s0;
    } else {
        func_00626D48(M2C_FIELD(sp, s32 *, 0x20) - 0xC, var_s1);
        func_00626C70(var_s1);
        func_00626C68(var_s2);
        var_v0 = NULL;
    }
    return var_v0;
}

}
