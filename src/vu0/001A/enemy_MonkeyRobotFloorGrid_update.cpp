/* matching device: -mvu0-use-vf1-vf31 for the vector arithmetic. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Layouts inferred from this update and the grid layout routine enemy_MonkeyRobotFloorGrid_placeModels. */
struct Name { s128 lo, hi; };
struct Model {
    u8 pad[0x30];
    bool visible;
    u8 pad31[0xFC - 0x31];
    void *skeleton;
};
struct Body { u8 pad[0x40]; s128 position; };
struct Grid {
    Model **items;
    f32 *delays;
    s32 rows, columns;
    Body *body;
    s32 state;
    f32 time;
    u8 pad1C[0x34];
    Vec offset;
};

extern "C" {
extern f32 game_pictureTime;
extern const Name D_006D43A0;
extern const char D_006D43C0[];
extern const Name D_007347A0;
s32 snprintf(char *, u32, const char *, ...);
Name Octaword_fromText(const char *);
s32 Animator_advance(void *, s32, s32, f32);
void Animator_setMotionByName(void *, const Name *);
void enemy_MonkeyRobotFloorGrid_beginReturn(Grid *);
void Puppet_setOptions(Body *, const Name *, s32, s32);
void srb_playSound(const Name *, s128, f32);
s32 cameras_shake(f32, f32, f32, f32);
void enemy_MonkeyRobotFloorGrid_placeModels(Grid *, const Vec *);
}

static inline Vec scale(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec blend(Vec a, Vec b, f32 t) { return add(scale(a, 1.0f - t), scale(b, t)); }

/* Starts the pieces one by one, then moves the grid into place. */
extern "C" void enemy_MonkeyRobotFloorGrid_update(Grid *self, const char *clip)
{
    if (!self->items)
        return;
    switch (self->state) {
    case 0:
        break;
    case 1: {
        s32 next = 0, done = 0;
        for (s32 i = 0; i < self->columns; ++i) {
            char text[32];
            snprintf(text, sizeof(text), D_006D43C0, clip);
            Name name = Octaword_fromText(text);
            for (s32 j = 0; j < self->rows; ++j, ++next) {
                Model *item = self->items[next];
                void *skeleton = item->skeleton;
                if (self->delays[next] == 0.0f) {
                    if (Animator_advance(skeleton, 0, 0, game_pictureTime)) {
                        item->visible = false;
                        ++done;
                    }
                } else {
                    self->delays[next] -= game_pictureTime;
                    if (self->delays[next] < 0.0f) {
                        self->delays[next] = 0.0f;
                        Animator_setMotionByName(skeleton, &name);
                    }
                }
            }
        }
        if (done == self->rows * self->columns) {
            enemy_MonkeyRobotFloorGrid_beginReturn(self);
            Puppet_setOptions(self->body, &D_007347A0, 0, 0);
        }
        break;
    }
    case 2: {
        self->time += game_pictureTime;
        if (self->time > 1.0f) {
            s128 position = self->body->position;
            Name name;
            name = D_006D43A0;
            srb_playSound(&name, position, 1.0f);
            cameras_shake(1.0f, 10.0f, 1.0f, 0.0f);
            self->time = 1.0f;
            self->state = 0;
        }
        Vec offset = blend(self->offset, unit, self->time);
        enemy_MonkeyRobotFloorGrid_placeModels(self, &offset);
        break;
    }
    }
}
