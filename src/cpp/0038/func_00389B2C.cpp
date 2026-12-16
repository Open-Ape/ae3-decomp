#include "common.h"
#include "m2c_macros.h"

typedef struct { u128 lo, hi; } Key;
struct _Rb_tree;
struct iterator {
    s32 node;
    iterator() {}
    iterator(const iterator &other) : node(other.node) {}
};

inline void *operator new(unsigned int, void *p) throw() { return p; }

extern "C" {
M2C_UNK func_003897A4();
iterator func_00619420(_Rb_tree *, const void *);
void func_00626C68(void *);
void func_00626C70(void *);
void func_00626D48(s32, void *);
void func_00627128(void *, void *, void *);

extern s32 D_00699D28;
extern u8 D_00699D34;

s32 func_00389B2C(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    u8 slot[16] __attribute__((aligned(16)));
    u8 text[16];
    u8 alloc[16];
    iterator end;
    u8 cleanup[16];
    s32 temp_s0;

    *(Key *)sp = *(const Key *)arg0;
    if (D_00699D34 == 0) {
        func_003897A4();
        D_00699D34 = 1;
    }
    func_00627128(text, sp, alloc);
    iterator *found = new (slot) iterator(func_00619420((_Rb_tree *)&D_00699D28, text));
    end.node = D_00699D28;
    temp_s0 = found->node ^ D_00699D28;
    func_00626D48(M2C_FIELD(text, s32 *, 0) - 0xC, cleanup);
    func_00626C70(cleanup);
    func_00626C68(text);
    return temp_s0 != 0;
}

}
