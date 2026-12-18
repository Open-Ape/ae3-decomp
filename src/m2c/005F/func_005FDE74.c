#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void **func_0020B130(const void *);
typedef struct { s128 a, b; } Name;
void func_0035AB88(Name *, const char *);
void func_003781D0(void *, void *);
void func_0037A6DC(f32 *, f32);
void func_0037E45C(void *, void *);
void func_005FDF64(void *);
extern s128 D_0071B200;
extern const char D_0071B3B8[];

void func_005FDE74(void *arg0) {
    u8 sp[0x50] __attribute__((aligned(16)));
    void *source;
    void *object;
    void *target;
    f32 amount;
    void **entry;
    void *self;

    self = arg0;
    entry = func_0020B130(M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14) + 0x180);
    amount = M2C_FIELD(M2C_FIELD(*entry, void *(**)(void **, s128), 8)(entry, D_0071B200), f32 *, 0x10);
    amount *= 5.0f;
    target = M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x14);
    func_0037A6DC((f32 *)(sp + 0x40), amount);
    M2C_FIELD(target, f32 *, 0x650) = M2C_FIELD(sp, f32 *, 0x40);
    if (amount >= 5.0f) {
        source = M2C_FIELD(M2C_FIELD(self, void **, 0x14), void **, 0x14);
        *(Name *)sp = *(Name *)(source + 0x180);
        func_0035AB88((Name *)(sp + 0x20), D_0071B3B8);
        func_0037E45C(sp, sp + 0x20);
        object = _Znwj(0x60);
        func_005FDF64(object);
        func_003781D0(self, object);
    }
}
