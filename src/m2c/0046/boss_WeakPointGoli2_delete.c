#include "common.h"
#include "m2c_macros.h"

void boss_bossBase_destruct_base(void *);
void func_0010CE28(void *);
void func_0010D608(void *);
void func_0023F9A0(void *);
void func_0041A3B0(void *);
extern M2C_UNK boss_WeakPointGoli2_vtable;

void boss_WeakPointGoli2_delete(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_WeakPointGoli2_vtable;
    func_0010D608((u8 *)arg0 + 0x590);
    func_0010D608((u8 *)arg0 + 0x510);
    func_0010CE28((u8 *)arg0 + 0x430);
    func_0010CE28((u8 *)arg0 + 0x350);
    func_0010CE28((u8 *)arg0 + 0x270);
    func_0010CE28((u8 *)arg0 + 0x190);
    func_0023F9A0((u8 *)arg0 + 0x14C);
    boss_bossBase_destruct_base(arg0);
    func_0041A3B0(arg0);
}
