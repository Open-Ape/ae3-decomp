#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

/* Layout inferred from the two quadword copies and the unaligned handle copy. */
typedef struct { s128 lo, hi; } Name;
typedef struct { u8 bytes[4]; } Handle;
typedef struct { Name name; Handle handle; Name copy; } Work;

void boss_bossBase_construct_base(void *, const Name *, s128, s32);
void func_00108EB0(void *);
void func_0010D3DC(void *);
void func_00165578(Handle *, const Name *, s128);
/* The first argument is the name return slot. */
void Octaword_fromText(Name *, const char *);
extern u64 D_006A2F28;
extern M2C_UNK boss_ElectricBall_vtable;
extern const char D_006BCC20[];
extern const char D_006BE030[];

void boss_ElectricBall_construct(void *self, s128 position, s128 vector, s32 value) {
    Work work;
    s128 pair;
    u64 serial;

    /* matching device: hold the zero word in t7 until the first pack. */
    register s32 zero asm("t7") = 0;
    asm("" : "+r"(zero));
    /* matching device: the outer pack selects only the defined low words. */
    pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: keep the incoming vector in a2 until the zero pair is formed. */
    register s128 val asm("a2") = vector;
    asm("" : "+r"(val) : "r"(zero));
    vector = val;

    Octaword_fromText(&work.name, D_006BE030);
    boss_bossBase_construct_base(self, &work.name, m2c_ee_ppacw_bits(pair, pair), 6);
    M2C_FIELD(self, s16 *, 0x12C) = -1;
    M2C_FIELD(self, s16 *, 0x12E) = -1;
    M2C_FIELD(self, s32 *, 0x130) = value;
    M2C_FIELD(self, M2C_UNK **, 0) = &boss_ElectricBall_vtable;
    func_00108EB0(self + 0x140);
    func_0010D3DC(self + 0x550);
    M2C_FIELD(self, s128 *, 0xF0) = position;
    /* matching device: hold vector apart from t7. */
    __asm__("" : "+r"(vector) : : "t7");
    M2C_FIELD(self, s128 *, 0x100) = vector;
    M2C_FIELD(self, f32 *, 0x124) = 100.0f;
    M2C_FIELD(self, f32 *, 0x128) = 5.0f;
    Octaword_fromText(&work.name, D_006BCC20);
    /* matching device: load the first name half in t7 before the position in a2. */
    register s128 lo asm("t7") = work.name.lo;
    asm("" : "+r"(lo) : : "a2");
    work.copy.lo = lo;
    work.copy.hi = work.name.hi;
    func_00165578(&work.handle, &work.copy, M2C_FIELD(self, s128 *, 0xF0));
    M2C_FIELD(self, Handle *, 0x12C) = work.handle;
    serial = D_006A2F28++;
    M2C_FIELD(self, u64 *, 0x138) = serial;
}
