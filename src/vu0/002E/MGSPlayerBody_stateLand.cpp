#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name() {}
    const char *str() const { return (const char *)this; }
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
    Name &operator=(const Name &o)
    {
        q[0] = o.q[0];
        q[1] = o.q[1];
        return *this;
    }
};

static inline Name ZeroName()
{
    Name n;
    n.q[0] = 0;
    n.q[1] = 0;
    return n;
}

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xCE];
    Name name;
    s128 q210;
    u8 pad220[0x4D4];
    s32 flags;
    u8 pad6F8[0x24];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};

extern "C" {
extern const char D_006FEE80[];
extern Name D_006FF380, D_006FF3A0, D_006FF3C0;
extern f32 game_pictureTime;
void MGSPlayerBody_stateStandOrRun(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void Matrix_construct(void *);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
int strcmp(const char *, const char *);
}

static inline bool operator==(const Name &a, Name b)
{
    return strcmp((const char *)&a, (const char *)&b) == 0;
}

/* Player state: lands on his feet after a fall or a drop from a ledge and goes back to normal standing. */
extern "C" void MGSPlayerBody_stateLand(Self *self)
{
    if (self->timer == 0) {
        Name cmp = D_006FF380;
        s128 m[4];
        if (strcmp(self->name.str(), cmp.str()) != 0) {
            Matrix_construct(m);
            Matrix_00277E6C tmp = Puppet_markMatrixByName(self, Name(D_006FF3A0));
            m[0] = tmp.r[0];
            m[1] = tmp.r[1];
            m[2] = tmp.r[2];
            m[3] = tmp.r[3];
            self->q210 = m[3];
        } else {
            Name z = ZeroName();
            self->name.q[0] = z.q[0];
            self->name.q[1] = z.q[1];
        }
        self->duration = MGSPlayerBody_playMotion(self, D_006FF3C0, 1.0f, 0);
        self->b121 = false;
        self->duration -= game_pictureTime;
        sound_playAt(Name(D_006FEE80), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    self->timer += game_pictureTime;
    self->flags |= 0x20;
    if (self->timer >= self->duration) {
        self->timer = 0;
        self->next = MGSPlayerBody_stateStandOrRun;
        self->flags |= 0x10;
        self->flags &= ~0x08000000;
    }
}

