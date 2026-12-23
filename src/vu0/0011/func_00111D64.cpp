/* matching device: -mvu0-use-vf1-vf31 keeps normalization in VU registers. */
#include "common.h"
#include "m2c_ee_packed.h"

/* Inferred from the button tests, nearby object query and virtual calls. */
typedef f32 Vec __attribute__((vector_size(16)));
struct Pad {
    u32 held, pressed;
    u32 rest[4];
};

struct Handler;
struct Actions {
    void (*pad[11])(Handler *);
    void (*button200)(Handler *);
    void (*button80)(Handler *);
    void (*button100)(Handler *);
    void (*button40)(Handler *);
};

struct Handler {
    Actions *actions;
    u8 pad[0x54];
    void *context;
};

struct Message {
    s128 direction;
    s128 point;
    f32 power;
    s128 key;
    u64 serial;

    void init(Vec dir, f32 amount, u64 id)
    {
        direction = (s128)dir;
        point = 0;
        power = amount;
        key = 0;
        serial = id;
    }
};

struct Target;
struct TargetMethods {
    void *pad[6];
    s32 (*send)(Target *, Handler *, s32, Message *);
};

struct Target {
    TargetMethods *methods;
    u8 pad[0x2C];
    s128 position;
};

struct Pair {
    Target *object;
    s32 value;
};

struct List {
    Pair *entries;
    s32 count, pad[2];
};

struct Input { Pad first, second; };

extern "C" {
extern s32 D_00635470;
extern Input D_006496F8;
extern u8 D_006354EA, D_006354E0;
extern u64 D_006A2F28;
extern f32 D_00649918;
void func_0010C624(void *);
void func_0028552C(List *, s128, f32, Handler *, s32);
Target *func_00221644();
void func_0044BE94(List *);
void *func_0015C1E8();
s32 func_0015C128(void *);
void func_0010DB5C();
}

static inline s32 actionsEnabled()
{
    s32 flag = 0;
    if (D_006354EA)
        flag = D_006354E0 == 0;
    return flag;
}

static inline Vec horizontalDirection(s128 position)
{
    /* matching device: insert a scalar zero into the second lane. */
    m2c_ee_v4si lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(position));
    m2c_ee_v2di hi = __builtin_mips5900_pcpyud((m2c_ee_v2di)position, (m2c_ee_v2di)position);
    Vec v = (Vec)__builtin_mips5900_pcpyld(hi, (m2c_ee_v2di)lo);
    /* matching device: vf0 supplies the reciprocal numerator. */
    register Vec unit asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline void affectTarget(List &list, Message &msg, Handler *self, s32 i, f32 power)
{
    /* matching device: add the byte offset before the list base. */
    Pair *pair = (Pair *)(i * sizeof(Pair) + (u32)list.entries);
    Target *target = pair->object;
    Vec dir = horizontalDirection(target->position);
    s32 param = pair->value;
    msg.init(dir, power, D_006A2F28++);
    target->methods->send(target, self, param, &msg);
}

extern "C" void func_00111D64(Handler *self)
{
    Pad primary;
    Pad secondary;
    List list;
    Message msg;

    func_0010C624(self->context);
    if (D_00635470) {
        Input *input = &D_006496F8;
        primary = input->second;
        secondary = input->second;
    } else {
        Input *input = &D_006496F8;
        primary = input->first;
        secondary = input->second;
    }

    if (actionsEnabled() == 1) {
        if (primary.held & 0x2000) {
            if (primary.pressed & 0x100) {
                func_0028552C(&list, m2c_ee_vec4_bits(0, 0, 0, 0), 3000.0f, self, 4);
                for (s32 i = 0; i < list.count; ++i) {
                    Target *obj = list.entries[i].object;
                    if (obj != func_00221644())
                        affectTarget(list, msg, self, i, 1000.0f);
                }
                func_0044BE94(&list);
            }
            if (primary.pressed & 0x40) {
                D_00649918 = 10.0f;
                Target *target = func_00221644();
                u64 serial = D_006A2F28++;
                f32 one = 1.0f;
                /* matching device: keep the zero lane in t6 through both packs. */
                register f32 zero asm("t6") = 0.0f;
                s128 xy = m2c_ee_ppacw_bits(zero, zero);
                s128 zw = m2c_ee_ppacw_bits(zero, one);
                Vec dir = (Vec)m2c_ee_ppacw(zw, xy);
                /* matching device: reuse t6 for the method table after packing. */
                register TargetMethods *methods asm("t6") = target->methods;
                msg.init(dir, 1000.0f, serial);
                methods->send(target, self, 0, &msg);
            }
#ifndef VERSION_SCPS_15096
            if (primary.pressed & 0x80) {
                func_0028552C(&list, m2c_ee_vec4_bits(0, 0, 0, 0), 3000.0f, self, 4);
                for (s32 i = 0; i < list.count; ++i) {
                    Target *obj = list.entries[i].object;
                    if (obj != func_00221644())
                        affectTarget(list, msg, self, i, 10.0f);
                }
                func_0044BE94(&list);
            }
#endif
        } else {
            if (primary.pressed & 0x200)
                self->actions->button200(self);
            if (primary.pressed & 0x40)
                self->actions->button40(self);
            if (primary.pressed & 0x80)
                self->actions->button80(self);
            if (primary.pressed & 0x100)
                self->actions->button100(self);
        }
    }

    if ((primary.held & 0x1000) || (secondary.held & 0x1000)) {
        if (!func_0015C128(func_0015C1E8()) && actionsEnabled() == 1)
            func_0010DB5C();
    }
}
