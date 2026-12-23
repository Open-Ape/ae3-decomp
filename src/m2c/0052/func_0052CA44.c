#include "common.h"
#include "m2c_ee_packed.h"

typedef struct { s128 a, b; } Name;
typedef void (*Method)(void *);
/* The allocation is 0xC0 bytes. Its first word points to the method table. */
typedef struct {
    Method *vt;
    u8 pad04[0x9C];
    s128 first, second;
} Object;
typedef struct { u8 pad00[0x90]; s128 first, second; } Receiver;
typedef struct { u8 pad00[0x10]; s128 first, second; } Source;

void *_Znwj(u32);
void func_0020B498(void *, Name *);
void func_0020B8F0(s32);
Source *func_0020BA94(void);
void func_0020BD78(void *, s32, f32);
Name Octaword_fromText(const char *);
extern Method D_006AFFE0[];
extern const char D_006F17A0[];

void func_0052CA44(Receiver *self)
{
    Name name;
    Source *src = func_0020BA94();
    self->first = src->first;
    self->second = src->second;

    Object *obj = _Znwj(0xC0);
    name = Octaword_fromText(D_006F17A0);
    func_0020B498(obj, &name);
    obj->vt = D_006AFFE0;
    func_0020B8F0((s32)obj);

    /* matching device: keep 80.0f in t4 while t7 is reused for the two packs.
       The final ppacw reads only the low word from each scalar input. */
    register u32 endZ asm("t4") = 0x42A00000;
    m2c_ee_v4si xy;
    {
        u32 x = 0xC10CCCCD; /* -8.8f */
        register u32 y asm("t7") = 0x41AB3333; /* 21.4f */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    }
    /* matching device: pack 29.0f in place and order it with the other Z input. */
    register m2c_ee_v4si zw asm("t7");
    {
        register u32 startZ asm("t7") = 0x41E80000;
        zw = (m2c_ee_v4si)m2c_ee_ppacw_bits(0, startZ);
    }
    /* matching device: require the second Z value before consuming the first pair. */
    asm("" : "+r"(zw) : "r"(endZ));
    m2c_ee_v4si last = (m2c_ee_v4si)m2c_ee_ppacw_bits(0, endZ);
    obj->first = (s128)__builtin_mips5900_ppacw(zw, xy);
    obj->second = (s128)__builtin_mips5900_ppacw(last, xy);
    obj->vt[4](obj);

    name = Octaword_fromText(D_006F17A0);
    func_0020BD78(&name, 0, 0.3f);
}
