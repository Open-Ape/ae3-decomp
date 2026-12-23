#include "common.h"

struct Name { u128 a, b; };
struct Table { void *data; };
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
s32 func_003713E0(Table *, u8 *);
s32 func_003713F8(Table *, const Name &);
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

extern "C" s32 func_00270144(Status *self, u8 *buffer)
{
    u8 *gear;
    u8 *items;
    Table table;
    Table *t = &table;
    Name key;
    /* matching device: keep the table pointer live throughout serialization */
    asm("" : "+r"(t));
    func_00371290(t);
    s32 count = func_003713E0(t, buffer);
    if (count >= 0) {
        Octaword_fromText(&key, D_006ED148);
        self->type = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED158);
        self->left = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED168);
        self->lifeBits = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED178);
        self->gear.costume = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED188);
        self->gear.energyBits = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED198);
        self->gear.capacityBits = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED1B0);
        self->gear.timer = func_003713F8(t, key);
        for (s32 x = 0; x < 8; ++x) {
            func_0026F9A0(&key, D_006ED1C0, x);
            gear = (u8 *)self + 12;
            u8 *slot = (u8 *)((u32)(x * 4) + (u32)gear);
            /* matching device: preserve the indexed address and field displacement */
            asm("" : "+r"(slot));
            *(s32 *)(slot + 16) = func_003713F8(t, key);
        }
        self->gear.costumes[0] = 2;
        for (s32 x = 0; x < 12; ++x) {
            func_0026F9A0(&key, D_006ED1D0, x);
            self->gear.gadgets[x] = func_003713F8(t, key);
        }
        for (s32 x = 0; x < 4; ++x) {
            func_0026F9A0(&key, D_006ED1E0, x);
            ((s32 *)(gear + 96))[x] = func_003713F8(t, key);
        }
        Octaword_fromText(&key, D_006ED1F0);
        self->current = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED208);
        self->ammoType = func_003713F8(t, key);
        for (s32 x = 0; x < 3; ++x) {
            func_0026F9A0(&key, D_006ED218, x);
            items = (u8 *)self + 4;
            u8 *slot = (u8 *)((u32)(x * 4) + (u32)items);
            /* matching device: preserve the indexed address and field displacement */
            asm("" : "+r"(slot));
            *(s32 *)(slot + 128) = func_003713F8(t, key);
        }
        for (s32 x = 0; x < 3; ++x) {
            func_0026F9A0(&key, D_006ED228, x);
            self->ammoMax[x] = func_003713F8(t, key);
        }
        Octaword_fromText(&key, D_006ED238);
        self->car = func_003713F8(t, key);
        for (s32 x = 0; x < 4; ++x) {
            func_0026F9A0(&key, D_006ED248, x);
            self->cars[x] = func_003713F8(t, key);
        }
        Octaword_fromText(&key, D_006ED258);
        self->dance = func_003713F8(t, key);
        for (s32 x = 0; x < 4; ++x) {
            func_0026F9A0(&key, D_006ED268, x);
            ((s32 *)(items + 176))[x] = func_003713F8(t, key);
        }
        Octaword_fromText(&key, D_006ED278);
        self->chips = func_003713F8(t, key);
        Octaword_fromText(&key, D_006ED288);
        self->maxChips = func_003713F8(t, key);
        for (s32 x = 0; x < 570; ++x) {
            func_0026F9A0(&key, D_006ED298, x);
            u8 *slot = (u8 *)((u32)(x) + (u32)(u8 *)self);
            /* matching device: preserve the indexed address and field displacement */
            asm("" : "+r"(slot));
            *(u8 *)(slot + 204) = func_003713F8(t, key);
        }
        for (s32 x = 0; x < 259; ++x) {
            func_0026F9A0(&key, D_006ED2A8, x);
            u8 *slot = (u8 *)((u32)(x) + (u32)(u8 *)self);
            /* matching device: preserve the indexed address and field displacement */
            asm("" : "+r"(slot));
            *(u8 *)(slot + 774) = func_003713F8(t, key);
        }
    }
    func_0037132C(t);
    return count;
}
