/*
 * WarpEffect: the hole through which new enemies come.
 */
#include "game/enemies/warp_effect.h"
#include "game/enemies/matrix_functions.h"

/* A name in the constants of the program. It is copied as two halves. */
struct EffectName {
    union {
        char text[32];
        u128 half[2];
    };

    EffectName(const char *name)
    {
        const u128 *halves = (const u128 *)name;
        half[0] = halves[0];
        half[1] = halves[1];
    }
};

extern "C" {
extern f32 game_pictureTime;                  /* seconds since the last frame */
extern const char D_006CF120[];         /* "fx_zak_ComWarp1_m" */
extern const char D_006CF140[];         /* "fx_zak_ComWarp2_m" */
extern const char D_006CF160[];         /* "COM2_SYS_Warp_in2" */

s32 enemyEffect_playWithMatrix(u32 *effect, const EffectName &name, const EnemyMatrix &matrix, s32);  /* starts an effect */
s32 enemyEffect_updateMatrix(u32 *effect, const EnemyMatrix *matrix);                               /* moves it */
s32 sound_playAt(const EffectName &name, u128 position, s32, s32, s32, s32, s32, f32 volume); /* plays a sound */
}

static inline EnemyMatrix unitMatrix()
{
    EnemyMatrix m;
    s128 w = m2c_ee_pcpyud((s128)0, m2c_ee_prot3w((s128)unitW));
    s128 y = m2c_ee_pcpyud(w, (s128)0);
    s128 x = m2c_ee_prot3w(y);
    m.row[3] = w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = m2c_ee_prot3w(x);
    return EnemyMatrix(m);
}

/* The same as scaleMatrix, with the factor as w as well. */
static inline EnemyMatrix startMatrix(f32 factor)
{
    EnemyMatrix m;
    /* matching device: hold t6 and t7 here, so that the name is stored in front of the rows of the matrix. */
    asm("" : "=m"(m) : : "t6", "t7");
    Floats v = (Floats)simd_Vector_make(factor, factor, factor, factor);
    u128 x = (u128)__builtin_mips5900_vsub(14, v, v, v);
    u128 w = (u128)unitW;
    u128 y = (u128)__builtin_mips5900_vsub(13, v, v, v);
    u128 z = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return EnemyMatrix(m);
}

extern "C" {
void WarpEffect_initialize(WarpEffect *self, const simd::Vector *position)
{
    self->state = WarpEffect::CLOSED;
    self->position = *position;
}

void WarpEffect_open(WarpEffect *self, f32 seconds)
{
    switch (self->state) {
    case WarpEffect::CLOSED:
        self->timeOpen = seconds;
        self->timer = 1.0f;
        {
            EnemyMatrix hidden = startMatrix(0.0f);
            EffectName name(D_006CF120);
            enemyEffect_playWithMatrix(&self->ring, name, hidden, 1);
        }
        {
            EnemyMatrix hidden = startMatrix(0.0f);
            EffectName name(D_006CF140);
            enemyEffect_playWithMatrix(&self->core, name, hidden, 1);
        }
        self->state = WarpEffect::OPENING;
        {
            EffectName name(D_006CF160);
            sound_playAt(name, self->position, 64, 64, 0, 0, 0, 1.0f);
        }
        break;
    case WarpEffect::OPENING:
        break;
    case WarpEffect::OPEN:
        self->timeOpen = seconds;
        break;
    }
}

void WarpEffect_preDraw(WarpEffect *self)
{
    if (self->state != WarpEffect::CLOSED) {
        EnemyMatrix matrix;
        matrix = scaleMatrix(self->scale);
        matrix.row[3] = asPoint(self->position);
        enemyEffect_updateMatrix(&self->ring, &matrix);
        if (self->state != WarpEffect::CLOSING) {
            matrix = unitMatrix();
            matrix.row[3] = asPoint(self->position);
            enemyEffect_updateMatrix(&self->core, &matrix);
        }
    }
}

void WarpEffect_update(WarpEffect *self)
{
    switch (self->state) {
    case WarpEffect::CLOSED:
        break;
    case WarpEffect::OPENING: {
        f32 left = self->timer -= game_pictureTime;
        if (left < 0.0f) {
            self->state = WarpEffect::OPEN;
        } else {
            left = 1.0f - left;
            self->scale = left * left;
        }
        break;
    }
    case WarpEffect::OPEN: {
        f32 left = self->timeOpen -= game_pictureTime;
        if (left < 0.0f) {
            self->state = WarpEffect::CLOSING;
            self->timer = 1.0f;
        }
        break;
    }
    case WarpEffect::CLOSING: {
        f32 left = self->timer -= game_pictureTime;
        if (left < 0.0f) {
            self->scale = 0.0f;
            self->state = WarpEffect::CLOSED;
        } else {
            self->scale = left * left;
        }
        break;
    }
    }
}
}
