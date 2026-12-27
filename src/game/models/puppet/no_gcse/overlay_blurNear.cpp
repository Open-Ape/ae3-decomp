/*
 * Part of puppet.cpp: the overlay that takes the sharpness from what is near.
 * matching device: -fno-gcse, with which the constants of the packet are loaded in each turn of the loop.
 */
#include "game/types.h"
#include "game/models/i3d.h"
#include "game/models/puppet_screen.h"
#include "m2c_ee_packed.h"

typedef simd::Floats Floats;

extern "C" Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);

static inline Matrix multiply(const Matrix &a, const Matrix &b)
{
    Matrix product;
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* A lane of a vector: 0 to 3 for x, y, z, w. */
struct Lane {
    const simd::Vector *const vector;
    const s32 index;

    Lane(const simd::Vector *vector, s32 index) : vector(vector), index(index) {}
    operator f32() const
    {
        u128 shifted;
        /* matching device: the game's way to read a lane: shifts it into the lowest word. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->quad));
        f32 value;
        asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
        return value;
    }
};
static inline Lane lane(const simd::Vector &vector, s32 index) { return Lane(&vector, index); }

/* A point in the space of the matrix. */
static inline Floats transform(const simd::Vector *rows, Floats point)
{
    Floats sum = __builtin_mips5900_vmulbc(15, rows[0], point, 1, point);
    sum = __builtin_mips5900_vmaddbc(15, sum, rows[1], point, 2, sum);
    sum = __builtin_mips5900_vmaddbc(15, sum, rows[2], point, 4, sum);
    return __builtin_mips5900_vmaddbc(15, sum, rows[3], point, 8, sum);
}

static inline Floats makeFloats(f32 x, f32 y, f32 z, f32 w) { return (Floats)m2c_ee_vec4_bits(x, y, z, w); }

static inline f32 absoluteLate(f32 value)
{
    f32 result;
    /* matching device: written out, the instruction comes later than with the function of the compiler. */
    asm("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

static inline u64 corner(u64 x, u64 y, s64 depth)
{
    u64 position = (u64)depth << 32;
    position |= y << 20;
    position |= x;
    return position;
}

/* First the alpha of the picture becomes 0 behind the far end of the range, and in four steps behind nearer and nearer distances;
 * after each step a copy that is less sharp is drawn where the alpha is still set. */
extern "C" void overlay_blurNear(RenderContext *context, const Matrix *range, u64 color)
{
    color >>= 24;
    DrawKey key;
    GsState_construct(&key);
    s32 texture = TexDb_findText(getTexDb(), "freeAll");
    u32 page = i3dManager_getTexturePage();
    key.textures = &texture;
    key.textureCount = 1;
    key.sort = 100000.0f;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    u64 *packet = RenderContext_beginPacket(context, 0);
    SceneCamera *camera = D_0064943C[1];
    u64 half = (u64)pictureHeight / 2;
    const Matrix *second = I3dPreparedCamera_getViewToClip(camera);
    const Matrix *first = I3dPreparedCamera_getClipToScreen(camera);
    Matrix product = multiply(*first, *second);
    packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, BLEND_MIX_FIXED);
    packet = dmaPacket_addGsRegister(packet, GS_TEST_1, TEST_COLOR_ALWAYS);
    packet = dmaPacket_addSprite(packet, corner(0x7000, 0x800 - half, 0), corner(0x9000, 0x800 + half, 0), 0x80808080ULL);
    f32 middle = lane(range->row[3], 2);
    f32 extent = lane(range->row[2], 2);
    middle = absoluteLate(middle);
    extent = absoluteLate(extent);
    s32 opacity = (255 - color) >> 1;
    for (s32 i = 0; i < 4; i++) {
        f32 distance = (middle + extent * 0.5f) - (extent * i) * 0.3333333f;
        if (distance < 0)
            continue;
        simd::Vector position;
        Floats seen = transform(product.row, makeFloats(0, 0, distance, 1));
        position.quad = (u128)seen;
        s64 depth = (s32)(lane(position, 2) / lane(position, 3) * 16.0f);
        packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, BLEND_MIX_FIXED);
        packet = dmaPacket_addGsRegister(packet, GS_TEST_1, TEST_COLOR_IN_FRONT);
        u64 z = (u64)depth << 32;
        u64 topLeft = z | ((0x800 - half) << 20) | 0x7000;
        u64 bottomRight = z | ((0x800 + half) << 20) | 0x9000;
        packet = dmaPacket_addSprite(packet, topLeft, bottomRight, 0x808080);
        packet = gsPacket_addSpriteSettings(packet);
        for (s32 step = 0; step <= i; step++)
            packet = gsPacket_addShrinkStep(packet, page, TEST_COLOR_ALWAYS, step);
        packet = gsPacket_addEnlargeStep(packet, page, TEST_ALWAYS, i, opacity, 0, BLEND_MIX_ALPHA);
    }
    RenderContext_endPacket(context, packet);
}
