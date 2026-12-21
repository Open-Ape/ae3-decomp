#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of float words before combining the four lanes. */
static inline Vec vec(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* Each controller occupies 0xE0 bytes. The smaller tracks start at +0x12B0
   after the 0x50-byte settings block. */

extern "C" {
extern u8 D_006A34F0[];
extern const char D_006BE340[], D_006BE360[], D_006BE370[], D_006BE388[];
extern const char D_006BE398[], D_006BEB98[], D_006BEBA8[], D_006BEBB8[];
extern const char D_006BEBC8[], D_006BEBD8[], D_006BEBE8[], D_006BEC00[];
extern const char D_006BEC18[], D_006BEC28[], D_006BEC38[], D_006BEC48[];
extern const char D_006BEC60[], D_006BEC78[], D_006BEC90[], D_006BECA8[];
extern const char D_006BECC0[], D_006BECD8[], D_006BECE0[], D_006BECE8[];
extern const char D_006BECF0[], D_006BECF8[], D_006BED00[], D_006BED08[];
extern const char D_006BED10[], D_006BED18[], D_006BED20[], D_006BED28[];
extern const char D_006BED30[], D_006BED38[], D_006BED40[], D_006BED48[];
extern const char D_006BED50[], D_006BED58[], D_006BED60[], D_006BED68[];
extern const char D_006BED70[], D_006BED78[], D_006BED80[], D_006BED88[];
extern const char D_006BED90[], D_006BED98[], D_006BEDA0[], D_006BEDA8[];
extern const char D_006BEDB0[], D_006BEDB8[], D_006BEDC0[], D_006BEDC8[];
extern const char D_006BEDD0[], D_006BEDD8[], D_006BEDE0[], D_006BEDE8[];
extern const char D_006BEDF0[], D_006BEDF8[], D_006BEE00[], D_006BEE08[];
extern const char D_006BEE10[], D_006BEE18[], D_006BEE20[], D_006BEE30[];
extern const char D_006BEE40[], D_006BEE58[];
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010D13C(void *, void *, const char *, s32, s32);
void func_0010D6D4(void *, void *, const char *, s32);
void func_0010D090(void *, Vec);
void func_0010D080(void *, Vec);
void func_0010D0BC(void *, Vec);
void func_0010CD14(void *);
s32 func_00112CC4();
void func_0010D1AC(void *, const char *);
void func_0010C6E4(void *);
}

#define AT(type, offset) (*(type *)(self + (offset)))

/* matching device: -fno-optimize-sibling-calls keeps the last track setup before the return. */
extern "C" void func_0046D4AC(u8 *self, void *owner)
{
    func_0010D3DC(self);
    func_0010D3DC(self + 0xE0);
    /* matching device: keep the second controller in s6 through its name binding. */
    register u8 *controller asm("s6") = self + 0xE0;
    func_0010D3DC(self + 0x1C0);
    func_0010D3DC(self + 0x2A0);
    func_0010D3DC(self + 0x380);
    func_0010D3DC(self + 0x460);
    func_0010D3DC(self + 0x540);
    func_0010D3DC(self + 0x620);
    func_0010D3DC(self + 0x700);
    func_0010D3DC(self + 0x7E0);
    func_0010D3DC(self + 0x8C0);
    func_0010D3DC(self + 0x9A0);
    func_0010D3DC(self + 0xA80);
    func_0010D3DC(self + 0xB60);
    func_0010D3DC(self + 0xC40);
    u8 *part = self + 0xD20;
    for (s32 i = 2; i != -1; --i, part += 0xE0)
        func_0010D3DC(part);
    func_0010D3DC(self + 0xFC0);
    u8 *other = self + 0x10A0;
    for (s32 i = 1; i != -1; --i, other += 0xE0)
        func_0010D3DC(other);
    func_0010C6E4(self + 0x1260);
    AT(void *, 0x1260) = D_006A34F0;

    func_0010D530(self + 0x12B0);
    func_0010D530(self + 0x1330);
    func_0010D530(self + 0x13B0);
    func_0010D530(self + 0x1430);
    func_0010D530(self + 0x14B0);
    func_0010D530(self + 0x1530);
    func_0010D530(self + 0x15B0);
    func_0010D530(self + 0x1630);
    func_0010D530(self + 0x16B0);
    func_0010D530(self + 0x1730);
    func_0010D530(self + 0x17B0);
    func_0010D530(self + 0x1830);
    func_0010D530(self + 0x18B0);
    func_0010D530(self + 0x1930);
    func_0010D530(self + 0x19B0);
    func_0010D530(self + 0x1A30);
    func_0010D530(self + 0x1AB0);
    func_0010D530(self + 0x1B30);
    func_0010D530(self + 0x1BB0);
    func_0010D530(self + 0x1C30);
    func_0010D530(self + 0x1CB0);
    func_0010D530(self + 0x1D30);
    func_0010D530(self + 0x1DB0);
    func_0010D530(self + 0x1E30);
    func_0010D530(self + 0x1EB0);
    func_0010D530(self + 0x1F30);
    func_0010D530(self + 0x1FB0);
    func_0010D530(self + 0x2030);
    func_0010D530(self + 0x20B0);
    func_0010D530(self + 0x2130);
    func_0010D530(self + 0x21B0);
    func_0010D530(self + 0x2230);
    func_0010D530(self + 0x22B0);
    func_0010D530(self + 0x2330);
    func_0010D530(self + 0x23B0);
    func_0010D530(self + 0x2430);
    func_0010D530(self + 0x24B0);
    func_0010D530(self + 0x2530);
    func_0010D530(self + 0x25B0);
    func_0010D530(self + 0x2630);
    func_0010D530(self + 0x26B0);
    func_0010D530(self + 0x2730);
    func_0010D530(self + 0x27B0);
    func_0010D530(self + 0x2830);
    func_0010D530(self + 0x28B0);

    func_0010D13C(self, owner, D_006BE340, 0, 0x70);
    func_0010D13C(controller, owner, D_006BE388, 8, 0x61);
    func_0010D1AC(controller, D_006BEBA8);
    func_0010D13C(self + 0x1C0, owner, D_006BE398, 0, 0x70);
    func_0010D13C(self + 0x2A0, owner, D_006BE370, 0, 0x70);
    func_0010D13C(self + 0x380, owner, D_006BE360, 0, 0x70);
    func_0010D13C(self + 0x460, owner, D_006BEBB8, 0, 0x70);
    func_0010D13C(self + 0x540, owner, D_006BEB98, 8, 0x43);
    func_0010D1AC(self + 0x540, D_006BEBC8);
    func_0010D13C(self + 0x620, owner, D_006BEB98, 8, 0x43);
    func_0010D1AC(self + 0x620, D_006BEBD8);
    Vec scale = vec(0.7f, 0.7f, 0.7f, 0);
    func_0010D090(self + 0x540, scale);
    func_0010D090(self + 0x620, scale);
    func_0010D13C(self + 0x7E0, owner, D_006BEBE8, 0, 0x70);
    func_0010D13C(self + 0x8C0, owner, D_006BEC00, 0, 0x70);
    func_0010D13C(self + 0x700, owner, D_006BEC18, 0, 0x70);
    func_0010D13C(self + 0x9A0, owner, D_006BEC28, 0, 0x30);
    func_0010D13C(self + 0xA80, owner, D_006BEC38, 0, 0x10);
    if (func_00112CC4() == 0)
        func_0010D13C(self + 0xB60, owner, D_006BEC60, 8, 1);
    else
        func_0010D13C(self + 0xB60, owner, D_006BEC48, 8, 1);
    func_0010D1AC(self + 0xB60, D_006BEBA8);
    func_0010D13C(self + 0xC40, owner, D_006BEC90, 0, 0x30);
    func_0010D13C(self + 0xD20, owner, D_006BEC78, 0, 0x10);
    func_0010D13C(self + 0xE00, owner, D_006BEC78, 0, 0x10);
    func_0010D13C(self + 0xEE0, owner, D_006BEC78, 0, 0x10);
    func_0010D13C(self + 0xFC0, owner, D_006BECA8, 0, 0x10);
    func_0010D080(self + 0xC40, vec(0, 47, 174, 0));
    func_0010D0BC(self + 0xC40, vec(0, 0, -1, 0));
    func_0010D080(self + 0xD20, vec(0, -613, 352, 0));
    func_0010D080(self + 0xE00, vec(0, -620, 366, 0));
    func_0010D080(self + 0xEE0, vec(0, -626, 383, 0));
    func_0010D080(self + 0xFC0, vec(0, -633, 400, 0));

    if (func_00112CC4() == 1) {
        func_0010D13C(self + 0x10A0, owner, D_006BECC0, 0, 0x10);
        func_0010D13C(self + 0x1180, owner, D_006BECC0, 0, 0x10);
        func_0010CD14(self + 0x10A0);
        func_0010CD14(self + 0x1180);
    }
    AT(bool, 0x129A) = true;
    AT(f32, 0x129C) = 1.0f;
    AT(f32, 0x12A0) = 1.0f;
    AT(f32, 0x12A4) = 0.2f;
    AT(f32, 0x12A8) = 0.1f;

    func_0010D6D4(self + 0x12B0, owner, D_006BECD8, 1);
    func_0010D6D4(self + 0x1330, owner, D_006BECE0, 1);
    func_0010D6D4(self + 0x13B0, owner, D_006BECE8, 1);
    func_0010D6D4(self + 0x1430, owner, D_006BECF0, 1);
    func_0010D6D4(self + 0x14B0, owner, D_006BECF8, 1);
    func_0010D6D4(self + 0x1530, owner, D_006BED00, 1);
    func_0010D6D4(self + 0x15B0, owner, D_006BED08, 1);
    func_0010D6D4(self + 0x1630, owner, D_006BED10, 1);
    func_0010D6D4(self + 0x16B0, owner, D_006BED18, 1);
    func_0010D6D4(self + 0x1730, owner, D_006BED20, 1);
    func_0010D6D4(self + 0x17B0, owner, D_006BED28, 1);
    func_0010D6D4(self + 0x1830, owner, D_006BED30, 1);
    func_0010D6D4(self + 0x18B0, owner, D_006BED38, 1);
    func_0010D6D4(self + 0x1930, owner, D_006BED40, 1);
    func_0010D6D4(self + 0x19B0, owner, D_006BED48, 1);
    func_0010D6D4(self + 0x1A30, owner, D_006BED50, 1);
    func_0010D6D4(self + 0x1AB0, owner, D_006BED58, 1);
    func_0010D6D4(self + 0x1B30, owner, D_006BED60, 1);
    func_0010D6D4(self + 0x1BB0, owner, D_006BED68, 1);
    func_0010D6D4(self + 0x1C30, owner, D_006BED70, 1);
    func_0010D6D4(self + 0x1CB0, owner, D_006BED78, 1);
    func_0010D6D4(self + 0x1D30, owner, D_006BED80, 1);
    func_0010D6D4(self + 0x1DB0, owner, D_006BED88, 1);
    func_0010D6D4(self + 0x1E30, owner, D_006BED90, 1);
    func_0010D6D4(self + 0x1EB0, owner, D_006BED98, 1);
    func_0010D6D4(self + 0x1F30, owner, D_006BEDA0, 1);
    func_0010D6D4(self + 0x1FB0, owner, D_006BEDA8, 1);
    func_0010D6D4(self + 0x2030, owner, D_006BEDB0, 1);
    func_0010D6D4(self + 0x20B0, owner, D_006BEDB8, 1);
    func_0010D6D4(self + 0x2130, owner, D_006BEDC0, 1);
    func_0010D6D4(self + 0x21B0, owner, D_006BEDC8, 1);
    func_0010D6D4(self + 0x2230, owner, D_006BEDD0, 1);
    func_0010D6D4(self + 0x22B0, owner, D_006BEDD8, 1);
    func_0010D6D4(self + 0x2330, owner, D_006BEDE0, 0);
    func_0010D6D4(self + 0x23B0, owner, D_006BEDE8, 0);
    func_0010D6D4(self + 0x2430, owner, D_006BEDF0, 0);
    func_0010D6D4(self + 0x24B0, owner, D_006BEDF8, 0);
    func_0010D6D4(self + 0x2530, owner, D_006BEE00, 0);
    func_0010D6D4(self + 0x25B0, owner, D_006BEE08, 0);
    func_0010D6D4(self + 0x2630, owner, D_006BEE10, 0);
    func_0010D6D4(self + 0x26B0, owner, D_006BEE18, 0);
    func_0010D6D4(self + 0x2730, owner, D_006BEE20, 1);
    func_0010D6D4(self + 0x27B0, owner, D_006BEE30, 1);
    AT(bool, 0x16AB) = true;
    AT(bool, 0x18AB) = true;
    AT(bool, 0x192B) = true;
    AT(bool, 0x19AB) = true;
    AT(bool, 0x1A2B) = true;
    AT(bool, 0x1AAB) = true;
    AT(bool, 0x1BAB) = true;
    AT(bool, 0x1C2B) = true;
    AT(bool, 0x20AB) = true;
    AT(bool, 0x212B) = true;
    AT(bool, 0x222B) = true;
    AT(bool, 0x27AB) = true;
    AT(bool, 0x282B) = true;
    AT(bool, 0x2829) = false;
    func_0010D6D4(self + 0x28B0, owner, D_006BEE40, 0);
    AT(bool, 0x2929) = false;
    func_0010D6D4(self + 0x2830, owner, D_006BEE58, 0);
}
