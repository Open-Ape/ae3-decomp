#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 of the folder; vf0 is the VU0 constant register. */
register v4sf vz asm("vf0");

/* The name is copied as two float vectors. */
typedef struct { v4sf q[2]; } Name;
typedef struct { s128 q[4]; } Mat;

void *_Znwj(unsigned);
void boss_bossBase_construct_base(void *, Name *, s128, s32);
s32 func_00103E60(void *, const void *, const void *);
/* matching device: the last two arguments are full words. */
void func_001043E8(void *, M2C_UNK, M2C_UNK);
void func_00105300(void *);
/* matching device: the object arguments use this file's own pointer types. */
void func_001081A8(void *, void *, void *);
void func_00108EB0(void *);
void func_001094B8(void *);
/* matching device: the hold flag is passed as a full word. */
void func_0010A24C(void *, const void *, s32, f32);
void func_0010A6C8(void *);
void func_0010A6E8(void *);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010AA48(void *);
/* matching device: the last word is a pointer. */
void func_0010AA90(void *, void *, void *);
void func_0010AEF4(void *);
/* matching device: the matrix copy is passed by address. */
void func_0010AF28(void *, void *, const void *, s128 *);
/* matching device: the second and third words are pointers. */
void func_0010D13C(void *, void *, const void *, s32, s32);
s32 func_0010B1AC(void);
void func_0010B234(void *);
void func_0010C6E4(void *);
void func_0010C940(void *, M2C_UNK);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010D104(void *, const void *);
void func_0010D3DC(void *);
void func_0010D4A4(void *, M2C_UNK);
void func_0010D530(void *);
void func_0010E4CC(void *, void *, Name *, const void *, s32);
void func_0010EFE0(void *, const void *);
s32 func_0010F894(void *);
/* matching device: the object is passed as a word and the result is a pointer. */
void *func_001C3AF4(s32, s32);
s32 func_00208F2C(Name *);
/* matching device: the second word is a name pointer. */
void func_00275DD8(void *, Name *);
/* matching device: the second word is a name pointer. */
void func_00275E64(void *, Name *);
/* matching device: the result is unused and the second word is a name pointer. */
void func_00276320(void *, Name *);
/* matching device: the two names are also set up in registers that the definition ignores; its s32 result is unused. */
void func_00277138(void *, Name *, Name *);
void Octaword_fromText(Name *, const void *);
void func_00441F40(s128 *);
void func_004432CC(void *);
void func_004434BC(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
/* matching device: the second word is a pointer. */
void func_0048F620(s32 *, const void *);
/* matching device: the first word is an object pointer. */
void func_0048F660(void *, M2C_UNK, M2C_UNK);
void boss_Giar_construct(void *);
void func_0048FCD4(void *);
void func_0048FFD4(void *);
void func_0048FFDC(void *);
void func_004900E4(void *);
extern M2C_UNK D_00631698;
extern M2C_UNK D_00631848;
extern M2C_UNK D_006A31C0;
extern M2C_UNK D_006A3348;
extern M2C_UNK D_006A34F0;
extern M2C_UNK boss_Yellow_vtable;
extern M2C_UNK boss_FallObjct_vtable;
extern M2C_UNK boss_EnemyManager_006A5868_vtable;
extern M2C_UNK boss_Wall_vtable;
extern M2C_UNK D_006C2E40;
extern M2C_UNK D_006C2E50;
extern M2C_UNK D_006C2E80;
extern M2C_UNK D_006C2EB0;
extern M2C_UNK D_006C2F10;
extern M2C_UNK D_006C2F70;
extern M2C_UNK D_006C32F0;
extern M2C_UNK D_006C3310;
extern M2C_UNK D_006C3330;
extern M2C_UNK D_006C3338;
extern M2C_UNK D_006C3340;
extern M2C_UNK D_006C3350;
extern M2C_UNK D_006C3360;
extern M2C_UNK D_006C3370;
extern M2C_UNK D_006C3378;
extern M2C_UNK D_006C3380;
extern M2C_UNK D_006C3398;
extern M2C_UNK D_006C33A0;
extern M2C_UNK D_006C33B0;
extern M2C_UNK D_006C33C0;
extern M2C_UNK D_006C33D8;
extern M2C_UNK D_006C33E8;
extern M2C_UNK D_006C33F8;

/* matching device: packs the low words of two floats. */
static inline s128 PF(f32 a, f32 b) { s128 t; __asm__("ppacw %0,%1,%2" : "=r"(t) : "r"(a), "r"(b)); return t; }
static inline s128 PQ(s128 a, s128 b) { return (s128)__builtin_mips5900_ppacw((v4si)a, (v4si)b); }
static inline s128 V4(f32 x, f32 y, f32 z, f32 w) { s128 lo = PF(y, x); s128 hi = PF(w, z); return PQ(hi, lo); }
/* matching device: the member constructors are three inline layers, each with its own copy of the pointer. The compiler
   forgets the values it knows after 1000 instructions, so the number of copies decides that the last flag gets a new
   constant 1. */
static inline void part_base_init(void *self) { void *base = self; func_0010D530(base); }
static inline void part_body_init(void *self) { void *base = self; part_base_init(base); }
static inline void part_init(void *self) { void *base = self; part_body_init(base); }
static inline void shape_base_init(void *self) { void *base = self; func_0010D3DC(base); }
static inline void shape_body_init(void *self) { void *base = self; shape_base_init(base); }
static inline void shape_init(void *self) { void *base = self; shape_body_init(base); }

/* Constructor: base object, members, then the parts and attachments that it owns. */
void boss_Yellow_construct(void *arg0) {
    Name name00;
    Name name20;
    Name name40;
    Name name60;
    Mat matrix;
    Mat other;
    s32 key;
    s32 held;
    f32 one;
    f32 two;
    s128 zero_vector;
    s128 part_position;
    s128 child_position;
    s128 zero_pair;
    s128 row_z;
    s128 unit_pair;
    s128 axis;
    s128 row_x;
    s128 scale;
    s128 row_w;
    s128 row_y;
    s128 offset;
    const void *label;
    void *body;
    void *child_body;
    void *marker;
    void *part_object;
    void *child;
    void *body_flags;
    void *body_state;
    void *attachment;

    zero_pair = PF(0.0f, 0.0f);
    zero_vector = PQ(zero_pair, zero_pair);
    Octaword_fromText(&name00, &D_006C3330);
    boss_bossBase_construct_base(arg0, &name00, zero_vector, 6);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_Yellow_vtable;
    M2C_FIELD(arg0, void **, 0x124) = (void *) ((char *)&boss_Yellow_vtable + 0x84);
    M2C_FIELD(arg0, void **, 0x128) = (void *) ((char *)&boss_Yellow_vtable + 0xB0);
    M2C_FIELD(arg0, void **, 0x12C) = (void *) ((char *)&boss_Yellow_vtable + 0xD4);
    func_0010AA48(arg0 + 0x1C0);
    one = 1.0f;
    func_0010AEF4(arg0 + 0x470);
    shape_init(arg0 + 0x560);
    shape_init(arg0 + 0x640);
    two = 2.0f;
    shape_init(arg0 + 0x720);
    shape_init(arg0 + 0x800);
    shape_init(arg0 + 0x8E0);
    shape_init(arg0 + 0x9C0);
    shape_init(arg0 + 0xAA0);
    shape_init(arg0 + 0xB80);
    shape_init(arg0 + 0xC60);
    shape_init(arg0 + 0xD40);
    shape_init(arg0 + 0xE20);
    shape_init(arg0 + 0xF00);
    shape_init(arg0 + 0xFE0);
    shape_init(arg0 + 0x10C0);
    func_0010C6E4(arg0 + 0x11A0);
    M2C_FIELD(arg0, M2C_UNK **, 0x11A0) = &D_006A34F0;
    part_init(arg0 + 0x11F0);
    part_init(arg0 + 0x1270);
    part_init(arg0 + 0x12F0);
    part_init(arg0 + 0x1370);
    part_init(arg0 + 0x13F0);
    part_init(arg0 + 0x1470);
    part_init(arg0 + 0x14F0);
    part_init(arg0 + 0x1570);
    part_init(arg0 + 0x15F0);
    part_init(arg0 + 0x1670);
    part_init(arg0 + 0x16F0);
    part_init(arg0 + 0x1770);
    part_init(arg0 + 0x17F0);
    part_init(arg0 + 0x1870);
    part_init(arg0 + 0x18F0);
    part_init(arg0 + 0x1970);
    part_init(arg0 + 0x19F0);
    part_init(arg0 + 0x1A70);
    part_init(arg0 + 0x1AF0);
    part_init(arg0 + 0x1B70);
    part_init(arg0 + 0x1BF0);
    part_init(arg0 + 0x1C70);
    part_init(arg0 + 0x1CF0);
    part_init(arg0 + 0x1D70);
    part_init(arg0 + 0x1DF0);
    part_init(arg0 + 0x1E70);
    part_init(arg0 + 0x1EF0);
    part_init(arg0 + 0x1F70);
    part_init(arg0 + 0x1FF0);
    part_init(arg0 + 0x2070);
    part_init(arg0 + 0x20F0);
    part_init(arg0 + 0x2170);
    part_init(arg0 + 0x21F0);
    part_init(arg0 + 0x2270);
    part_init(arg0 + 0x22F0);
    part_init(arg0 + 0x2370);
    part_init(arg0 + 0x23F0);
    part_init(arg0 + 0x2470);
    part_init(arg0 + 0x24F0);
    part_init(arg0 + 0x2570);
    func_004434BC(arg0 + 0x25F0);
    M2C_FIELD(arg0, f32 *, 0x2674) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x267C) = 0.0f;
    M2C_FIELD(arg0, M2C_UNK **, 0x2670) = &D_006A3348;
    M2C_FIELD(arg0, s128 *, 0x26A0) = 0;
    M2C_FIELD(arg0, f32 *, 0x2678) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x26B8) = one;
    M2C_FIELD(arg0, M2C_UNK **, 0x2690) = &D_006A31C0;
    M2C_FIELD(arg0, f32 *, 0x26BC) = one;
    M2C_FIELD(arg0, u8 *, 0x2684) = 0;
    M2C_FIELD(arg0, s32 *, 0x26B4) = 1;
    M2C_FIELD(arg0, s32 *, 0x2680) = 0;
    M2C_FIELD(arg0, s32 *, 0x26B0) = 0;
    M2C_FIELD(arg0, s32 *, 0x26C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x26C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x26C8) = 0;
    func_0010A6C8(arg0 + 0x26D0);
    func_0010B234(arg0 + 0x26F0);
    func_004432CC(arg0 + 0x2700);
    Octaword_fromText(&name00, &D_006C3338);
    M2C_FIELD(arg0, s32 *, 0x2990) = func_00208F2C(&name00);
    func_00108EB0(arg0 + 0x29A0);
    func_001094B8(arg0 + 0x2DB0);
    func_00105300(arg0 + 0x3240);
    func_0048FFD4(arg0 + 0x3310);
    func_0048FFDC(arg0);
    func_004900E4(arg0);
    { void **items = (void **)(arg0 + 0x9C); s32 n = M2C_FIELD(arg0, s32 *, 0x98); s32 m = n + 1; items[n] = (arg0 + 0x25F0); items[m] = (arg0 + 0x2670); M2C_FIELD(arg0, s32 *, 0x98) = m + 1; }
    body = _Znwj(0x1F0);
    Octaword_fromText(&name00, &D_006C3340);
    func_0010E4CC(body, arg0, &name00, &D_00631698, 0x1B);
    M2C_FIELD(arg0, void **, 0xE0) = body;
    func_0010EFE0(body, &D_006C2F70);
    Octaword_fromText(&name00, &D_006C3350);
    func_00275DD8(M2C_FIELD(arg0, void **, 0xE0), &name00);
    Octaword_fromText(&name00, &D_006C3350);
    func_00275E64(M2C_FIELD(arg0, void **, 0xE0), &name00);
    body_flags = M2C_FIELD(arg0, void **, 0xE0);
    M2C_FIELD(body_flags, u8 *, 0xAD) = 1;
    M2C_FIELD(body_flags, u8 *, 0xAC) = 1;
    Octaword_fromText(&name00, &D_006C3360);
    func_00276320(M2C_FIELD(arg0, void **, 0xE0), &name00);
    body_state = M2C_FIELD(arg0, void **, 0xE0);
    M2C_FIELD(body_state, f32 *, 0xB0) = 15.0f;
    M2C_FIELD(body_state, f32 *, 0xB4) = 200.0f;
    M2C_FIELD(arg0, s32 *, 0x26C8) = func_0010F894(body_state);
    func_0010A24C(arg0 + 0x2670, &D_006C3370, 0, M2C_FIELD(arg0, f32 *, 0x164));
    func_0010A6E8(arg0 + 0x26D0);
    M2C_FIELD(arg0, f32 *, 0x14C) = 0.0f;
    func_001081A8(arg0 + 0x2670, arg0, arg0 + 0x94);
    part_object = _Znwj(0x5C0);
    part_position = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
    Octaword_fromText(&name20, &D_006C3378);
    boss_bossBase_construct_base(part_object, &name20, part_position, 6);
    M2C_FIELD(part_object, M2C_UNK **, 0) = &boss_Wall_vtable;
    func_001094B8(part_object + 0x130);
    func_0048F620(&key, &D_006C3380);
    held = key;
    M2C_FIELD(part_object, f32 *, 0x12C) = (f32) M2C_FIELD(func_001C3AF4(held, func_0010B1AC()), f32 *, 0x30);
    M2C_FIELD(part_object, s32 *, 0xDC) = func_00103E60(part_object, &D_006C3398, &D_006C33A0);
    M2C_FIELD(part_object, u8 *, 0x79) = 1;
    offset = func_0044BD3C(-260.0f, 50.0f, 0.0f, 0.0f);
    M2C_FIELD(arg0, void **, 0x134) = part_object;
    M2C_FIELD(part_object, s128 *, 0xF0) = offset;
    M2C_FIELD(part_object, f32 *, 0x124) = 20.0f;
    child = _Znwj(0x150);
    child_position = func_0044BD3C(0.0f, 0.0f, 0.0f, 0.0f);
    Octaword_fromText(&name00, &D_006C33B0);
    boss_bossBase_construct_base(child, &name00, child_position, 6);
    M2C_FIELD(child, M2C_UNK **, 0) = &boss_FallObjct_vtable;
    child_body = _Znwj(0x1F0);
    Octaword_fromText(&name60, &D_006C33C0);
    func_0010E4CC(child_body, child, &name60, &D_00631848, 1);
    M2C_FIELD(child, void **, 0xE0) = child_body;
    func_0048F660(child_body, 1, 0);
    { void *part = M2C_FIELD(child, void **, 0xE0); M2C_FIELD(arg0, void **, 0x138) = child; M2C_FIELD(part, u8 *, 0xAC) = 0; }
    attachment = _Znwj(0x1A0);
    boss_Giar_construct(attachment);
    unit_pair = PF(0.0f, 1.0f);
    M2C_FIELD(arg0, void **, 0x13C) = attachment;
    scale = V4(1.2f, 1.2f, 1.2f, 0.0f);
    M2C_FIELD(arg0, f32 *, 0x130) = 0.0f;
    axis = PQ(unit_pair, zero_pair);
    M2C_FIELD(arg0, s128 *, 0x110) = scale;
    M2C_FIELD(arg0, s128 *, 0x100) = axis;
    M2C_FIELD(arg0, u8 *, 0x148) = 0;
    func_001043E8(arg0, 2, 1);
    func_0010D13C(arg0 + 0x560, arg0, &D_006C2E40, 1, 0x10);
    func_0010D13C(arg0 + 0x640, arg0, &D_006C2E50, 1, 0x10);
    /* matching device: this label address is formed before the six setup calls. */
    label = &D_006C33D8;
    func_0010D104(arg0 + 0x8E0, &D_006C2EB0);
    func_0010D4A4(arg0 + 0x8E0, 1);
    func_0010C940(arg0 + 0x8E0, 1);
    func_0010D104(arg0 + 0x9C0, &D_006C2F10);
    func_0010D4A4(arg0 + 0x9C0, 1);
    func_0010C940(arg0 + 0x9C0, 1);
    M2C_FIELD(arg0, f32 *, 0x11DC) = two;
    M2C_FIELD(arg0, u8 *, 0x11DA) = 1;
    M2C_FIELD(arg0, f32 *, 0x11E4) = 0.150000006f;
    M2C_FIELD(arg0, f32 *, 0x11E0) = two;
    M2C_FIELD(arg0, f32 *, 0x11E8) = 0.0f;
    func_0010D13C(arg0 + 0xB80, arg0, label, 1, 1);
    func_0010D13C(arg0 + 0xAA0, arg0, &D_006C2E80, 1, 0x10);
    M2C_FIELD(arg0, void **, 0x90C) = arg0;
    M2C_FIELD(arg0, void **, 0x9EC) = arg0;
    func_0010CD64(arg0 + 0x1B70, two);
    func_0010A73C(arg0 + 0x26D0, 1);
    func_0010A744(arg0 + 0x26D0, 1);
    name60 = *(Name *)&D_006C32F0;
    name40 = *(Name *)&D_006C3310;
    M2C_FIELD(arg0, u8 *, 0x150) = 0;
    M2C_FIELD(arg0, u8 *, 0x151) = 0;
    func_00277138(M2C_FIELD(arg0, void **, 0xE0), &name40, &name60);
    M2C_FIELD(arg0, s32 *, 0x154) = 0;
    func_0010AA90(arg0 + 0x1C0, arg0, M2C_FIELD(arg0, void **, 0xE0));
    func_00441F40(other.q);
    row_w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vz));
    row_y = m2c_ee_pcpyud(row_w, 0);
    row_x = m2c_ee_prot3w(row_y);
    row_z = m2c_ee_prot3w(row_x);
    other.q[1] = row_y;
    other.q[3] = row_w;
    other.q[0] = row_x;
    other.q[2] = row_z;
    matrix = other;
    func_0010AF28(arg0 + 0x470, arg0, &D_006C33E8, matrix.q);
    M2C_FIELD(arg0, s32 *, 0x144) = 0;
    func_0010CD14(arg0 + 0x1BF0);
    marker = _Znwj(0x130);
    Octaword_fromText(&name40, &D_006C33F8);
    boss_bossBase_construct_base(marker, &name40, zero_vector, 6);
    M2C_FIELD(marker, M2C_UNK **, 0) = &boss_EnemyManager_006A5868_vtable;
    func_0048FCD4(marker);
    M2C_FIELD(marker, f32 *, 0x124) = 0.0f;
    M2C_FIELD(arg0, void **, 0x15C) = marker;
    M2C_FIELD(arg0, _Bool *, 0x160) = 1;
}
