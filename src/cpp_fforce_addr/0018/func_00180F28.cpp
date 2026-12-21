#include "common.h"

/* matching device: -fforce-addr keeps the type loads in the comparison branch delay slots. */
typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
struct Entity {
    void *table;
    u8 pad04[0x2C];
    Vec position;
    u8 pad40[0x18];
    s32 state, count;
};
struct Core {
    s32 (**table)(Core *, Core **);
};
struct Extended {
    Entity base;
    void *table;
    Entity *owner;
};

extern "C" {
extern const char D_006CF320[], D_006CF328[], D_006CF330[], D_006CF338[], D_006CF348[];
extern const char D_006CF358[], D_006CF368[], D_006CF378[], D_006CF388[], D_006CF398[];
extern const char D_006CF3A8[], D_006CF3B8[], D_006CF3C8[], D_006CF3D8[], D_006CF3E8[];
extern const char D_006CF3F8[], D_006CF408[], D_006CF418[], D_006CF428[], D_006CF438[], D_006CF440[];
extern char D_006A7A70[], D_006A7AA8[], D_006A7B70[], D_006A7B38[], D_006A7BA8[], D_006A7C00[], D_006A7AE0[];
extern s32 D_0063DA98;

s32 strcmp(const char *, const char *);
Entity *_Znwj(u32);
void func_0020AE70(Entity *, const char *, s32, const Name &, s32);
void func_0018B840(void *, Entity *, const Vec *, const Vec *, const Vec *);
void func_004A737C(void *);
void func_001835D8(void *, Entity *);
typedef void Construct(Entity *, const Name &, const char *, const Vec *, const Vec *, const Vec *);
Construct func_004A7BEC, func_004A7D48, func_004A7EA4, func_004A8030;
Construct func_004A81DC, func_004A8388, func_004A8524, func_004A86C0;
void func_004A7748(Entity *, const Name &, const char *, Vec, Vec, Vec);
void func_004A71F4(Core **);
void func_004A72B8(Core **);
void func_004A7130(Core **);
void *func_004A7418();
void func_004A7074(void *, Entity *);
void func_0018A620();
void func_0035AB88(Name *, const char *);
typedef void Initialize(Core *, Entity *, const Name &, const Name &, const Vec &, const Vec &, const Vec &);
Initialize func_001AEB90, func_0016F97C;
Initialize _ZN5enemy11zak_srb_nrm11BaseProcess10initializeEP6EntityRKN4simd8OctawordES7_RKNS4_6VectorESA_SA_;
}

extern "C" Entity *func_00180F28(const Name &name, const Name &kind, s32, Vec pos, Vec dir, Vec scale)
{
    const char *type = (const char *)&kind;
    Name key, firstKey;
    if (!strcmp(type, D_006CF320)) {
        Entity *obj = _Znwj(0x70);
        func_0020AE70(obj, D_006CF330, 0x70, name, 4);
        obj->table = D_006A7A70;
        obj->state = 0;
        obj->count = 0;
        *(bool *)(obj + 1) = true;
        func_0018B840(&obj->state, obj, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF328)) {
        Entity *obj = _Znwj(0x160);
        func_0020AE70(obj, D_006CF330, 0x160, name, 4);
        obj->table = D_006A7AA8;
        func_004A737C(obj + 1);
        *((bool *)obj + 0x150) = true;
        func_001835D8(obj + 1, obj);
        return obj;
    }
    if (!strcmp(type, D_006CF338)) {
        Entity *obj = _Znwj(0x9E0);
        func_004A7BEC(obj, name, type, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF348)) {
        Entity *obj = _Znwj(0x30E0);
        func_004A7D48(obj, name, type, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF358) || !strcmp(type, D_006CF368)) {
        Entity *obj = _Znwj(0x36A0);
        func_004A7EA4(obj, name, type, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF378)) {
        Entity *obj = _Znwj(0x30E0);
        func_004A8030(obj, name, type, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF388)) {
        Entity *obj = _Znwj(0xDB0);
        func_004A81DC(obj, name, type, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF398) || !strcmp(type, D_006CF3A8) || !strcmp(type, D_006CF3B8)) {
        Entity *obj = _Znwj(0xE60);
        func_004A8388(obj, name, type, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF3C8) || !strcmp(type, D_006CF3D8) || !strcmp(type, D_006CF3E8)) {
        Entity *obj = _Znwj(0x9D0);
        func_004A8524(obj, name, type, &pos, &dir, &scale);
        return obj;
    }
    if (!strcmp(type, D_006CF3F8) || !strcmp(type, D_006CF408)) {
        Entity *obj = _Znwj(0xA60);
        func_004A86C0(obj, name, type, &pos, &dir, &scale);
        return obj;
    }

    if (!strcmp(type, D_006CF418)) {
        Entity *obj = _Znwj(0x3FA0);
        Core **slot = (Core **)(obj + 1);
        Core *core = (Core *)((u8 *)obj + 0x70);
        func_0020AE70(obj, D_006CF330, 0x3FA0, name, 4);
        obj->table = D_006A7B70;
        func_004A71F4(slot);
        *((bool *)obj + 0x3F90) = true;
        func_0018A620();
        obj->position = pos;
        func_0035AB88(&firstKey, type);
        _ZN5enemy11zak_srb_nrm11BaseProcess10initializeEP6EntityRKN4simd8OctawordES7_RKNS4_6VectorESA_SA_(
            core, obj, name, firstKey, pos, dir, scale);
        *slot = core;
        /* matching device: keep the slot in s2 and the first name buffer in s3. */
        register Core **hold asm("s2") = slot;
        asm("" : "+r"(hold));
        core->table[0x88 / 4](core, hold);
        return obj;
    }
    if (!strcmp(type, D_006CF428)) {
        Entity *obj = _Znwj(0x1A30);
        Core **slot = (Core **)(obj + 1);
        Core *core = (Core *)((u8 *)obj + 0x70);
        func_0020AE70(obj, D_006CF330, 0x1A30, name, 4);
        obj->table = D_006A7B38;
        func_004A72B8(slot);
        *((bool *)obj + 0x1A20) = true;
        func_0018A620();
        obj->position = pos;
        func_0035AB88(&key, type);
        const Name *source = &name;
        const Name *keyPtr = &key;
        /* matching device: set up both name arguments before the three vector addresses. */
        asm("" : "+r"(source), "+r"(keyPtr));
        func_001AEB90(core, obj, *source, *keyPtr, pos, dir, scale);
        *slot = core;
        core->table[0x78 / 4](core, slot);
        return obj;
    }
    if (!strcmp(type, D_006CF438)) {
        Entity *obj = _Znwj(0xC70);
        Core **slot = (Core **)((u8 *)obj + 0x70);
        Core *core = (Core *)((u8 *)obj + 0x80);
        Extended *listener = (Extended *)obj;
        func_0020AE70(obj, D_006CF330, 0xC70, name, 4);
        obj->table = D_006A7BA8;
        obj->state = 0;
        obj->count = 0;
        listener->owner = obj;
        listener->table = D_006A7C00;
        func_004A7074(func_004A7418(), obj);
        obj->table = D_006A7AE0;
        ++D_0063DA98;
        func_004A7130(slot);
        *((bool *)obj + 0xC60) = true;
        func_0018A620();
        /* matching device: finish loading the string address before passing the stack buffer. */
        Name *dst = &key;
        asm("" : "+r"(dst));
        obj->position = pos;
        func_0035AB88(dst, D_006CF440);
        const Name *source = &name;
        const Name *keyPtr = &key;
        /* matching device: set up both name arguments before the three vector addresses. */
        asm("" : "+r"(source), "+r"(keyPtr));
        func_0016F97C(core, obj, *source, *keyPtr, pos, dir, scale);
        *slot = core;
        core->table[0xD0 / 4](core, slot);
        return obj;
    }
    Entity *obj = _Znwj(0xB10);
    func_004A7748(obj, name, type, pos, dir, scale);
    return obj;
}
