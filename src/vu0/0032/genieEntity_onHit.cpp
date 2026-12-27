/* matching device: the folder enables the VU0 vector registers. */
#include "game/entity/genieEntity.h"
#include "m2c_ee_packed.h"
#include "random_range.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w provides the numerator for the reciprocal square root. */
register Vec unit asm("vf0");

extern "C" {
extern f32 game_pictureRate;
}

namespace {

/* Layouts inferred from the duplicate check, the five-quadword copy and the interpolation stores. */
struct Tail {
    f32 amount;
    u8 pad4[12];
    s128 kind, id;
};
/* Views of the first quadword of a hit: copied as one block, and as words that may alias the ring index. */
struct Block { s128 bits; };
struct Words { s32 w[4]; } __attribute__((aligned(16)));
typedef f32 (*Curve)(f32);
typedef simd::Octaword Name;
struct Handle { u16 id, generation; };
struct Owner {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
};
struct Link { s32 pad; Owner *owner; };
struct Model { u8 pad[8]; void *target; };
struct ModelLink { s32 pad; Model *model; };

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the second word without converting the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline s32 frames(f32 count)
{
    return (s32)(game_pictureRate * count * 0.016666666f);
}

static inline Vec setYv(Vec v, f32 y)
{
    s128 lo;
    /* matching device: as setY, taking the vector from its VU0 register. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline Vec dot3(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    return __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
}

static inline Vec normalize(Vec v)
{
    Vec sq = dot3(v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline f32 length(Vec v)
{
    f32 x;
    Vec sq = dot3(v);
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(sq));
    return __builtin_sqrtf(x);
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: fixed operand order for min.s. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

}

extern "C" {
extern const s128 D_0070C9E0, D_0070C9F0, D_0070CA00;
extern const char D_0070CA10[];
extern f32 game_pictureRate;
s32 isSlingshot(Entity *);
s32 boss_HitHistory_isNew(GenieHits *, const Hit *);
void genieEntity_leave(genieEntity *, f32);
f32 easeInOutEarly(f32);
s128 Vector_withHeight(s128, f32);
void Heading_turnTo(s128 *, s128, f32);
void VectorTween_start(GenieVectorTrack *, s128, Curve, f32);
void Octaword_fromText(Name *, const char *);
void *effects_playAlong(void *, s128 *, Vec, Vec, Vec);
s32 colorFlash_getWhiteKeys();
void boss_ColorFlash_start(void *, s32, f32, f32);

/* Handles a hit: returns 0 when it is ignored and 1 when it was taken. */
s32 genieEntity_onHit(genieEntity *self, Entity *source, s32, const Hit *hit)
{
    GenieHits *ring;
    s32 state;
    if (source == self || source->kind == 2 || isSlingshot(source) ||
        !boss_HitHistory_isNew(ring = &self->hits, hit) || (state = self->mode) == 0 || state == 2)
        return 0;
    if (sameName(hit->kind, D_0070C9E0) || sameName(hit->kind, D_0070C9F0) ||
        sameName(hit->kind, D_0070CA00)) {
        genieEntity_leave(self, 0.5f);
        return 1;
    }
    s32 light = 0;
    if (hit->power == 0.0f || self->hitStop > 0 || state == 8)
        light = 1;
    Hit *entry = (Hit *)(ring->next * 80 + (u32)ring);
    f32 no = 0.0f;
    s128 high = m2c_ee_ppacw_bits(no, no);
    *(Block *)&entry->direction = *(const Block *)&hit->direction;
    /* matching device: empty; both order the vector setup and the index load after the first quadword. */
    asm("" : "+r"(high) : "m"(self->hits.next));
    asm("" : "=m"(self->hits.next) : "m"(*(Words *)&ring->entry[0]));
    entry->position.quad = hit->position;
    *(Tail *)&entry->power = *(const Tail *)&hit->power;
    s32 index = self->hits.next;
    s128 position = self->path.value;
    f32 height = self->height.value;
    Vec base = (Vec)setY(position, height);
    s128 low = m2c_ee_ppacw_bits(16.0f, no);
    self->hits.next = index != 7 ? index + 1 : 0;
    Vec up = (Vec)m2c_ee_ppacw(high, low);
    Vec point;
    point = __builtin_mips5900_vadd(15, base, up, point);
    Vec sum = source->position;
    sum = __builtin_mips5900_vadd(15, point, sum, sum);
    sum = __builtin_mips5900_vmulf(15, sum, 0.5f, sum);
    Vec offset = __builtin_mips5900_vsub(15, point, sum, point);
    Vec middle = sum;
    /* matching device: empty; the midpoint is copied out after the subtraction. */
    asm("" : "+r"(middle) : "j"(offset));
    Vec away = normalize(setYv(offset, 0.0f));
    f32 weak = 0.2f;
    self->hitStop = frames(8.499998f);
    f32 amount = hit->power == 0.0f ? weak : 0.4f;
    f32 zero = 0.0f;
    Owner *owner = ((Link *)self->owner)->owner;
    f32 third = 0.3f;
    self->shake.time = zero;
    s128 spot = owner->position;
    f32 first = smaller(zero, third);
    self->shake.time = first;
    Curve curve = easeInOutEarly;
    self->shake.value = amount;
    self->shake.duration = third;
    self->shake.curve = curve;
    f32 tall = owner->height;
    self->shake.end = zero;
    /* matching device: empty; keeps the owner pointer live past the height load. */
    asm("" : "+f"(amount) : "r"(owner));
    self->shake.start = amount;
    /* matching device: empty; the position is used after the shake values are stored. */
    asm("" : "+r"(spot) : "m"(self->shake.start), "f"(first), "m"(self->shake.time));
    s128 lo;
    /* matching device: as setY, with the low half built first. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(tall), "r"(spot));
    s128 hi = m2c_ee_pcpyud(spot, spot);
    s128 at = m2c_ee_pcpyld(hi, lo);
    Vec target = (Vec)m2c_ee_por(0, at);
    /* matching device: empty; keeps the store of the start value before the call. */
    asm("" : "+f"(zero) : "m"(self->shake.start));
    Vec here = (Vec)Vector_withHeight(position, height);
    if (length(__builtin_mips5900_vsub(15, target, here, here)) < 30.0f) {
        height = self->height.value;
        here = (Vec)Vector_withHeight(self->path.value, height);
        Vec turn = __builtin_mips5900_vsub(15, here, target, target);
        turn = normalize((Vec)setY((s128)turn, zero));
        Heading_turnTo((s128 *)&self->forward, (s128)turn, 12.566369f);
    }
    if (!light) {
        self->velocity.value = __builtin_mips5900_vmulf(15, away, 0.7f, away);
        VectorTween_start(&self->velocity, 0, curve, 0.4f);
        Handle handle;
        Name name;
        f32 scale = randomRange(1.7f, 2.0f);
        Octaword_fromText(&name, D_0070CA10);
        s128 low = m2c_ee_ppacw_bits(scale, scale);
        s128 high = m2c_ee_ppacw_bits(zero, scale);
        s128 size = m2c_ee_ppacw(high, low);
        effects_playAlong(&handle, (s128 *)&name.lo, (Vec)middle, (Vec)size, away);
        self->mode = 8;
        self->wait = (s32)(game_pictureRate * 24.499998f * 0.016666666f);
    }
    void *model = ((ModelLink *)self->model)->model->target;
    boss_ColorFlash_start(model, colorFlash_getWhiteKeys(), 1.0f, 0.35f);
    self->idle = zero;
    return 1;
}
}
