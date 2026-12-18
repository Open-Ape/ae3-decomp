/* matching device: VU0 builtins and -fno-regmove keep the counter and its snapshot separate. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
/* Message and callback layout inferred from the stack stores and slot 6 call. */
typedef struct {
    s128 direction, zero;
    f32 strength;
    s128 key;
    u64 serial;
} Message;
typedef struct Actor Actor;
typedef s32 (*Send)(Actor *, void *, s32, Message *);
struct Actor { Send *vt; };
extern u64 D_006A2F28;
extern s128 D_006C0EA0;

/* matching device: keep the squared components in vector form. */
static inline Vec squared(Vec v)
{
    Vec m = __builtin_mips5900_vmul(15, v, v, v);
    m = __builtin_mips5900_vaddbc(11, m, m, 2, m);
    return __builtin_mips5900_vaddbc(15, m, m, 4, m);
}

/* matching device: keep the normalization sequence in the caller. */
static inline Vec normal(Vec v)
{
    /* matching device: read the architectural VU zero and one lanes. */
    register Vec zero asm("vf0");
    Vec sum = squared(v);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(zero, 8, sum, 1)), v);
}

s32 func_00221668(s32);
s128 func_00108830(void);

void func_0047ED94(void *self, Actor *actor)
{
    s32 valid = M2C_FIELD(self, u32 *, 0x4C) < 2;
    if ((u8)valid && func_00221668((s32)actor)) {
        s128 key = D_006C0EA0;
        Vec direction = normal((Vec)func_00108830());
        Message message;
        message.zero = 0;
        /* matching device: hold the method table in t4 during normalization. */
        register Send *vt asm("t4") = actor->vt;
        Send send = vt[6];
        /* matching device: retain the old serial in t5 through the t7 increment. */
        register u64 live asm("t7") = D_006A2F28;
        register u64 serial asm("t5") = live;
        asm("" : "+r"(live), "+r"(serial));
        D_006A2F28 = live + 1;
        message.direction = (s128)direction;
        message.strength = 20.0f;
        message.key = key;
        message.serial = serial;
        send(actor, self, 0, &message);
    }
}
