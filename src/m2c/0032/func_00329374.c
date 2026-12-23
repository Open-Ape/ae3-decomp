#include "common.h"
#include "m2c_macros.h"
typedef struct { s16 lo, hi; } Handle;

void *func_0016533C(Handle *);
void *func_00165578(Handle *, const s128 *, s128);
void func_0023CF94(void *);
void func_00332B90(void *);
void func_0033AAEC(void *);
void func_0033C35C(void *, s32);
void Octaword_fromText(s128 *, const char *);
extern char D_0070BDC8[];
extern char D_0070BDE0[];
extern char D_0070BDF8[];

static inline void copyHandle(Handle *dst, const Handle *src)
{
    /* matching device: keep the copy in t4. */
    register s32 word asm("t4");
    /* matching device: copy the two halfwords in the original unaligned access order. */
    __asm__ volatile("lwl %0,%3\n\tlwr %0,%4\n\tswl %0,%1\n\tswr %0,%2"
            : "=&r"(word), "=m"(((u8 *)dst)[3]), "=m"(*dst)
            : "m"(((const u8 *)src)[3]), "m"(*src));
}

void func_00329374(void *self, s32 on, u8 alternate) {
    Handle h;
    Handle temp;
    s128 key[2];
    const char *text;
    s32 i;
    u8 enabled;
    void *current;
    void *state;
    void *effect;

    enabled = on & 0xFF;
    if (enabled != 0) {
        state = self + 0xB4;
        current = M2C_FIELD(M2C_FIELD(self, void **, 0xB4), void **, 0xFC);
        if (M2C_FIELD(current, s32 *, 0x140) != 0) {
            func_0023CF94(current);
        }
        i = 0;
        func_0033AAEC(state);
        M2C_FIELD(self, s8 *, 0x131) = 0;
        func_00332B90(state);
        do {
            h.lo = -1;
            h.hi = -1;
            text = D_0070BDC8;
            if (i != 0) {
                if (alternate & 0xFF) {
                    text = D_0070BDE0;
                } else {
                    text = D_0070BDF8;
                }
            }
            s128 *position = (s128 *)(self + 0x120);
            i += 1;
            Octaword_fromText(key, text);
            func_00165578(&temp, key, *position);
            copyHandle(&h, &temp);
            effect = func_0016533C(&h);
            M2C_FIELD(effect, s32 *, 4) = 0;
            M2C_FIELD(effect, s32 *, 0) = 0x5A;
            M2C_FIELD(func_0016533C(&h), void **, 8) = position;
        } while (i < 2);
    } else {
        func_00332B90(M2C_FIELD(self, void **, 4));
        func_00332B90(self + 0x80);
    }
    M2C_FIELD(self, s8 *, 0x130) = enabled;
    func_0033C35C(self, 1);
}
