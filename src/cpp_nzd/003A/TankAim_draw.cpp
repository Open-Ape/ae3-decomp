#include "common.h"

/* Sort key, data list and its length, set up by the constructor. */
struct Key;
extern "C" void GsState_construct(Key *);
struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
    Key() { GsState_construct(this); }
};
struct Context;
struct Name { s128 lo, hi; };
/* Scroll position of the frame and its opacity. */
union Value { f32 f; s32 i; };
struct Frame { Value scroll, opacity; };

extern "C" {
extern Context **renderContexts;
extern const Name D_0071F890;
void *getTexDb(void);
s32 TexDb_find(void *, const Name &);
void *RenderContext_getState(Context *, const Key *);
s32 RenderContext_useState(Context *, void *);
/* matching device: the packet is a pointer here; the definition returns an integer. */
u64 *RenderContext_beginPacket(Context *, f32);
/* matching device: the packet end is passed as a pointer here; the definition takes the address as an s32. */
void RenderContext_endPacket(Context *, u64 *);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
s32 GsStateEntry_useTexture(void *, s32);
u64 *dmaPacket_addTextureSettings(u64 *, s32);
u64 *dmaPacket_addUvSprite(u64 *, u64, u64, u64, u64, u64);
/* matching device: the last word is declared with 32 bits here; the definition takes 64 and uses the low half. */
u64 *dmaPacket_addTag(u64 *, s32, s32, s64, u32, s32);
u32 fptoui(f32);
}

/* Screen coordinates have four fraction bits. */
#define FIXED(v) ((u64)(v) << 4)

/* matching device: the packet is written through a union, so its stores keep their order with other memory. */
union Word { u64 d; f64 f; };

/* Draws the scrolling frame around the sight. */
extern "C" void TankAim_draw(Frame *frame)
{
    if (frame->opacity.f == 0.0f)
        return;
    Name name = D_0071F890;
    s32 id = TexDb_find(getTexDb(), name);
    if (id < 0)
        return;
    Context *context = renderContexts[11];
    Key key;
    key.data = &id;
    key.sort = 100000.0f;
    key.count = 1;
    void *entry = RenderContext_getState(context, &key);
    RenderContext_useState(context, entry);
    u64 *p = RenderContext_beginPacket(context, 0.0f);
    p = dmaPacket_addGsRegister(p, 0x42, 0x8000000044ULL);
    p = dmaPacket_addGsRegister(p, 8, 0);
    p = dmaPacket_addGsRegister(p, 0x47, 0x30002);
    s32 texture = GsStateEntry_useTexture(entry, 0);
    u64 color = 0x408040;
    color |= fptoui(frame->opacity.f * 100.0f) << 24;
    p = dmaPacket_addTextureSettings(p, texture);
    p = dmaPacket_addUvSprite(p, 0x7CC07F00, 0x7F808100, 0, 0x40002E0, color);
    p = dmaPacket_addUvSprite(p, 0x83408100, 0x80807F00, 0, 0x40002E0, color);
    p = dmaPacket_addTag(p, 6, 0x10, 0, 0, 0x50000006);
    ((Word *)p)[0].d = 0xA400000000008001ULL;
    ((Word *)p)[1].d = 0x5353535310ULL;
    ((Word *)p)[2].d = 0x15C;
    ((Word *)p)[3].d = color;
    ((Word *)p)[4].d = 0x2E0;
    ((Word *)p)[5].d = 0x7F007CC0;
    ((Word *)p)[6].d = 0x40002E0;
    ((Word *)p)[7].d = 0x7F007F80;
    ((Word *)p)[8].d = 0;
    ((Word *)p)[9].d = 0x81007CC0ULL;
    ((Word *)p)[10].d = 0x4000000;
    ((Word *)p)[11].d = 0x81007F80ULL;
    p += 12;
    p = dmaPacket_addTag(p, 6, 0x10, 0, 0, 0x50000006);
    ((Word *)p)[0].d = 0xA400000000008001ULL;
    ((Word *)p)[1].d = 0x5353535310ULL;
    ((Word *)p)[2].d = 0x15C;
    ((Word *)p)[3].d = color;
    ((Word *)p)[4].d = 0x4000000;
    ((Word *)p)[5].d = 0x7F008080;
    ((Word *)p)[6].d = 0;
    ((Word *)p)[7].d = 0x7F008340;
    ((Word *)p)[8].d = 0x40002E0;
    ((Word *)p)[9].d = 0x81008080ULL;
    ((Word *)p)[10].d = 0x2E0;
    ((Word *)p)[11].d = 0x81008340ULL;
    p += 12;
    u32 forward = (s32)(frame->scroll.f * 448.0f) % 224;
    s32 reverse = (224 - forward) % 224;
    u32 offset;
    offset = 0;
    for (s32 i = 0; i < 3; i++) {
        p = dmaPacket_addTag(p, 6, 0x10, 0, 0, 0x50000006);
        ((Word *)p)[0].d = 0xA400000000008001ULL;
        ((Word *)p)[1].d = 0x5353535310ULL;
        ((Word *)p)[2].d = 0x15C;
        ((Word *)p)[3].d = color;
        /* matching device: two views of one register store a 32-bit result as 64 bits without a move. */
        register s32 left0 asm("t1");
        register u64 left0Wide asm("t1");
        left0 = 0x2F0 | (reverse << 16);
        ((Word *)p)[4].d = left0Wide;
        ((Word *)p)[5].d = (offset + FIXED(1993)) | 0x7A600000;
        /* matching device: same two views. */
        register s32 right asm("t4");
        register u64 rightWide asm("t4");
        right = (reverse + 0x2D0) << 16;
        ((Word *)p)[6].d = 0x2F0 | rightWide;
        /* matching device: the integer and f64 views of one register keep the value in a3. */
        register u64 top asm("a3");
        register f64 topBits asm("a3");
        top = (offset + FIXED(2031)) | 0x7A600000;
        ((Word *)p)[7].f = topBits;
        /* matching device: same two views as left0. */
        register s32 left1 asm("t0");
        register u64 left1Wide asm("t0");
        left1 = 0x400 | (reverse << 16);
        ((Word *)p)[8].d = left1Wide;
        ((Word *)p)[9].d = (offset + FIXED(1993)) | 0x7B200000;
        /* matching device: same two views as left0. */
        register s32 right1 asm("a2");
        register u64 right1Wide asm("a2");
        right1 = 0x400 | right;
        ((Word *)p)[10].d = right1Wide;
        ((Word *)p)[11].d = (offset + FIXED(2031)) | 0x7B200000;
        p += 12;
        u64 next = offset + FIXED(36);
        offset = next;
    }
    offset = 0;
    for (s32 i = 0; i < 3; i++) {
        p = dmaPacket_addTag(p, 6, 0x10, 0, 0, 0x50000006);
        u32 w0 = forward << 16, v1 = (forward + 0x2D0) << 16;
        ((Word *)p)[0].d = 0xA400000000008001ULL;
        ((Word *)p)[1].d = 0x5353535310ULL;
        ((Word *)p)[2].d = 0x15C;
        ((Word *)p)[3].d = color;
        ((Word *)p)[4].d = 0x400 | w0;
        ((Word *)p)[5].d = (offset + FIXED(1993)) | 0x84E00000ULL;
        ((Word *)p)[6].d = 0x400 | v1;
        ((Word *)p)[7].d = (offset + FIXED(2031)) | 0x84E00000ULL;
        ((Word *)p)[8].d = 0x2F0 | w0;
        ((Word *)p)[9].d = (offset + FIXED(1993)) | 0x85A00000ULL;
        ((Word *)p)[10].d = 0x2F0 | v1;
        ((Word *)p)[11].d = (offset + FIXED(2031)) | 0x85A00000ULL;
        p += 12;
        u64 next = offset + FIXED(36);
        offset = next;
    }
    offset = 0;
    for (s32 i = 0; i < 3; i++) {
        p = dmaPacket_addTag(p, 6, 0x10, 0, 0, 0x50000006);
        u32 w0 = forward << 16, v1 = (forward + 0x2D0) << 16;
        ((Word *)p)[0].d = 0xA400000000008001ULL;
        ((Word *)p)[1].d = 0x5353535310ULL;
        ((Word *)p)[2].d = 0x15C;
        ((Word *)p)[3].d = color;
        ((Word *)p)[4].d = 0x2F0 | w0;
        ((Word *)p)[5].d = 0x7A40 | ((offset + FIXED(1983)) << 16);
        ((Word *)p)[6].d = 0x400 | w0;
        ((Word *)p)[7].d = 0x7B00 | ((offset + FIXED(1983)) << 16);
        ((Word *)p)[8].d = 0x2F0 | v1;
        ((Word *)p)[9].d = 0x7A40 | ((offset + FIXED(2027)) << 16);
        ((Word *)p)[10].d = 0x400 | v1;
        ((Word *)p)[11].d = 0x7B00 | ((offset + FIXED(2027)) << 16);
        p += 12;
        u64 next = offset + FIXED(42);
        offset = next;
    }
    offset = 0;
    for (s32 i = 0; i < 3; i++) {
        p = dmaPacket_addTag(p, 6, 0x10, 0, 0, 0x50000006);
        ((Word *)p)[0].d = 0xA400000000008001ULL;
        ((Word *)p)[1].d = 0x5353535310ULL;
        ((Word *)p)[2].d = 0x15C;
        ((Word *)p)[3].d = color;
        /* matching device: two views of one register store a 32-bit result as 64 bits without a move. */
        register s32 left0 asm("t2");
        register u64 left0Wide asm("t2");
        left0 = 0x400 | (reverse << 16);
        ((Word *)p)[4].d = left0Wide;
        ((Word *)p)[5].d = 0x8500 | ((offset + FIXED(1983)) << 16);
        /* matching device: same two views. */
        register s32 left1 asm("t1");
        register u64 left1Wide asm("t1");
        left1 = 0x2F0 | (reverse << 16);
        ((Word *)p)[6].d = left1Wide;
        /* matching device: an empty asm keeps the value in t0. */
        register u64 top asm("t0");
        asm("" : "=r"(top) : "0"(0x85C0 | ((offset + FIXED(1983)) << 16)));
        ((Word *)p)[7].d = top;
        /* matching device: same two views as left0. */
        register s32 right asm("t3");
        register u64 rightWide asm("t3");
        right = (reverse + 0x2D0) << 16;
        ((Word *)p)[8].d = 0x400 | rightWide;
        ((Word *)p)[9].d = 0x8500 | ((offset + FIXED(2027)) << 16);
        /* matching device: empty asms keep the last two values in a3 and a2. */
        register u64 right1 asm("a3");
        asm("" : "=r"(right1) : "0"(0x2F0 | rightWide));
        ((Word *)p)[10].d = right1;
        register u64 bottom asm("a2");
        asm("" : "=r"(bottom) : "0"(0x85C0 | ((offset + FIXED(2027)) << 16)));
        ((Word *)p)[11].d = bottom;
        p += 12;
        u64 next = offset + FIXED(42);
        offset = next;
    }
    RenderContext_endPacket(context, p);
}
