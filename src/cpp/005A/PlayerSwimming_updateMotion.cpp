#include "common.h"
#include "m2c_macros.h"

/* Layout inferred from the name constructor and the node flag stores. */
struct Params { f32 start, end, rate; };
struct Name { s128 key[2]; Params params; };
struct Part { u8 pad[0x40]; s32 enabled; };
struct Node { u8 pad[0x140]; Part *part; };

/* The sign selects a turn key and the magnitude scales playback. */
struct Action {
    u8 pad[0x20];
    void *body;
    u8 pad24[0x3E - 0x24];
    bool flag3E;
    u8 pad3F;
    bool disabled;
    u8 pad41[0x64 - 0x41];
    f32 turn;
    u8 pad68[0xB8 - 0x68];
    s32 state;
};

extern "C" {
void MotionPart_constructBetweenFrames(Params *, f32, f32, f32);
s32 playerMotion_make(s32, s32, void *);
Node *MotionPlayer_queueMotion(void *, Name *, s32, f32);
void MotionPart_constructWithRate(Params *, f32);
s32 playerMotion_makeWhole(s32, s32);
void *MotionPlayer_clearQueue(void *);
void *PlayerBody_getMotion(void *);
extern const char D_0070F8A8[], D_0070F730[], D_0070F8B8[], D_0070F8C0[], D_0070F8D0[];
}

/* matching device: use the EE absolute value for both turn tests. */
static inline f32 Absolute(f32 x)
{
    f32 r;
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Outside a dash, selects floating, swimming or turning motions and adjusts the turn animation to match the amount of
 * lean. */
extern "C" void PlayerSwimming_updateMotion(Action *self)
{
    Name first, second, idle, turning;
    Params params;
    Name transition;
    if (self->disabled)
        return;

    void *body = self->body;
    void *player = M2C_FIELD(PlayerBody_getMotion(body), void **, 8);
    if (self->flag3E) {
        if (self->state == 2 || self->state == 3 || self->state == 5) {
            playerMotion_makeWhole((s32)&first, (s32)D_0070F8A8);
            playerMotion_makeWhole((s32)&second, (s32)D_0070F730);
            Node *node = MotionPlayer_queueMotion(MotionPlayer_clearQueue(player), &first, 10, 0.5f);
            node->part->enabled = 1;
            MotionPlayer_queueMotion(node, &second, 0, 0.25f);
            self->state = 1;
        }
        return;
    }

    playerMotion_makeWhole((s32)&idle, (s32)D_0070F8B8);
    f32 turn = self->turn;
    s32 moving = 1;
    if (!(Absolute(turn) >= 0.4f))
        moving = 0;
    if (moving) {
        if (self->state != 3) {
            const char *key = turn > 0.0f ? D_0070F8C0 : D_0070F8D0;
            MotionPart_constructWithRate(&params, 0.0f);
            /* matching device: stage the selected key before passing the range. */
            register const char *source asm("a1") = key;
            __asm__("" : "+r"(source) : : "a0", "a2");
            playerMotion_make((s32)&turning, (s32)source, &params);
            Node *node = MotionPlayer_queueMotion(MotionPlayer_clearQueue(player), &turning, 20, 0.0f);
            node->part->enabled = 1;
            self->state = 3;
        }
        if (self->state == 3) {
            void *p = M2C_FIELD(PlayerBody_getMotion(body), void **, 8);
            f32 speed = M2C_FIELD(M2C_FIELD(p, void **, 0x148), f32 *, 0x24);
            f32 factor = (Absolute(self->turn) - 0.4f) * 1.66666675f;
            p = M2C_FIELD(PlayerBody_getMotion(body), void **, 8);
            M2C_FIELD(M2C_FIELD(p, void **, 0x148), f32 *, 0x30) = speed * factor;
        }
    } else if (self->state == 0 || self->state == 5 || self->state == 6) {
        s32 frames = self->state == 6 ? 6 : 20;
        MotionPlayer_queueMotion(MotionPlayer_clearQueue(player), &idle, frames, 1.0f);
        self->state = 2;
    } else if (self->state == 1) {
        MotionPart_constructBetweenFrames(&params, -0.6f, 8.0f, 24.0f);
        playerMotion_make((s32)&transition, (s32)D_0070F8A8, &params);
        Node *node = MotionPlayer_queueMotion(MotionPlayer_clearQueue(player), &transition, 26, 1.0f);
        node->part->enabled = 1;
        MotionPlayer_queueMotion(node, &idle, 10, 1.0f);
        self->state = 2;
    } else if (self->state == 3) {
        MotionPlayer_queueMotion(MotionPlayer_clearQueue(player), &idle, 8, 1.0f);
        self->state = 2;
    }
}
