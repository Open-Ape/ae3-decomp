#include "common.h"

/* Next state: a function and an adjustment, as stored at D_00710CD8. */
typedef struct {
    void *fn;
    s32 delta;
} Handler;

typedef struct {
    u8 pad0[0x10];
    u8 motion[0x200 - 0x10];
    f32 f200;
    f32 f204;
    u8 pad208[8];
    s128 v210;
    s128 v220;
    s128 v230;
    f32 f240;
    f32 f244;
    u8 pad248[4];
    f32 f24C;
    f32 f250;
    f32 f254;
    u8 pad258[0x3D0 - 0x258];
    u8 sound[0x48C - 0x3D0];
    s32 flags;
    u8 pad490[0x840 - 0x490];
    s32 pose;
} Body;

typedef struct {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x2C - 0x24];
    Handler next;
    u8 pad34[0x60 - 0x34];
    s32 timer;
} Self;

typedef struct {
    u8 pad0[0x40];
    s32 enabled;
} Part;

typedef struct {
    u8 pad0[0x140];
    Part *part;
} Node;

/* A bone name as built by func_00350FA8. */
typedef struct {
    u8 data[0x30];
} Name;

void func_003555C4(void *);
s128 func_0047DACC(s128, f32);
f32 func_0044C3A8(s128);
void func_00350FA8(Name *, const char *);
void *func_00344DA0(Body *);
Node *func_0031AF8C(void *, Name *, s32, f32);
void func_00349B50(void *, const char *);
void func_00348C24(void *, s32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00349EC8(void *, s32, f32);
s32 func_00351218(Self *);
extern f32 D_00635484;
extern const Handler D_00710CD8;
extern const char D_00710CE0[]; /* D_00710CE0 */
extern const char D_00710CF0[]; /* D_00710CF0 */
extern const char D_00710D00[]; /* D_00710D00 */

/* Hip attack entry: resets the body, plays the attack and landing sounds, enables the hip bone part and shakes
 * the camera, then hands over to the next state. */
s32 func_005ABEAC(Self *self)
{
    Body *body = self->body;
    void *sound = body->sound;
    f32 zero = 0.0f;
    Name name;
    f32 r;

    func_003555C4(body->motion);
    body->flags &= ~0x20;
    body->pose = 0x23;
    body->v220 = body->v230 = body->v210 = func_0047DACC(0, zero);
    body->f200 = body->f204 = zero;
    r = func_0044C3A8(0);
    body->f250 = body->f254 = body->f24C = r;
    body->f240 = body->f244 = zero;
    self->timer = D_00635484 * 15.499998f * 0.016666666f;
    func_00350FA8(&name, D_00710CE0);
    func_0031AF8C(func_00344DA0(body), &name, 0, 0.2f)->part->enabled = 1;
    func_00349B50(sound, D_00710CF0);
    func_00349B50(sound, D_00710D00);
    func_00348C24(sound, 4);
    func_0020C0F8(0.8f, 3.0f, 0.6f, zero);
    func_00349EC8(sound, 0x10, 1.0f);
    self->next = D_00710CD8;
    return func_00351218(self);
}
