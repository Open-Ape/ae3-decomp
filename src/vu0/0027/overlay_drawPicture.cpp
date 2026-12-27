/* Draws a full-screen textured quad whose four corners are transformed by a matrix. The blend amount comes from
 * the inverse of the color's alpha. Struct and field names are inferred. */
#include "m2c_ee_packed.h"

struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
};
typedef float Vec __attribute__((vector_size(16)));

extern "C" {
void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
s32 RenderContext_useState(void *, void *);
/* matching device: the packet pointer is typed by quadword here and returned as u32 in the definition. */
s128 *RenderContext_beginPacket(void *, f32);
/* matching device: the end of the packet is passed too; the definition does not name that argument. */
void RenderContext_endPacket(void *, s128 *);
s32 *getTexDb(void);
s32 TexDb_findText(s32 *, const char *);
/* matching device: the packet pointer is typed by quadword here and by doubleword in the definition. */
s128 *TexDb_writeScreenTexture(s32 *, s128 *, s32);
/* matching device: the packet pointer is typed by quadword here and by doubleword in the definition. */
s128 *dmaPacket_addGsRegister(s128 *, u64, u64);
/* matching device: the last argument is 32-bit here and 64-bit in the definition; it sets the order in which the
 * arguments are loaded. The packet pointer is typed by quadword. */
s128 *dmaPacket_addTag(s128 *, s32, s32, s64, u32, s32);
extern s32 pictureHeight;
extern const char D_006ED758[];
}

static inline Vec corner(f32 x, f32 y, f32 z, f32 w) { return (Vec)m2c_ee_vec4_bits(x, y, z, w); }

static inline Vec transform(const Vec *m, Vec p)
{
    Vec v = __builtin_mips5900_vmulbc(15, m[0], p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, m[1], p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, m[2], p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, m[3], p, 8, v);
}

static inline Vec scaled(Vec v, Vec scale) { return __builtin_mips5900_vmul(15, v, scale, v); }
static inline Vec moved(Vec v, Vec offset) { return __builtin_mips5900_vadd(15, v, offset, v); }
static inline Vec fixed4(Vec v) { return (Vec)__builtin_mips5900_vftoi4(15, v, v); }

/* matching device: read the low word of a 128-bit register with an explicit sll. */
static inline s32 low(s128 v)
{
    s32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Packs the fixed-point x and y of a corner. */
static inline s32 position(Vec v)
{
    s128 xy = (s128)v;
    s32 x = low(xy), y = low(m2c_ee_prot3w(xy));
    return (y << 16) | x;
}

/* matching device: volatile pcpyld keeps the packet words in written order. A macro lets a pinned register reach
 * the instruction directly. */
#define pack(hi, lo) __extension__ ({ \
    s128 packed_; \
    asm volatile("pcpyld %0,%1,%2" : "=r"(packed_) : "r"((u64)(hi)), "r"((u64)(lo))); \
    packed_; \
})
#define XYZ(xy) (0xFFFF000000000000ULL | (xy))

static inline void submitKey(void *ctx, Key &key, f32 sort)
{
    /* matching device: reserve t6 and t7 so the sort address uses t5.
     * Save the texture returned in v0 before setting up the call. */
    register s32 t6 asm("t6"), t7 asm("t7");
    asm("" : "=r"(t6), "=r"(t7));
    asm("" : "+f"(sort) : "r"(t6), "r"(t7) : "v0");
    /* matching device: prepare a0 before the sort store in the call delay slot. */
    register void *context asm("a0") = ctx;
    asm("" : "+f"(sort) : "r"(context));
    key.sort = sort;
    key.data = 0;
    key.count = 0;
    RenderContext_useState(ctx, RenderContext_getState(context, &key));
}

extern "C" void overlay_drawPicture(void *ctx, const Vec *matrix, u64 color)
{
    Key key;
    GsState_construct(&key);
    s32 texture = TexDb_findText(getTexDb(), D_006ED758);
    submitKey(ctx, key, 100000.0f);

    /* matching device: hold the packet pointer in s8. */
    register s128 *p asm("$30") = RenderContext_beginPacket(ctx, 0.0f);
    s128 *q = TexDb_writeScreenTexture(getTexDb(), p, texture);

    /* (255 - alpha) / 2 in the upper word: the fixed blend amount. */
    s64 alpha = 255;
    alpha -= color >> 24;
    alpha <<= 31;
    alpha >>= 32;
    alpha <<= 32;
    alpha |= 0x64;
    q = dmaPacket_addGsRegister(q, 0x42, alpha);
#ifdef VERSION_SCPS_15096
    p = dmaPacket_addGsRegister(q, 0x47, 0x31001);
#else
    q = dmaPacket_addGsRegister(q, 0x47, 0x31001);
#endif

    Vec tl = transform(matrix, corner(-1, -1, 0, 1));
    Vec tr = transform(matrix, corner(1, -1, 0, 1));
    Vec bl = transform(matrix, corner(-1, 1, 0, 1));
    Vec br = transform(matrix, corner(1, 1, 0, 1));

#ifdef VERSION_SCPS_15096
    Vec scale = corner(256, pictureHeight * 0.5f, 0, 1);
#else
    /* matching device: hold the screen height in s4, where the texture coordinate is then built. */
    register s32 height asm("s4") = pictureHeight;
    Vec scale = corner(256, height * 0.5f, 0, 1);
#endif
    Vec offset = corner(2048, 2048, 0, 0);
    Vec tl1 = scaled(tl, scale), tr1 = scaled(tr, scale), bl1 = scaled(bl, scale), br1 = scaled(br, scale);
    Vec tl2 = moved(tl1, offset), tr2 = moved(tr1, offset), bl2 = moved(bl1, offset), br2 = moved(br1, offset);
    Vec tl3 = fixed4(tl2), tr3 = fixed4(tr2), bl3 = fixed4(bl2), br3 = fixed4(br2);
    s32 tlPos = position(tl3);
    s32 trPos = position(tr3);
    s32 blPos = position(bl3);
    s32 brPos = position(br3);

#ifdef VERSION_SCPS_15096
    const u64 topLeft = 8;
    const u64 topRight = 0x2008;
#else
    s64 v = (s64)height << 4;
    v += 8;
    v <<= 16;
    u64 uvLeft = v | 8;
    /* matching device: hold the last texture coordinate in s6. */
    register u64 uvRight asm("s6") = v | 0x2008;
#endif

#ifdef VERSION_SCPS_15096
    q = dmaPacket_addTag(p, 8, 0x10, 0, 0, 0x50000008);
#else
    q = dmaPacket_addTag(q, 8, 0x10, 0, 0, 0x50000008);
#endif
    u64 xy0 = tlPos, xy1 = trPos, xy2 = blPos, xy3 = brPos;
    q[0] = pack(0x5135135135130ULL, (53ULL << 58) | 0x8001);
#ifdef VERSION_SCPS_15096
    /* The texture covers 448 lines even when the display height changes. */
    q[1] = pack(topLeft, 0x15C);
    q[2] = pack(XYZ(xy0), color);
    q[3] = pack(color, topRight);
    /* matching device: keep the lower left texture coordinate separate from the packed output. */
    register u64 uvLeft asm("t5") = 0x1C080008;
    s128 packedLeft;
    asm volatile("pcpyld %0,%1,%2" : "=&r"(packedLeft) : "r"(uvLeft), "r"(XYZ(xy1)));
    q[4] = packedLeft;
    q[5] = pack(XYZ(xy2), color);
    q[6] = pack(color, 0x1C082008);
#else
    u64 uv = 8;
    q[1] = pack(uv, 0x15C);
    q[2] = pack(XYZ(xy0), color);
    uv = 0x2008;
    q[3] = pack(color, uv);
    q[4] = pack(uvLeft, XYZ(xy1));
    q[5] = pack(XYZ(xy2), color);
    q[6] = pack(color, uvRight);
#endif
    q[7] = pack(0, XYZ(xy3));
    p = q + 8;
    RenderContext_endPacket(ctx, p);
}
