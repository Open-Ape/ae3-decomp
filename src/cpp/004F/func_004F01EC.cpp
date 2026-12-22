#include "common.h"

struct Name { u128 a, b; };
/* Partial layouts. Field names are placeholders. */
struct Stage { u8 pad[0x28]; void *field28; };

extern "C" {
extern f32 D_00635488;
#ifdef VERSION_SCPS_15096
extern s32 D_006354CC;
#else
extern bool D_00647930;
#endif
extern Stage *D_00649434;
extern const Name D_006E6F10, D_006E6F30;
extern const char D_006E6F50[], D_006E6F58[];
void *func_0015958C();
void func_0015A7C0(void *);
void func_0015A830(void *);
void func_0015A8A0(void *);
void func_0015A910(void *);
void func_0015A980(void *);
void func_0015A9F0(void *);
void func_001656F4(s32);
void *func_0020C2F4(const Name &, s32);
void *func_0021AEC0(const Name &, s32, s32);
void *func_00221CF4(const char *);
s32 func_0022C810();
void func_0026CC30();
void func_0026CCF0(f32);
void func_0027A1DC(f32);
void func_0027A500();
s32 func_0027A568();
void func_0027A590();
s32 func_0027A62C();
void func_00281288(void *);
void *func_00281870();
void *func_00281994(void *);
void func_002819FC(void *);
void func_002874B4(void *);
void *func_0029BB38(const Name &, bool);
void *func_002BE028();
void func_0035AB88(Name *, const char *);
}

#ifdef VERSION_SCPS_15096
static inline bool IsModeOne() { return D_006354CC == 1; }
#endif

struct Scene {
    u8 pad[0x34];
    s32 next;
    u8 pad38[4];
    s32 frames;
    s32 wait;
    u8 pad44[4];
    s32 state;
    u8 pad4C[4];
    u8 group[0x10];
};

/* Runs one frame of the scene. State 0 waits for three frames, state 1 for the end of the movie or a button press,
 * and state 2 returns the scene chosen by next. Returns 0 to stay. */
extern "C" void *func_004F01EC(Scene *self)
{
    void *group = self->group;
    func_0015A7C0(group);
    func_0015A8A0(group);
    func_0015A910(group);
    func_002819FC(func_00281870());
    func_002874B4(D_00649434->field28);
    func_0015A980(group);
    func_0015A9F0(group);
    func_0026CC30();
    func_0015A830(group);
    self->frames++;
    switch (self->state) {
    case 0:
        if (func_0027A568() && self->frames >= 3) {
            func_0027A590();
            func_001656F4(0);
            self->state = 1;
            self->wait = 0;
        }
        break;
    case 1: {
        /* matching device: read the frame time before the counter; it decides their registers. */
        f32 step = D_00635488;
        self->wait++;
        func_0027A1DC(step);
        func_00281288(func_00281994(func_00281870()));
        if (func_0027A62C() || (self->wait > 60 && func_0022C810())) {
            self->state = 2;
            if (func_0022C810())
                func_0026CCF0(0.0001f);
            func_0027A500();
            return 0;
        }
        break;
    }
    /* matching device: an empty case gives retail's order of comparisons. */
    case 2:
        break;
    }
    if (self->state == 2) {
#ifdef VERSION_SCPS_15096
        if (IsModeOne())
#else
        if (D_00647930)
#endif
            return func_00221CF4(D_006E6F50);
        switch (self->next) {
        default:
            return func_0015958C();
        case 0:
            return func_002BE028();
        case 3: {
            Name n;
            func_0035AB88(&n, D_006E6F58);
            return func_0029BB38(n, true);
        }
        case 2: {
            Name n = D_006E6F30;
            return func_0020C2F4(n, 0);
        }
        case 1: {
            Name n = D_006E6F10;
            return func_0021AEC0(n, 0, 0);
        }
        }
    }
    return 0;
}
