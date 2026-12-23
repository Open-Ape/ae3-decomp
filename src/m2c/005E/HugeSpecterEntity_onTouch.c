#include "common.h"
#include "m2c_ee_packed.h"


typedef struct { s128 bits; u128 other; float amount; u128 name; long serial; } Message;
typedef struct Target Target;
struct Target { s32 (**vt)(Target *, s32, s32, Message *); };

extern u128 D_00718C10;
extern long D_006A2F28;

static inline void send(Target *t, s32 id, s32 value, Message *m, s128 bits, float amount, u128 name)
{
    long serial = D_006A2F28++;
    m->bits = bits;
    m->other = 0;
    m->amount = amount;
    m->name = name;
    m->serial = serial;
    t->vt[6](t, id, value, m);
}

#ifdef VERSION_SCPS_15096
Target *getPlayer(void);

/* The target passed in is not used here: the message goes to the current one, if there is one. */
void HugeSpecterEntity_onTouch(s32 id, Target *unused, s32 value)
{
    Message m;
    s128 xy = m2c_ee_ppacw_bits(1.0f, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 bits = m2c_ee_ppacw(zw, xy);
    if (getPlayer()) {
        Target *t = getPlayer();
        /* matching device: the store through a pointer stays behind the update of the counter. */
        Message *msg = &m;
        m.amount = 10.0f;
        m.bits = bits;
        m.other = 0;
        long serial = D_006A2F28++;
        m.name = D_00718C10;
        msg->serial = serial;
        t->vt[6](t, id, value, msg);
    }
}
#else
void HugeSpecterEntity_onTouch(s32 id, Target *t, s32 value)
{
    Message m;
    /* matching device: include/m2c_ee_packed.h ppacw asm helper, xy pair built before zw */
    s128 xy = m2c_ee_ppacw_bits(1.0f, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    send(t, id, value, &m, m2c_ee_ppacw(zw, xy), 10.0f, D_00718C10);
}
#endif
