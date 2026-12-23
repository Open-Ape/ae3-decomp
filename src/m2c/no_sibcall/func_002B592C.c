#include "text_message.h"
#include "screen_layout.h"

s32 func_0037052C(s32);
s32 func_003704E8(s32);
void func_001F0268(void *);
extern const char D_006F7558[];
s32 func_001E8D68(const char *, const char *);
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

/* Shows any text, given as UTF-8. */
void func_002B592C(TextMessage *p, const char *text)
{
    void *obj;
    f32 level;
    if ((u8)func_0037052C(p->handle))
        func_001F0268(get(p));
    level = 1.0f;
    p->handle = func_001E8D68(D_006F7558, text);
    PLACE_LABEL(get(p), p->place);
    func_001E7708(get(p), p->size);
    func_001E744C(get(p), p->stays);
    func_001E7490(get(p), p->fadesIn);
    func_001E7484(get(p), p->instant);
    func_001E7464(get(p), p->centred);
    func_001E74AC(get(p), p->opacity);
    obj = get(p);
    f32 zero = 0.0f;
    if (!p->visible)
        level = zero;
    func_001E4BC4(obj, level, level, level, level, zero, 2);
    func_001E4A64(obj, level, level, level, level, 0.0f, 2);
    func_001E7470(get(p));
    func_001E45A0(get(p), p->showsNextPage);
}
