#include "common.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* The position at 0x10 is unpacked into the four consecutive words at 0x330. */
struct Record {
    s32 index;
    u8 pad04[12];
    Vec4 position;
    u8 pad20[0x310];
    f32 components[4];
    u8 pad340[0x30];
};
struct Source { u8 pad[0x80]; Vec4 position; u8 pad90[0x88]; s32 index; };

extern "C" {
void func_0051C9B0(Record *);
void func_00280310(void *, Record *, Vec4);
s32 func_0026AFAC(Source *);
void *func_0026A854(Source *);
Vec4 func_0026A8F4(void *, Vec4);
void func_00280328(void *, void *, Record *);
}

extern "C" void func_002803B4(void *self, void *arg, Source *source)
{
    Record record;
    func_0051C9B0(&record);
    record.index = source->index;
    func_00280310(self, &record, source->position);
    if (func_0026AFAC(source)) {
        record.position = func_0026A8F4(func_0026A854(source), record.position);
        record.components[0] = record.position[0];
        record.components[1] = record.position[1];
        record.components[2] = record.position[2];
        record.components[3] = record.position[3];
    }
    func_00280328(self, arg, &record);
}
