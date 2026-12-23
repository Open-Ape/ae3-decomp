// Constructor of the 0x130-byte scene object with vtable boss_bossBase_vtable (destroyed by
// boss_bossBase_destruct_base). Retail keeps both constructor copies: the base-object one (C2) at 0x00103AB0 and the
// complete-object one (C1) at 0x00103BCC. Field names are inferred.
#include "common.h"
#include "m2c_ee_packed.h"

struct Name;

extern "C" {
extern f32 D_00635488;
extern u8 boss_bossBase_vtable[], D_006B8130[];
void func_0010DE0C(void *);
void Entity_construct_base(void *, void *, s32, const Name *, s32);
}

struct Vec4 {
    s128 q;
    Vec4(f32 x, f32 y, f32 z, f32 w) { q = m2c_ee_vec4_bits(x, y, z, w); }
};

struct ItemList {
    s32 count;
    s32 item[16];
    ItemList() : count(0)
    {
        for (s32 i = 0; i < 16; i++) {
            s32 *p = item;
            p[i] = 0;
        }
    }
};

struct Resource {
    void *p;
    Resource() { func_0010DE0C(this); }
};

struct SceneBase {
    void *vtable;
    u8 pad04[0x54];
    SceneBase(const Name *name, s32 kind)
    {
        Entity_construct_base(this, D_006B8130, 0x130, name, kind);
        vtable = boss_bossBase_vtable;
    }
};

struct boss_bossBase;
extern "C" void func_0010DA84(boss_bossBase *);

struct boss_bossBase : SceneBase {
    s32 field58, field5C, field60;
    f32 field64, field68, field6C, field70;
    s32 field74;
    bool field78, field79, field7A, field7B;
    f32 field7C;
    bool field80;
    s32 field84, field88;
    f32 field8C, field90;
    Resource resource;
    ItemList items;
    s32 fieldDC, fieldE0;
    s128 position;
    Vec4 direction, scale;
    f32 field120;

    boss_bossBase(const Name *name, s128 pos, s32 kind);
};

boss_bossBase::boss_bossBase(const Name *name, s128 pos, s32 kind)
    : SceneBase(name, kind), fieldDC(0), fieldE0(0), position(pos),
      direction(0.0f, 0.0f, 1.0f, 0.0f), scale(1.0f, 1.0f, 1.0f, 0.0f)
{
    field58 = 0;
    field5C = 0;
    field60 = 0;
    field64 = 0.0f;
    field68 = 0.0f;
    field6C = 0.0f;
    field70 = 0.0f;
    field78 = false;
    field74 = 0;
    field7C = 0.0f;
    field80 = false;
    field84 = 0;
    field88 = 0;
    field8C = 0.0f;
    field7A = false;
    field79 = false;
    field7B = true;
    field90 = 0.0f;
    field120 = D_00635488;
    func_0010DA84(this);
}
