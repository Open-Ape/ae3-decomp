#include "text_message.h"
#include "screen_layout.h"

typedef struct { u128 a, b; } Name;

s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
void Octaword_fromText(Name *, const char *);
s32 func_001E8BE8(const char *, const char *, const Name *);
void func_001E3F70(void *);
void func_001E7708(void *, s128);
void func_001E744C(void *, s32);
void func_001E7490(void *, s32);
void func_001E7484(void *, s32);
void func_001E7464(void *, s32);
f32 func_001E74AC(void *, f32);
void func_001E4BC4(void *, f32, f32, f32, f32, f32, u32);
void func_001E4A64(void *, f32, f32, f32, f32, f32, u32);
u8 func_001E7470(void *);
void func_001E45A0(void *, s32);

static inline void *get(TextMessage *p) { return (void *)func_003704E8(p->handle); }

/* Shows a text of a file: "a" is the name of the file and "b" the key of the text. */
void func_002B5774(TextMessage *p, const char *a, const char *b)
{
    Name scratch, key;
    void *obj;
    f32 level;
    if ((u8)func_0037052C(p->handle))
        func_001F0268(get(p));
    Octaword_fromText(&key, p->styleName);
    level = 1.0f;
    p->handle = func_001E8BE8(a, b, &key);
    func_001E3F70(get(p));
    PLACE_LABEL(get(p), p->place);
    func_001E7708(get(p), p->size);
    func_001E744C(get(p), p->stays);
    func_001E7490(get(p), p->fadesIn);
    func_001E7484(get(p), p->instant);
    func_001E7464(get(p), p->centred);
    func_001E74AC(get(p), p->opacity);
    obj = get(p);
    if (!p->visible)
        level = 0;
    /* matching device: keep the final floating argument distinct. */
    register f32 padding asm("$f16") = 0;
    func_001E4BC4(obj, level, level, level, level, (f32)padding, 2);
    func_001E4A64(obj, level, level, level, level, 0.0f, 2);
    func_001E7470(get(p));
    func_001E45A0(get(p), p->showsNextPage);
}
