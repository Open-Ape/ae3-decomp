#include "common.h"

struct Name { u128 a, b; };
struct Table { void *data; };
static inline s32 lowBit(s32 value) { return value & 1; }
struct Status {
    s32 type, left, lifeBits;
    struct {
        s32 costume, timer, energyBits, capacityBits;
        s32 costumes[8], gadgets[12], assigned[4];
    } gear;
    s32 current, ammoType, ammo[3], ammoMax[3], car, cars[4];
    s32 dance, dances[4], chips, maxChips;
    u8 flags[0x23A], extraFlags[0x103];
};

extern "C" {
void func_00371290(Table *);
void func_0037132C(Table *);
void Octaword_fromText(Name *, const char *);
Name *func_0026F9A0(Name *, const char *, s32);
s32 func_003713C8(Table *, u8 *);
void func_00371424(Table *, const Name &, s32);
extern const char D_006ED148[];
extern const char D_006ED158[];
extern const char D_006ED168[];
extern const char D_006ED178[];
extern const char D_006ED188[];
extern const char D_006ED198[];
extern const char D_006ED1B0[];
extern const char D_006ED1C0[];
extern const char D_006ED1D0[];
extern const char D_006ED1E0[];
extern const char D_006ED1F0[];
extern const char D_006ED208[];
extern const char D_006ED218[];
extern const char D_006ED228[];
extern const char D_006ED238[];
extern const char D_006ED248[];
extern const char D_006ED258[];
extern const char D_006ED268[];
extern const char D_006ED278[];
extern const char D_006ED288[];
extern const char D_006ED298[];
extern const char D_006ED2A8[];
}

extern "C" s32 func_0026FCF0(Status *self, u8 *buffer)
{
    u8 *gear;
    Table table;
    Table *t = &table;
    Name key;
    /* matching device: keep the table pointer live throughout serialization */
    asm("" : "+r"(t) : "r"(self));
    func_00371290(t);
    Octaword_fromText(&key, D_006ED148);
    func_00371424(t, key, self->type);
    Octaword_fromText(&key, D_006ED158);
    func_00371424(t, key, self->left);
    Octaword_fromText(&key, D_006ED168);
    func_00371424(t, key, self->lifeBits);
    Octaword_fromText(&key, D_006ED178);
    func_00371424(t, key, self->gear.costume);
    Octaword_fromText(&key, D_006ED188);
    func_00371424(t, key, self->gear.energyBits);
    Octaword_fromText(&key, D_006ED198);
    func_00371424(t, key, self->gear.capacityBits);
    Octaword_fromText(&key, D_006ED1B0);
    func_00371424(t, key, self->gear.timer);
    for (s32 x = 0; x < 8; ++x) {
        func_0026F9A0(&key, D_006ED1C0, x);
        gear = (u8 *)self + 12;
        u8 *slot = (u8 *)((u32)(x * 4) + (u32)gear);
        /* matching device: preserve the indexed address and field displacement */
        asm("" : "+r"(slot));
        func_00371424(t, key, *(s32 *)(slot + 16));
    }
    for (s32 x = 0; x < 12; ++x) {
        func_0026F9A0(&key, D_006ED1D0, x);
        func_00371424(t, key, self->gear.gadgets[x]);
    }
    for (s32 x = 0; x < 4; ++x) {
        func_0026F9A0(&key, D_006ED1E0, x);
        func_00371424(t, key, ((s32 *)(gear + 96))[x]);
    }
    Octaword_fromText(&key, D_006ED1F0);
    func_00371424(t, key, self->current);
    Octaword_fromText(&key, D_006ED208);
    func_00371424(t, key, self->ammoType);
    for (s32 x = 0; x < 3; ++x) {
        func_0026F9A0(&key, D_006ED218, x);
        func_00371424(t, key, self->ammo[x]);
    }
    for (s32 x = 0; x < 3; ++x) {
        func_0026F9A0(&key, D_006ED228, x);
        func_00371424(t, key, self->ammoMax[x]);
    }
    Octaword_fromText(&key, D_006ED238);
    func_00371424(t, key, self->car);
    for (s32 x = 0; x < 4; ++x) {
        func_0026F9A0(&key, D_006ED248, x);
        func_00371424(t, key, self->cars[x]);
    }
    Octaword_fromText(&key, D_006ED258);
    func_00371424(t, key, self->dance);
    for (s32 x = 0; x < 4; ++x) {
        func_0026F9A0(&key, D_006ED268, x);
        u8 *slot = (u8 *)self + (x * 4);
        /* matching device: preserve the indexed address and field displacement */
        asm("" : "+r"(slot));
        func_00371424(t, key, *(s32 *)(slot + 180));
    }
    Octaword_fromText(&key, D_006ED278);
    func_00371424(t, key, self->chips);
    Octaword_fromText(&key, D_006ED288);
    func_00371424(t, key, self->maxChips);
    for (s32 x = 0; x < 570; ++x) {
        func_0026F9A0(&key, D_006ED298, x);
        u8 *slot = (u8 *)self + x;
        /* matching device: preserve the indexed address and field displacement */
        asm("" : "+r"(slot));
        func_00371424(t, key, (s32)lowBit(*(u8 *)(slot + 204)));
    }
    for (s32 x = 0; x < 259; ++x) {
        func_0026F9A0(&key, D_006ED2A8, x);
        u8 *slot = (u8 *)self + x;
        /* matching device: preserve the indexed address and field displacement */
        asm("" : "+r"(slot));
        func_00371424(t, key, (s32)lowBit(*(u8 *)(slot + 774)));
    }
    s32 count = func_003713C8(t, buffer);
    func_0037132C(t);
    return count;
}
