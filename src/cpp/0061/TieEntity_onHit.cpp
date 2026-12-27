#include "game/entity/TieEntity.h"

typedef float Vec __attribute__((vector_size(16)));
/* A hit as five quadwords, the way it is copied. */
struct HitWords {
    u128 v[5];
};
struct Name {
    inline Name(const char *text);
    s64 text[4] __attribute__((aligned(16)));
};
struct Timer {
    inline Timer(f32 start);
    f32 start;
};
struct Part {
    virtual void play(s32 on);
    u8 pad[0x14];
};

extern "C" {
extern const char D_0071CCC0[];
extern const char D_0071CD50[];
void _ZSt20__throw_out_of_rangePKc(const char *);
s32 boss_HitHistory_isNew(TieEntityHits *, const Hit *);
f32 Timer_get(Timer *);
void MessagePipe_send(void *, Name *);
void Octaword_fromText(Name *, const char *);
void Timer_set(Timer *, f32);
u128 getPlayerPosition();
void TieEntityJoint_hit(TieEntityJoint *, void *, Vec);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }
inline Timer::Timer(f32 start) { Timer_set(this, start); }

static inline u32 count(TieEntity *self)
{
    return u32(self->joints.end - self->joints.begin);
}

static inline TieEntityJoint *&get(TieEntity *self, u32 i)
{
    return *(self->joints.begin + i);
}

/* The checked element access of a vector. */
static inline TieEntityJoint *&at(TieEntity *self, u32 i)
{
    if (i >= count(self)) {
        _ZSt20__throw_out_of_rangePKc(D_0071CCC0);
    }
    return get(self, i);
}

/* Stores the hit in the ring, and starts the damage reaction when the last one is old enough. */
extern "C" s32 TieEntity_onHit(TieEntity *self, Entity *source, u32 shape, const Hit *hit)
{
    TieEntityHits *ring = &self->hits;
    s32 accepted = boss_HitHistory_isNew(ring, hit);
    /* matching device: the result stays in t7 until the common return. */
    register s32 result asm("t7") = 0;
    if (accepted) {
        *(HitWords *)&ring->entries[ring->next] = *(const HitWords *)hit;
        self->hits.next = self->hits.next == 7 ? 0 : self->hits.next + 1;
        if (0.5f < Timer_get((Timer *)&self->hitTime)) {
            Name name(D_0071CD50);
            MessagePipe_send(self->messages, &name);
            Part *part = (Part *)&self->trigger;
            part->play(1);
            if (shape < 2) {
                TieEntityJoint *target = at(self, count(self) - 1);
                TieEntityJoint_hit(target, source, (Vec)getPlayerPosition());
            } else {
                u32 i = shape - 1000;
                if (i < count(self)) {
                    TieEntityJoint *target = get(self, i);
                    TieEntityJoint_hit(target, source, (Vec)getPlayerPosition());
                }
            }
            Timer start(0.0f);
            self->sensorTime = 0.0f;
            (Timer &)self->hitTime = start;
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}
