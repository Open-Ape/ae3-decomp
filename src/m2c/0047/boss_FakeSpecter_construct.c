#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

/* The name return slot and the formatted text each occupy 32 bytes. */
typedef struct { s128 a, b; } Name;
void *_Znwj(u32);
void boss_bossBase_construct_base(void *, Name *, s128, s32);
void func_0010CD14(void *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010E4CC(void *, void *, Name *, void *, s32);
void func_0010EFE0(void *, const char *);
void func_00275DD8(void *, Name *);
void func_00275E64(void *, Name *);
u32 func_00276320(void *, Name *);
void Octaword_fromText(Name *, const char *);
void func_00480434(void *);
int sprintf(char *, const char *, ...);
extern char D_00630CB0[], D_00630E70[], boss_FakeSpecter_vtable[];
extern const char D_006BFBD0[], D_006C0118[], D_006C0128[], D_006C0138[];
extern const char D_006C0148[], D_006C0168[], D_006C08D0[];

/* matching device: keep the upper pair distinct from its scalar inputs. */
static inline s128 upperPair(s32 w, f32 z)
{
    s128 pair;
    /* matching device: early clobber keeps the scale input live. */
    asm("ppacw %0,%1,%2" : "=&r"(pair) : "r"(w), "r"(z));
    return pair;
}

void boss_FakeSpecter_construct(u8 *self, s32 index, s32 flags)
{
    Name name;
    union { char text[32]; Name key; } work;
    s128 pair;
    /* matching device: retain the scalar zero in s3. */
    register s32 zero asm("s3");
    int enabled;
    void *primary;
    void *secondary;
    void *track;
    void *model;

    enabled = flags & 0xFF;
    sprintf(work.text, D_006C08D0, index);
    /* matching device: pass the formatted text in a1 alongside the packed zero. */
    register char *text asm("a1") = work.text;
    zero = 0;
    /* matching device: materialize the zero scalar before its first pack. */
    asm("" : "+r"(zero));
    pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: set up a1 before computing the track address. */
    asm("" : "+r"(pair), "+r"(text));
    track = self + 0x640;
    Octaword_fromText(&name, text);
    boss_bossBase_construct_base(self, &name, m2c_ee_ppacw_bits(pair, pair), 6);
    M2C_FIELD(self, void **, 0) = boss_FakeSpecter_vtable;
    func_0010D3DC(self + 0x140);
    func_0010D3DC(self + 0x220);
    func_0010D3DC(self + 0x300);
    func_0010D3DC(self + 0x3E0);
    func_0010D530(self + 0x4C0);
    func_0010D530(self + 0x540);
    func_0010D530(self + 0x5C0);
    func_0010D530(track);
    func_0010D530(self + 0x6C0);
    M2C_FIELD(self, s32 *, 0x12C) = index;
    M2C_FIELD(self, s8 *, 0x130) = enabled;
    func_00480434(self);

    primary = _Znwj(0x1F0);
    Octaword_fromText(&work.key, D_006C0118);
    func_0010E4CC(primary, self, &work.key, D_00630CB0, 0x1C);
    M2C_FIELD(self, void **, 0xE0) = primary;
    Octaword_fromText(&work.key, D_006C0128);
    func_00275DD8(M2C_FIELD(self, void **, 0xE0), &work.key);
    Octaword_fromText(&work.key, D_006C0128);
    func_00275E64(M2C_FIELD(self, void **, 0xE0), &work.key);

    secondary = _Znwj(0x1F0);
    Octaword_fromText(&work.key, D_006C0138);
    func_0010E4CC(secondary, self, &work.key, D_00630E70, 0x16);
    M2C_FIELD(self, void **, 0x124) = secondary;
    Octaword_fromText(&work.key, D_006C0148);
    func_00275DD8(M2C_FIELD(self, void **, 0x124), &work.key);
    Octaword_fromText(&work.key, D_006C0148);
    func_00275E64(M2C_FIELD(self, void **, 0x124), &work.key);

    M2C_FIELD(self, s128 *, 0x110) = m2c_ee_ppacw(upperPair(zero, 1.3f),
                                                    m2c_ee_ppacw_bits(1.3f, 1.3f));
    func_0010EFE0(M2C_FIELD(self, void **, 0xE0), D_006BFBD0);
    func_0010EFE0(M2C_FIELD(self, void **, 0x124), D_006BFBD0);
    model = M2C_FIELD(self, void **, 0xE0);
    M2C_FIELD(model, _Bool *, 0xAD) = 1;
    M2C_FIELD(model, _Bool *, 0xAC) = 1;
    Octaword_fromText(&work.key, D_006C0168);
    func_00276320(M2C_FIELD(self, void **, 0xE0), &work.key);
    M2C_FIELD(M2C_FIELD(self, void **, 0xE0), f32 *, 0xB4) = 80.0f;
    if (enabled != 0) {
        func_0010CD14(track);
    }
}
