/* Draws one named texture over the whole screen, offset by a fraction of its size. Names are inferred. */
/* matching device: -fforce-addr keeps every packet store relative to the pointer after the first register write. */
#include "common.h"

/* Key fields inferred from the hash and equality checks in func_003B7A00. */
struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
};

extern "C" {
void func_003AFC08(Key *);
void *func_003B7A00(void *, Key *);
s32 func_003B76D0(void *, void *);
/* matching device: the packet helpers take and return whole-quadword pointers here;
   their own files use u64 and byte pointers. */
s128 *func_003B7740(void *, f32);
/* matching device: the end of the packet is passed too; the definition does not name that argument. */
void func_003B7798(void *, s128 *);
s128 *func_003AFE00(s128 *, s32);
s128 *func_003B0AA8(s128 *, u64, u64, u64, u64, u64);
s32 func_003AFB68(void *, s32);
u64 func_003B11D0(s32, s32, s32, s32, f32); /* RGBAQ */
u64 func_003B1230(s32, s32); /* UV */
u64 func_003B1248(s32, s32, s32); /* XYZ2 */
s32 *func_0028A31C(void);
s32 func_0028A53C(s32 *, const char *);
void func_0028A554(s32 *, s32, s32 *, s32 *);
extern void **D_00649434;
extern s32 D_00649DC4; /* screen height */
}

/* matching device: each packet quadword joins two 64-bit values in a fresh register. */
static inline s128 join(u64 lo, u64 hi)
{
    s128 q;
    asm volatile("pcpyld %0,%1,%2" : "=r"(q) : "r"(hi), "r"(lo));
    return q;
}

/* Sets one GS register: a DMA tag with FLUSH and DIRECT, a GIF tag for A+D, then the register. */
static inline s128 *setRegister(s128 *packet, u64 reg, u64 value)
{
    packet[0] = join(0x10000002, 0x5000000211000000ULL);
    packet[1] = join(0x1000000000008001ULL, 0xE);
    packet[2] = join(value, reg);
    return packet + 3;
}

extern "C" void func_00292FF8(const char *name, f32 x, f32 y)
{
    /* matching device: the key occupies two quadwords before the texture id. */
    Key key __attribute__((aligned(16)));
    s32 id = func_0028A53C(func_0028A31C(), name);
    if (id < 0)
        return;

    void *manager = D_00649434[9];
    func_003AFC08(&key);
    key.data = &id;
    key.count = 1;
    void *entry = func_003B7A00(manager, &key);
    func_003B76D0(manager, entry);

    s128 *packet = func_003B7740(manager, 0.0f);
    packet = setRegister(packet, 0x42, 0x8000000064ULL); /* ALPHA_1 */
    packet = setRegister(packet, 0x08, 0xFF000FFF); /* CLAMP_1 */
    packet = setRegister(packet, 0x47, 0x30002); /* TEST_1 */
    packet = func_003AFE00(packet, func_003AFB68(entry, 0));

    s32 width, height;
    func_0028A554(func_0028A31C(), id, &width, &height);
    width *= 16;
    height *= 16;
    s32 u = (s32)(x * 4096.0f);
    s32 v = (s32)(y * 4096.0f);
    u64 bottomRight = func_003B1248(0x9000, (0x800 + D_00649DC4 / 2) << 4, 0);
    u64 topLeft = func_003B1248(0x7000, (0x800 - D_00649DC4 / 2) << 4, 0);
    u64 uv0 = func_003B1230(u + 8, v + 8);
    u64 uv1 = func_003B1230(width + u + 8, height + v + 8);
    u64 color = func_003B11D0(128, 128, 128, 128, 1.0f);
    packet = func_003B0AA8(packet, topLeft, bottomRight, uv0, uv1, color);
    func_003B7798(manager, packet);
}
