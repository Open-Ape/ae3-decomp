#include "common.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
s32 func_001D54D4(u8 **, Name);
int func_001D5518(void);
void Entity_construct_base(void *, const char *, s32, const Name *, s32);
s32 func_00246F88(void *, s32);
void *func_0027F8CC(s32, const Name *, void *, s32);
void ***func_00281870(void);
s32 func_0028197C(void ***, const s128 *);
Name Octaword_fromText(const char *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
extern void *D_006939CC;
extern s32 D_006939D0;
extern s64 D_006A2F28;
extern char MGSBombEntity_vtable, D_006F98E0, D_006F98F0, D_006F9900;
extern const Name D_006F98C0;

/* The object fields and name buffer are inferred from accesses in this constructor. */
void MGSBombEntity_construct(void *self, const Name *arg1, const char *key, s32 flags, void *source)
{
    Name name;
    s32 id;
    f32 scale = 1.0f;
    Entity_construct_base(self, &D_006F98E0, 0x90, arg1, 5);
    *(void **)self = &MGSBombEntity_vtable;
    s64 prev = D_006A2F28++;
    M2C_FIELD(self, s64 *, 0x70) = prev;
    id = func_00246F88(&D_006F98F0, func_001D5518());
    name = Octaword_fromText(key);
    M2C_FIELD(self, s32 *, 0x78) = func_001D54D4((u8 **)id, name);
    name = D_006F98C0;
    s32 second = func_0028197C(func_00281870(), &name.a);
    name = Octaword_fromText(((char *)M2C_FIELD(self, s32 *, 0x78)) + 0x100);
    M2C_FIELD(self, void **, 0x7C) = func_0027F8CC(second, &name, source, 0);
    M2C_FIELD(self, s128 *, 0x60) = M2C_FIELD(source, s128 *, 0x30);
    M2C_FIELD(self, s32 *, 0x88) = flags;
    M2C_FIELD(self, f32 *, 0x80) = scale;
    M2C_FIELD(self, s32 *, 0x84) = 0;
    name = Octaword_fromText(&D_006F9900);
    func_0036252C(&name, M2C_FIELD(self, s128 *, 0x60), 64, 64, 0, 0, 0, scale);
    M2C_FIELD(self, void **, 0x8C) = D_006939CC;
    D_006939CC = self;
    D_006939D0++;
}
