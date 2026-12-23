#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: the two half packs are asm ppacw so they keep the retail order. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    /* matching device: keep the shared zero pair in s2 across the subobject initializers. */
    register v4si zw asm("s2");
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

typedef struct { s128 a, b; } Name;

/* The final five quadword stores copy an 80-byte record, including its padding. */
typedef struct {
    s128 direction;
    s128 pos;
    f32 scale;
    s128 key;
    s64 serial;
} Message;

/* Offsets inferred from the embedded record and four consecutive subobject constructors. */
typedef struct Obj {
    void *vt;
    u8 pad4[0xD8];
    void *fDC;
    u8 padE0[0x10];
    s128 pos;
    u8 pad100[0x50];
    f32 f150, f154, f158;
    s32 f15C;
    Message message;
    u8 f1B0[0x410];
    f32 f5C0;
    u8 pad5C4[12];
    u8 a[0xE0], b[0xE0], c[0xE0], d[0xE0];
} Obj;

void boss_bossBase_construct_base(Obj *, Name *, v4si, s32);
Name Octaword_fromText(const char *);
void func_001043E8(Obj *, s32, s32);
void *func_00103E60(Obj *, const char *, const char *);
void func_0010D3DC(void *);
void func_0010D13C(void *, Obj *, const char *, s32, s32);
void func_00108EB0(void *);
void func_0010CD14(void *);
void func_0010CEF4(void *, s32);
extern u8 boss_Laser_006A48B8_vtable[];
extern const char D_006BCC38[], D_006BCC48[], D_006BCC58[], D_006BCCE0[];
extern const char D_006BD448[], D_006BE058[], D_006BE060[];
extern s64 D_006A2F28;

static inline s64 NextSerial(void)
{
    return D_006A2F28++;
}

void boss_Laser_006A48B8_construct(Obj *p, s32 value)
{
    v4si zero = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    Name name = Octaword_fromText(D_006BE058);
    boss_bossBase_construct_base(p, &name, zero, 6);
    p->vt = boss_Laser_006A48B8_vtable;
    p->f15C = value;
    p->message.direction = 0;
    p->message.pos = 0;
    p->message.scale = 0.0f;
    p->message.key = 0;
    p->message.serial = NextSerial();
    func_00108EB0(p->f1B0);
    func_0010D3DC(p->a);
    func_0010D3DC(p->b);
    func_0010D3DC(p->c);
    func_0010D3DC(p->d);
    p->fDC = func_00103E60(p, D_006BD448, D_006BE060);
    p->f154 = 0.0f;
    p->f150 = 1.0f;
    p->f5C0 = 1000.0f;
    p->f158 = 400.0f;
    func_001043E8(p, 2, 1);
    func_0010D13C(p->a, p, D_006BCC38, 0, 16);
    func_0010CEF4(p->a, 1);
    func_0010CD14(p->a);
    func_0010D13C(p->b, p, D_006BCC48, 1, 16);
    func_0010CEF4(p->b, 1);
    func_0010CD14(p->b);
    func_0010D13C(p->c, p, D_006BCC58, 0, 16);
    func_0010CEF4(p->c, 1);
    func_0010CD14(p->c);
    func_0010D13C(p->d, p, D_006BCCE0, 0, 16);
    func_0010CEF4(p->d, 1);

    Message msg;
    v4si dir = MakeVec4(0.0f, 1.0f, 0.0f, 0.0f);
    msg.direction = (s128)dir;
    msg.pos = p->pos;
    msg.scale = 20.0f;
    msg.key = 0;
    msg.serial = NextSerial();
    p->message = msg;
}
