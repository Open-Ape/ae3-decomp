#include "common.h"
#include "m2c_macros.h"
void func_001F0268();
void func_002085B4();
typedef float Vec __attribute__((vector_size(16)));
Vec func_002544B4(void *, Vec);
void func_0029B0C8();
void func_0029B0F4();
void func_002A8238(s32, s32, f32, f32);
void func_002A8264();
struct Item_002A8F60;
struct Item_002A8F60 *func_002A8F60();
/* The caller supplies the owner and name in the first two argument registers. */
struct S_002A91D8;
struct S_002A91D8 *func_002A91D8();
typedef struct { s128 a, b; } Name;
Name func_0035AB88(const char *);
void func_003634D8();
void func_003639AC();
s32 func_003704E8();
s32 func_0037052C();
void func_00388780();
s32 func_00388858();
void func_0052C728();
extern void *D_0064943C;
extern char D_006F0A70;
extern char D_006F0A88;
extern char D_006F11C0;

/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
static inline _Bool isDemo(void) { return D_006354CC == 1; }
#else
extern u8 D_00647930;
static inline _Bool isDemo(void) { return D_00647930; }
#endif

typedef int v4si __attribute__((vector_size(16)));
static inline Vec Rotate(Vec a)
{
    return (Vec)__builtin_mips5900_prot3w((v4si)a);
}

/* matching device: select the EE sll instruction sequence. */
static inline f32 GetX(Vec a)
{
    f32 r;
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(a));
    return r;
}

void func_0052B318(void *self)
{
    Name name;
    Vec point;
    s32 state;
    void *timer;
    void *item;
    void *entry;
    void *info;

    func_0029B0C8(self);
    func_0029B0F4(self);
    if (M2C_FIELD(self, u8 *, 0x110) == 0) {
        timer = self + 0x1B4;
        if (func_00388858(timer) != 0) {
            func_00388780(timer);
            return;
        }
        if (M2C_FIELD(self, u8 *, 0x1B8) == 0) {
            if (isDemo() || M2C_FIELD(self, s32 *, 0x1BC) == 0) {
                M2C_FIELD(self, u8 *, 0x110) = 1;
                return;
            }
            func_002A91D8(M2C_FIELD(self, void **, 0x114), &D_006F11C0);
            if (M2C_FIELD(self, s32 *, 0x1BC) >= 2) {
                item = func_002A91D8(M2C_FIELD(self, void **, 0x114), &D_006F0A88);
                if (item != NULL) {
                    M2C_FIELD(item, _Bool *, 0x3C) = 1;
                }
            }
            func_002A91D8(M2C_FIELD(self, void **, 0x114), &D_006F0A70);
            func_002A8264(M2C_FIELD(M2C_FIELD(self, void **, 0x114), s32 *, 4));
            func_0052C728(self);
            M2C_FIELD(self, _Bool *, 0x1B8) = 1U;
        }
        M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *), 0)(self);
        point = func_002544B4(D_0064943C, M2C_FIELD(self, Vec *, 0xF0));
        func_002A8238(M2C_FIELD(M2C_FIELD(self, void **, 0x114), s32 *, 4), 0,
            (GetX(point) * 0.5f) + 0.5f,
            (GetX(Rotate(point)) * 0.5f) + 0.5f);
        if (M2C_FIELD(self, u8 *, 0x112) != 0) {
            M2C_FIELD(self, _Bool *, 0x112) = 0U;
            name = func_0035AB88((const char *)&D_006F11C0);
            entry = func_002A8F60(M2C_FIELD(self, void **, 0x114), &name);
            if (entry != NULL) {
                M2C_FIELD(entry, _Bool *, 0x25) = 0;
            }
            if (func_0037052C(M2C_FIELD(self, s32 *, 0x118)) & 0xFF) {
                func_001F0268(func_003704E8(M2C_FIELD(self, s32 *, 0x118)));
            }
            info = M2C_FIELD(M2C_FIELD(self, void **, 0), void *(**)(void *), 0x18)(self);
            state = M2C_FIELD(info, s32 *, 0xC);
            /* matching device: keep the separate branch for state 4. */
            if (state != 4) {
                if (state == 3) {
                    func_003639AC();
                    func_003634D8();
                }
            }
            name = func_0035AB88((const char *)M2C_FIELD(info, const char **, 0));
            func_002085B4(&name);
        }
    }
}
