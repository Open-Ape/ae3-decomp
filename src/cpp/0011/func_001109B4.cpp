#include "common.h"

typedef int Words __attribute__((mode(V4SI)));
typedef long Pair __attribute__((mode(V2DI)));

/* Inferred from the two name halves and camera and reference lookups. */
struct Name { Words lo, hi; };
struct Camera {
    void *vt;
    u8 pad[0x2C];
    s128 eye, target;
    u8 pad50[0x50];
};
struct ExtendedCamera : Camera { s128 secondEye, secondTarget; };

extern "C" {
extern char D_006BA5F0[], D_006BA600[], D_006BA610[], D_006BA628[], D_006BA638[], D_006BA648[];
extern char D_006BA4A8[], D_006BA4B0[], D_006A3CF0[], D_006A3CC8[];
extern Name D_006BA5D0;
void Octaword_fromText(Name *, const char *);
void func_0020B498(Camera *, const Name &);
void func_0020B8F0(Camera *);
s128 func_0010FC30(const char *, const char *);
void func_00452C14(Camera *, const char *, s32);
void func_00452AB8(Camera *);
const Name *func_00207F78();
s32 func_0044BDD8(Words, Words);
}

static inline void fixedCamera(Name &name, const char *key, bool keepKey = false)
{
    Camera *cam = new Camera;
    Octaword_fromText(&name, key);
    func_0020B498(cam, name);
    if (keepKey)
        /* matching device: keep the optional camera key live independently of its temporary name. */
        asm("" : "+r"(key));
    cam->vt = D_006A3CF0;
    s128 eye = func_0010FC30(key, D_006BA4A8);
    s128 target = func_0010FC30(key, D_006BA4B0);
    cam->eye = eye;
    cam->target = target;
    func_0020B8F0(cam);
}

extern "C" void func_001109B4()
{
    Name name;
    fixedCamera(name, D_006BA5F0);
    fixedCamera(name, D_006BA600);
    fixedCamera(name, D_006BA610);

    Camera *battle = (Camera *)::operator new(0x110);
    func_00452C14(battle, D_006BA628, 2);
    func_0020B8F0(battle);
    Camera *other = (Camera *)::operator new(0xF0);
    func_00452AB8(other);
    func_0020B8F0(other);

    ExtendedCamera *cam = new ExtendedCamera;
    Octaword_fromText(&name, D_006BA638);
    func_0020B498(cam, name);
    cam->vt = D_006A3CC8;
    cam->secondEye = func_0010FC30(D_006BA638, D_006BA4A8);
    cam->secondTarget = func_0010FC30(D_006BA638, D_006BA4B0);
    func_0020B8F0(cam);

    const Name *value = func_00207F78();
    Words lo = D_006BA5D0.lo;
    Words hi = D_006BA5D0.hi;
    Words mask;
    /* matching device: identify zero bytes in the low half of the pattern. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(lo));
    /* matching device: issue the low copy after the first comparison. */
    asm("sq %1,%0" : "=m"(name.lo) : "r"(lo), "r"(mask));
    /* matching device: keep the high half available until the low store completes. */
    asm("" : "+r"(hi) : "m"(name.lo));
    name.hi = hi;
    /* matching device: expand nonzero bytes after copying the high half. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask), "m"(name.hi));
    Words data;
    /* matching device: load the subject after the mask is ready. */
    asm("lq %0,%1" : "=r"(data) : "m"(value->lo), "r"(mask));
    data = (Words)__builtin_mips5900_pand((Pair)data, (Pair)mask);
    Words eq = __builtin_mips5900_pceqw(data, lo);
    s32 result;
    /* matching device: reduce the four word comparisons to one flag. */
    asm("ppach %0,$0,%1\n\tnot %0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    s32 found = 0;
    if (result)
        found = func_0044BDD8(value->hi, hi) != 0;
    if ((u8)found) {
        Name extra;
        fixedCamera(extra, D_006BA648, true);
    }
}
