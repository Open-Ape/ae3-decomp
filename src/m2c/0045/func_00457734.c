#include "common.h"

typedef struct {
    const char *name[2];
} NamePair;

typedef struct {
    u8 pad0[0x60];
    s32 state;
    u8 pad64[0x6C - 0x64];
    f32 wait;
    u8 pad70[0x74 - 0x70];
    s32 f74;
    u8 started;
    u8 pad79[0xE0 - 0x79];
    s32 model;
    u8 padE4[0x124 - 0xE4];
    void *camera;
    u8 pad128[0x130 - 0x128];
    u8 f130[0x60];
    u8 done;
    u8 pad191[0x198 - 0x191];
    u8 f198[8];
    u8 f1A0[4][0xE0];
    u8 f520[4][0xE0];
    u8 f8A0[0x80];
    u8 fade[5][0x80];
    u8 fBA0[0x80];
} Scene;

extern const NamePair D_006BB2C0;
extern char D_006BB310[];
extern char D_006BB320[];
extern char D_006BB048[];
extern char D_006BA9A8[];
extern char D_006A4018[];
extern u8 D_00698E48[];

void func_0010BCD0(void);
void func_00207F90(void *);
void func_0026CDE0(f32);
void func_00104470(Scene *, s32);
f32 func_001044B8(Scene *, s32);
void func_0036F508(void *, s32, s32);
s32 func_0010BC3C(void);
void func_0010CD9C(void *);
f32 func_002773D4(s32, s32, s32);
f32 func_0010F7A8(s32, s32, f32);
void func_00105378(void *);
void func_00108990(char *, f32);
void func_0026CD6C(f32);
void func_00107FC0(void *);
void func_0010B208(void);
void func_0010CD14(void *);
void func_001043E8(Scene *, s32, s32);
void func_0010B334(void *);
s32 func_001057F4(void);
void func_0010B2AC(void *, const char *);
s32 func_0010B37C(void *);
void func_0020AD90(s32 *, s32, s32, s32, s32);
void entities_killKinds(s32);
void *_Znwj(u32);
void boss_Util_MotionCamera_construct(void *, char *, s32, char *);
void func_00107FD4(void *);
void func_0010CD64(void *, f32);
void func_0026CE64(f32);
void func_0027651C(s32, s32);
void func_0010EFE0(s32, char *);
void func_0026CCC0(void);

/* The first state in which the scene can be skipped: two states earlier in the Japanese version. */
#ifdef VERSION_SCPS_15096
enum { FIRST_SKIP_STATE = 3 };
#else
enum { FIRST_SKIP_STATE = 5 };
#endif

static inline void PlayMotion(Scene *s, char *name) {
    func_0027651C(s->model, 1);
    func_0010EFE0(s->model, name);
}

void func_00457734(Scene *self) {
    NamePair names = D_006BB2C0;
    s32 st;
    s32 i;

    st = -1;
    if (!self->started && !(self->wait > 0.0f)) {
        st = self->state;
    }
    switch (st) {
    case 0:
        func_0010BCD0();
        func_00207F90(self->f130);
        func_0026CDE0(0.5f);
        func_00104470(self, 1);
        self->wait = 0.6f;
        break;
    case 1:
        func_0010B2AC(self->f198, names.name[func_001057F4()]);
        func_00104470(self, 1);
        break;
    case 2:
        if (func_0010B37C(self->f198)) {
            func_00104470(self, 1);
        }
        break;
    case 3: {
        f32 zero = 0.0f;
        s32 h;
        void *cam;
        func_0020AD90(&h, 7, 0, 0, 0);
        entities_killKinds(h);
        cam = _Znwj(0xF0);
        boss_Util_MotionCamera_construct(cam, D_006A4018, 3, D_006BB320);
        self->camera = cam;
        func_00107FD4(cam);
        func_00108990(D_006BB048, zero);
        func_00104470(self, 1);
        func_0010CD64(self->fade[0], zero);
        func_0010CD64(self->fade[1], 3.0f);
        func_0010CD64(self->fade[2], 3.9f);
        func_0010CD64(self->fade[3], 8.5f);
        func_0010CD64(self->fade[4], 10.5f);
        break;
    }
    case 4:
        func_0026CE64(0.5f);
        PlayMotion(self, D_006BA9A8);
        for (i = 0; i < 4; i++) {
            func_0010CD9C(self->f1A0[i]);
            func_0010CD9C(self->f520[i]);
        }
        for (i = 0; i < 4; i++) {
            func_0010CD14(self->f1A0[i]);
            func_0010CD14(self->f520[i]);
        }
        func_00104470(self, 1);
        self->f74 = 0;
        self->started = 1;
        break;
    case 5:
        func_00105378(self->f130);
        func_0026CCC0();
        func_00108990(D_006BB310, 3.0f);
        func_00107FC0(self->camera);
        self->done = 1;
        func_00104470(self, 1);
        func_0010B208();
        func_0010CD14(self->fBA0);
        func_001043E8(self, 0, 1);
        break;
    case 6:
        break;
    }
    func_001044B8(self, 1);
    func_0036F508(D_00698E48, 0, 0x50);
    if (func_0010BC3C() && self->state >= FIRST_SKIP_STATE) {
        func_0010CD9C(self->fade[0]);
        func_0010CD9C(self->fade[1]);
        func_0010CD9C(self->fade[2]);
        func_0010CD9C(self->fade[3]);
        func_0010CD9C(self->fade[4]);
        func_0010F7A8(self->model, 0, func_002773D4(self->model, 0, 0));
        func_00105378(self->f130);
        func_00108990(D_006BB310, 0.0f);
        func_0026CD6C(0.2f);
        if (self->camera) {
            func_00107FC0(self->camera);
        }
        self->done = 1;
        func_00104470(self, 1);
        func_0010B208();
        func_0010CD14(self->fBA0);
        func_001043E8(self, 0, 1);
        func_0010B334(self->f198);
    }
}
