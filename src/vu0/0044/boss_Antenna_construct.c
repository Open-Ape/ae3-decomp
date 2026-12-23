/* matching device: -mvu0-use-vf1-vf31 enables the matrix operations. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

typedef struct { s128 a, b; } Name;
typedef float v4sf __attribute__((vector_size(16)));
typedef struct { v4sf row[4]; } Matrix;

void *_Znwj(u32);
void boss_bossBase_construct_base(void *, void *, s128, s32);
s32 func_00105300(void *);
void func_00105380(void *);
void func_0010D3DC(void *);
void func_0010D530(void *);
u32 func_0010E4CC(void *, void *, void *, void *, s32);
void func_00110C88(void);
void *func_00207F78(void);
void *entities_find_0020B130(void *);
void func_0026CD6C(f32);
Matrix func_002721C4(void *);
void *func_0027240C(void *, const Name *);
void func_00275DD8(void *, s32);
void func_00275E64(void *, s32);
Name Octaword_fromText(const char *);
void func_0037D93C(s32, const char *);
s32 func_0044D5D0(void *);
extern M2C_UNK D_00630260;
extern void *D_00649D60;
extern M2C_UNK boss_Antenna_vtable;
extern s128 D_006B9D10;
extern const char D_006B9D20[];
extern const char D_006B9D28[];
extern const char D_006B9D38[];
extern const char D_006B9D48[];
extern const char D_006B9D58[];

void boss_Antenna_construct(void *arg0) {
    struct {
        Name name;
        Matrix matrix;
        char text[16];
    } frame;

    s128 pair;
    s128 axisBits;
    void *holder;
    void *model;
    void *component;
    s32 remaining;
    void **first;
    void **second;
    void *part;

    /* matching device: form the initial pair of zeros in t7. */
    register s32 zero asm("t7") = 0;

    pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: complete the first pack before the name call. */
    __asm__("" : "+r"(pair) : : "memory");

    remaining = 4;
    frame.name = Octaword_fromText(D_006B9D20);
    part = arg0 + 0x1020;
    boss_bossBase_construct_base(arg0, &frame.name, m2c_ee_ppacw_bits(pair, pair), 1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_Antenna_vtable;
    func_0010D3DC(arg0 + 0x140);
    func_0010D3DC(arg0 + 0x220);
    func_0010D3DC(arg0 + 0x300);
    func_0010D3DC(arg0 + 0x3E0);
    func_0010D3DC(arg0 + 0x4C0);
    func_0010D3DC(arg0 + 0x5A0);
    func_0010D3DC(arg0 + 0x680);
    func_0010D3DC(arg0 + 0x760);
    func_0010D3DC(arg0 + 0x840);
    func_0010D3DC(arg0 + 0x920);
    func_0010D3DC(arg0 + 0xA00);
    func_0010D3DC(arg0 + 0xAE0);
    func_0010D3DC(arg0 + 0xBC0);
    func_0010D3DC(arg0 + 0xCA0);
    func_0010D3DC(arg0 + 0xD80);
    func_0010D3DC(arg0 + 0xE60);
    func_0010D3DC(arg0 + 0xF40);
    do {
        remaining -= 1;
        func_0010D3DC(part);
        part += 0xE0;
    } while (remaining != -1);
    func_0010D3DC(arg0 + 0x1480);
    func_0010D530(arg0 + 0x1560);
    func_0010D530(arg0 + 0x15E0);
    func_0010D530(arg0 + 0x1660);
    func_0010D530(arg0 + 0x16E0);
    func_0044D5D0(arg0);
    frame.name = Octaword_fromText(D_006B9D28);
    first = entities_find_0020B130(&frame.name);
    if (first != NULL) {
        func_0037D93C(M2C_FIELD(*first, s32 (**)(void **, s128), 8)(first, D_006B9D10), D_006B9D38);
    }
    frame.name = Octaword_fromText(D_006B9D48);
    second = entities_find_0020B130(&frame.name);
    if (second != NULL) {
        func_0037D93C(M2C_FIELD(*second, s32 (**)(void **, s128), 8)(second, D_006B9D10), D_006B9D38);
    }
    holder = D_00649D60;
    frame.name = Octaword_fromText(D_006B9D28);

    void *lookup = func_0027240C(holder, &frame.name);
    s128 position = M2C_FIELD(lookup, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0xF0) = position;
    /* matching device: the implicit matrix return address goes in a0 before the lookup argument. */
    frame.matrix = func_002721C4(lookup);
    axisBits = m2c_ee_ppacw_bits(m2c_ee_ppacw_bits(0, 0x3F800000), m2c_ee_ppacw_bits(0, 0));
    v4sf axis = (v4sf)axisBits;
    v4sf row = frame.matrix.row[0];
    v4sf sum = __builtin_mips5900_vmulbc(15, row, axis, 1, row);
    sum = __builtin_mips5900_vmaddbc(15, sum, frame.matrix.row[1], axis, 2, frame.matrix.row[1]);
    sum = __builtin_mips5900_vmaddbc(15, sum, frame.matrix.row[2], axis, 4, frame.matrix.row[2]);
    sum = __builtin_mips5900_vmaddbc(15, sum, frame.matrix.row[3], axis, 8, frame.matrix.row[3]);
    M2C_FIELD(arg0, s128 *, 0x100) = (s128)sum;
    M2C_FIELD(arg0, s128 *, 0x110) = (s128) M2C_FIELD(lookup, s128 *, 0x40);

    sprintf(frame.text, D_006B9D58, M2C_FIELD(func_00207F78(), s8 *, 4) - 0x30);
    model = _Znwj(0x1F0);
    frame.name = Octaword_fromText(frame.text);
    func_0010E4CC(model, arg0, &frame.name, &D_00630260, 1);
    M2C_FIELD(arg0, void **, 0xE0) = model;
    frame.name = Octaword_fromText(D_006B9D28);
    func_00275DD8(M2C_FIELD(arg0, void **, 0xE0), (s32)&frame.name);
    frame.name = Octaword_fromText(D_006B9D28);
    func_00275E64(M2C_FIELD(arg0, void **, 0xE0), (s32)&frame.name);

    func_00110C88();
    component = _Znwj(0x60);
    func_00105300(component);
    M2C_FIELD(arg0, void **, 0x124) = component;
    func_00105380(component);
    func_0026CD6C(0.3f);
    M2C_FIELD(arg0, s32 *, 0x134) = 0;
    M2C_FIELD(arg0, s32 *, 0x128) = 0;
    M2C_FIELD(arg0, s32 *, 0x12C) = 0;
    /* matching device: keep the +0x130 store last. */
    __asm__ volatile("" : : : "memory");
    M2C_FIELD(arg0, s32 *, 0x130) = 0;
}
