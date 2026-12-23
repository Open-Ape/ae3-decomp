#include "common.h"
#include "m2c_macros.h"

/* The two vector fields have 32-byte and 16-byte elements respectively. */
typedef struct { s128 a, b; } Pair32;
typedef struct { s128 *current; } Iter;
typedef struct Entry Entry;
extern s32 D_006308D8, D_006BD2F8;
extern Entry **D_00649D60;
extern char boss_Manager_006A44A8_vtable[], D_006A44F0[];
extern Pair32 D_006BD2C0;
extern const char D_006BD2E0[], D_006BD2E8[], D_006BD300[];
void *_Znwj(u32);
void func_00108990(s32 *, f32);
void func_0010DB3C(s32, s32);
void func_0010DB50(s32);
void func_00110334(void);
void boss_Manager_construct_base(void *, void *);
void func_00112270(void);
void func_0027242C(Entry **, void *);
void func_00364890(Pair32 *);
void func_00462108(void *);
void func_00462110(void *);
void func_00462118(char *, const void *);
Iter func_00462128(void *, Iter, Iter);
void func_004621BC(char *, const void *);
void func_004621CC(s32, s32, s32);
Pair32 *func_00462200(Pair32 *, Pair32 *, Pair32 *, s32);
void boss_Pink_construct(void *);
char *strcpy(char *, const char *);

void boss_Manager_006A44A8_construct(void *self, void *parent)
{
    u8 locals[0x40] __attribute__((aligned(16)));
    u8 *allocator = locals + 0x10;
    /* matching device: share s2 between the label address and the start iterator. */
    register s32 start asm("s2") = (s32)(self + 0x6C);
    void *records = self + 0x88;

    boss_Manager_construct_base(self, parent);
    char *entry = self + 0x68;
    M2C_FIELD(self, void **, 0) = boss_Manager_006A44A8_vtable;
    M2C_FIELD(self, void **, 0x68) = D_006A44F0;
    func_004621BC(self + 0x7C, locals);
    func_00462108(locals);
    func_00462118(records, allocator);
    func_00462110(allocator);
    strcpy((char *)start, D_006BD2E0);
    func_00112270();

    Pair32 *name = (Pair32 *)(locals + 0x20);
    name->b = D_006BD2C0.b;
    name->a = D_006BD2C0.a;
    func_00364890(name);
    func_0010DB50((s32)D_006BD2E8);
    void *object = _Znwj(0x2DE0);
    boss_Pink_construct(object);
    M2C_FIELD(self, void **, 0x64) = object;
    func_00110334();
    func_00108990(&D_006BD2F8, 0.0f);
    func_0010DB3C((s32)&D_006308D8, 0x10);
    strcpy((char *)start, D_006BD300);

    u8 *end = M2C_FIELD(self, u8 **, 0x80);
    start = M2C_FIELD(self, s32 *, 0x7C);
    u8 *first = end;
    u8 *last = end;
    end = (u8 *)(end - (u8 *)start);
    end = (u8 *)(((s32)end) >> 5);
    end = (u8 *)(((s32)end) << 5);
    func_004621CC((s32)func_00462200((Pair32 *)first, (Pair32 *)last, (Pair32 *)start, 0),
                  M2C_FIELD(self, s32 *, 0x80), 0);
    M2C_FIELD(self, u8 **, 0x80) -= (s32)end;
    func_00462128(records, M2C_FIELD(self, Iter *, 0x88), M2C_FIELD(self, Iter *, 0x8C));
    func_0027242C(D_00649D60, entry);
}
