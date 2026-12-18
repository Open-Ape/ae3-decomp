/* matching device: -fno-delayed-branch preserves the order of the coordinate updates around the XYZ calls. */
#include "common.h"

/* Key layout inferred from the six words read by func_003B7A00. */
typedef struct {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
} Key;

typedef struct {
    Key key;
    u8 pad[8];
    s32 id;
    s32 texWidth, texHeight;
    s32 height;
} SpriteWork;

s32 *func_0028A31C(void);
void func_0028A554(s32 *, s32, s32 *, s32 *);
s32 func_003AFB68(void *, s32);
void func_003AFC08(Key *);
u64 *func_003AFE00(u64 *, s32);
u64 *func_003AFE58(u64 *, u64, u64);
u64 *func_003B0AA8(u64 *, u64, u64, u64, u64, u64);
u64 func_003B1230(s32, s32);
u64 func_003B1248(s32, s32, s32);
s32 func_003B76D0(void *, void *);
u32 func_003B7740(void *, f32);
void func_003B7798(void *, u64 *);
void *func_003B7A00(void *, Key *);
extern void **D_00649434;

void func_0031A600(s32 id, s32 x, s32 y, s32 width, s32 height, u32 color,
                   s32 depth, s32 index, u8 flags)
{
    SpriteWork work;
    u64 *packet;
    u64 mode;
    void *entry;
    /* matching device: keep the rectangle, color and manager in saved registers
     * during the packet calls. The flag register becomes the first XYZ below. */
    register s32 left asm("s1") = x;
    asm("" : "+r"(left));
    register s32 top asm("s2") = y;
    asm("" : "+r"(top));
    register u64 rgba asm("s3") = color;
    register s32 z asm("s6") = depth;
    asm("" : "+r"(z));
    register s32 span asm("s7") = width;

    /* matching device: store the height before loading the manager. */
    asm("sw %1,%0" : "=m"(work.height) : "r"(height));
    asm("" : "+m"(work.height));
    work.id = id;
    /* matching device: form the indexed address in t3 after preparing the key in a0. */
    register u32 offset asm("t3") = (u32)index * 4;
    void **base = D_00649434;
    register Key *key asm("a0") = &work.key;
    asm("" : "+r"(key) : "m"(work.height), "m"(work.id));
    /* matching device: add the table base in t3 while a0 holds the key. */
    asm("addu %0,%0,%1" : "+r"(offset) : "r"(base), "r"(key));
    /* matching device: reserve s4 for the manager and s5 for the flag. */
    register void *manager asm("s4") = *(void **)offset;
    register s32 enabled asm("s5") = flags;
    func_003AFC08(key);
    work.key.data = &work.id;
    work.key.count = 1;
    entry = func_003B7A00(manager, &work.key);
    func_003B76D0(manager, entry);

    packet = (u64 *)func_003B7740(manager, 0.0f);
    packet = func_003AFE00(packet, func_003AFB68(entry, 0));
    packet = func_003AFE58(packet, 0x42, 0x8000000044ULL);
    packet = func_003AFE58(packet, 8, 5);
    mode = enabled ? 0x20 : 0;
    packet = func_003AFE58(packet, 0x14, enabled ? mode | 0x40 : mode);
    func_0028A554(func_0028A31C(), work.id, &work.texWidth, &work.texHeight);

    /* matching device: advance x at the first XYZ call, then prepare depth
     * before saving its result in s5 and moving the right edge into a0. */
    s32 firstX = left;
    asm("" : "+r"(span));
    left += span;
    asm("" : "+r"(left));
    u64 first = func_003B1248(firstX, top, z);
    s32 h = work.height;
    /* matching device: set a2 before saving the first result in s5. */
    register s32 secondZ asm("a2") = z;
    register u64 xyz0 asm("s5") = first;
    asm("" : "+r"(xyz0) : "r"(secondZ));
    asm("" : "+r"(left) : "r"(xyz0));
    /* matching device: supply the right edge in a0 before advancing the lower edge. */
    register s32 right asm("a0") = left;
    asm("" : "+r"(top) : "r"(right));
    top += h;
    asm("" : "+r"(top));
    /* matching device: keep both 64-bit arguments live across the final UV call. */
    register u64 xyz1 asm("s1") = func_003B1248(right, top, secondZ);
    register u64 uv0 asm("s0") = func_003B1230(0, 0);
    u64 uv1 = func_003B1230(work.texWidth * 16, work.texHeight * 16);
    func_003B7798(manager, func_003B0AA8(packet, xyz0, xyz1, uv0, uv1, rgba));
}
