/* matching device: -fforce-addr retains indexed frame updates. */
#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name() {}
    Name(const Name &o) { v[0] = o.v[0]; v[1] = o.v[1]; }
};

struct Stats {
    u8 unk0;
    u8 unk1;
};


extern "C" {
f32 func_002ABCB4(u8 *);
int func_0029157C(void);
void *func_00207F78(void);
s32 func_002366F0(void);
bool func_002369F4(void);
void *func_002716BC(void) throw();
Name *func_003714A0(Name *, s32 *, void *) throw();
s32 func_00362178(const Name &);
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
extern u8 *D_006A3318;
extern Name D_006F6AB0, D_006F6AD0, D_006F6AF0, D_006F6B10, D_006F6B30, D_006F6B50, D_006F6B70;
extern Name D_006F6B90, D_006F6BB0, D_006F6BD0, D_006F6BF0, D_006F6C10, D_006F6C30, D_006F6C50;
extern Name D_006F6C70;
extern char D_006F6C90[], D_006F6C98[];
}

static inline void Lookup(Name *out, void *x, Name key) {
    func_003714A0(out, (s32 *)x, &key);
}

/* matching device: pack and test the four word comparisons for one name half. */
static inline bool EqW(v4si a, v4si b) {
    s32 r;
    v4si eq = __builtin_mips5900_pceqw(a, b);
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}
static inline bool Same(const v4si *x, Name y) { return EqW(x[0], y.v[0]) && EqW(x[1], y.v[1]); }


struct Panel {
    void *group;
    s32 unk4;
    s32 state;
    f32 timer;
    f32 frame;
    f32 end;
    s32 pad18[10];
    s32 pulse;
    s32 pad44[4];
    s32 frames[4];
    f32 scale;
    f32 scale2;
    bool played;
    bool done;
};

extern "C" void func_002AD2E0(Panel *p) {
    if (Same((v4si *)func_00207F78(), D_006F6AB0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6AD0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6AF0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6B10)) return;
    if (Same((v4si *)func_00207F78(), D_006F6B30)) return;
    if (Same((v4si *)func_00207F78(), D_006F6B50)) return;
    if (Same((v4si *)func_00207F78(), D_006F6B70)) return;
    if (Same((v4si *)func_00207F78(), D_006F6B90)) return;
    if (Same((v4si *)func_00207F78(), D_006F6BB0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6BD0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6BF0)) return;
    if (Same((v4si *)func_00207F78(), D_006F6C10)) return;
    if (Same((v4si *)func_00207F78(), D_006F6C30)) return;
    if (func_002366F0()) return;

    Name name;
    Lookup(&name, func_002716BC(), D_006F6C50);
    if ((strcmp(D_006F6C90, (const char *)&name) == 0) & (strncmp(D_006F6C90, (const char *)func_00207F78(), 4) == 0)) {
        if (p->done) return;
    }
    /* matching device: keep the comparison key live on the fallthrough path. */
    register const char *key asm("s0") = D_006F6C98;
    __asm__("" : "+r"(key));
    if ((strcmp(key, (const char *)&name) == 0) & (strncmp(key, (const char *)func_00207F78(), 5) == 0)) {
        if (p->done) return;
    }
    /* matching device: keep the branch delay slot conditional. */
    __asm__ volatile ("" : : "r"(key));
    Stats *st = (Stats *)func_0029157C();
    switch (p->state) {
    case 0:
        if (p->frame <= p->end * 0.5f) {
            p->scale *= 1.32f;
            if (p->scale >= 1.0f) {
                p->scale = 1.0f;
            }
        }
        p->scale2 = 0.0f;
        if (p->frame <= p->scale2) {
            p->frame = p->scale2;
            p->state++;
            p->timer = p->scale2;
        } else {
            p->frame -= 1.0f;
        }
        p->pulse = 0;
        break;
    case 1:
        if (st->unk1 == 1) {
            if ((!p->played) & (!func_002369F4())) {
                if (func_002ABCB4(D_006A3318) >= 0.78f) {
                    func_00362178(Name(D_006F6C70));
                }
                p->played = true;
            }
        }
        p->scale *= 0.86f;
        if (p->scale <= 1.0f) p->scale = 1.0f;
        p->pulse++;
        if (p->pulse >= 48) p->pulse -= 48;
        if (p->pulse == 1) p->scale = 2.0f;
        if (p->pulse == 11) p->scale2 = 2.0f;
        if (p->scale2 >= 1.0f) {
            f32 lower = 1.0f;
            p->scale2 *= 0.86f;
            p->scale2 = lower >? p->scale2;
        }
        if (p->timer >= 240.0f) {
            p->state++;
        } else {
            p->timer += 1.0f;
        }
        break;
    case 2:
        if (p->end <= p->frame) {
            p->frame = p->end;
            p->state++;
        } else {
            p->frame += 1.0f;
        }
        p->scale *= 0.86f;
        if (p->scale <= 1.0f) p->scale = 1.0f;
        p->scale2 *= 0.86f;
        if (p->scale2 <= 1.0f) p->scale2 = 1.0f;
        break;
    case 3:
        p->done = true;
        p->frame = p->end;
        break;
    }
    for (s32 i = 0; i < 4; i++) {
        p->frames[i] += st->unk1 == 1 ? 2 : 1;
        if (p->frames[i] >= 90) p->frames[i] -= 90;
    }
}
