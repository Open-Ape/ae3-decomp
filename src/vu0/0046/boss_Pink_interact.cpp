#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct boss_Pink;
/* matching device: volatile keeps the serial number read ahead of the stores. */
extern "C" volatile s64 D_006A2F28; /* message serial number */
/* The hit message: direction, position, strength, key and serial number. */
struct Message {
    s128 direction, position;
    f32 strength;
    s128 key;
    s64 serial;
    Message() {}
};
struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual s32 OnHit(boss_Pink *, s32, Message *) throw();
};
struct Hit {
    Target *target;
    s32 part;
};
extern "C" void func_0044BE94(struct HitList *) throw();
struct HitList {
    Hit *data;
    s32 count;
    bool active;
    ~HitList() { func_0044BE94(this); }
};
struct boss_Pink {
    u8 pad[0x58];
    s32 state;
    u8 pad5C[0x94];
    s128 position;
    u8 pad100[0x44];
    bool attacking;
    u8 pad145[7];
    bool caught;
    u8 pad14D[0x333];
    Message message;
};

extern "C" {
HitList func_0028552C(Vec, f32, boss_Pink *, s32) throw();
Target *getPlayer() throw();
void boss_Pink_interact(boss_Pink *self);
}

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec addr(const Vec &a, const Vec &b) { return __builtin_mips5900_vadd(15, a, b, a); }

void boss_Pink_interact(boss_Pink *self)
{
    if (self->attacking) {
        HitList hits = func_0028552C(addr((Vec &)self->position, (Vec)pack(0, 10.0f, 0, 0)), 10.0f, self, 4);
        if (hits.active) {
            for (s32 i = 0; i < hits.count; i++) {
                hits.data[i].target->OnHit(self, hits.data[i].part, &self->message);
                Target *target = hits.data[i].target;
                if (target == getPlayer() && self->state == 7) {
                    Message m;
                    /* matching device: hold the zero key in t4; it is stored after the serial number is read. */
                    register s128 key asm("t4");
                    s64 serial = D_006A2F28;
                    key = 0;
                    m.key = key;
                    /* matching device: a volatile write keeps the flag after the serial number read. */
                    *(volatile bool *)&self->caught = true;
                    m.position = self->position;
                    m.serial = serial;
                    m.strength = self->message.strength;
                    /* matching device: order the flag after the position. */
                    asm("" : "+m"(self->caught) : "m"(m.position));
                    /* matching device: tie the zero key to the stored serial number, so the copy below reloads both. */
                    asm("" : "+r"(key), "+m"(m.serial));
                    m.direction = pack(0, 1.0f, 0, 0);
                    serial++;
                    D_006A2F28 = serial;
                    self->message = m;
                }
            }
        }
    }
}
