#include "common.h"

typedef struct { s128 lo, hi; } Name;
struct Child {
    virtual ~Child();
    u8 pad[0x3C];
};

extern "C" {
extern char boss_Goliac2_vtable[];
extern char D_006BC0C0[];
void func_00275BC4(void *);
void _ZdlPv(void *);
s32 func_00271764(void);
void Octaword_fromText(Name *, const char *);
void func_00371424(s32 *, s32, s32);
void func_0010D608(void *);
void func_0010CE28(void *);
void boss_bossBase_destruct_base(void **);

}

struct Group { u8 pad[0x170]; Child children[3]; };

extern "C" void boss_Goliac2_delete(u8 *self)
{
    Name name;
    void *member;
    s32 manager;
    *(void **)self = boss_Goliac2_vtable;
    member = *(void **)(self + 0x124);
    if (member) {
        func_00275BC4(member);
        _ZdlPv(member);
    }
    manager = func_00271764();
    Octaword_fromText(&name, D_006BC0C0);
    func_00371424((s32 *)manager, (s32)&name, *(s32 *)(self + 0x58));
    func_0010D608(self + 0x21F0);
    func_0010D608(self + 0x2170);
    func_0010D608(self + 0x20F0);
    func_0010D608(self + 0x2070);
    func_0010D608(self + 0x1FF0);
    func_0010D608(self + 0x1F70);
    func_0010D608(self + 0x1EF0);
    func_0010D608(self + 0x1E70);
    func_0010D608(self + 0x1DF0);
    func_0010D608(self + 0x1D70);
    func_0010D608(self + 0x1CF0);
    func_0010D608(self + 0x1C70);
    func_0010D608(self + 0x1BF0);
    func_0010D608(self + 0x1B70);
    func_0010D608(self + 0x1AF0);
    func_0010D608(self + 0x1A70);
    func_0010D608(self + 0x19F0);
    func_0010D608(self + 0x1970);
    func_0010D608(self + 0x18F0);
    func_0010D608(self + 0x1870);
    func_0010D608(self + 0x17F0);
    func_0010D608(self + 0x1770);
    func_0010D608(self + 0x16F0);
    func_0010D608(self + 0x1670);
    func_0010D608(self + 0x15F0);
    func_0010D608(self + 0x1570);
    func_0010D608(self + 0x14F0);
    func_0010D608(self + 0x1470);
    func_0010D608(self + 0x13F0);
    func_0010D608(self + 0x1370);
    func_0010D608(self + 0x12F0);
    func_0010D608(self + 0x1270);
    func_0010D608(self + 0x11F0);
    func_0010D608(self + 0x1170);
    func_0010D608(self + 0x10F0);
    func_0010D608(self + 0x1070);
    func_0010D608(self + 0xFF0);
    func_0010D608(self + 0xF70);
    func_0010D608(self + 0xEF0);
    func_0010D608(self + 0xE70);
    func_0010D608(self + 0xDF0);
    func_0010D608(self + 0xD70);
    func_0010D608(self + 0xCF0);
    func_0010D608(self + 0xC70);
    func_0010D608(self + 0xBF0);
    func_0010CE28(self + 0xB10);
    func_0010CE28(self + 0xA30);
    func_0010CE28(self + 0x950);
    func_0010CE28(self + 0x870);
    func_0010CE28(self + 0x790);
    func_0010CE28(self + 0x6B0);
    func_0010CE28(self + 0x5D0);
    func_0010CE28(self + 0x4F0);
    func_0010CE28(self + 0x410);
    func_0010CE28(self + 0x330);
    func_0010CE28(self + 0x250);
    ((Group *)self)->~Group();
    boss_bossBase_destruct_base((void **)self);
    _ZdlPv(self);
}
