#include <stddef.h>

typedef struct {
    void *vtable;
#ifdef VERSION_SCPS_15096
    char pad[0x240];
#else
    char pad[0x268];
#endif
    int ids[2];
    char reserved[0x14];
    void *parts[5], *last;
#ifdef VERSION_SCPS_15096
    char space[0xC4];
    char state[0x230];
#else
    char space[0xE0];
    char state[0x330];
#endif
    void *handles[2];
#ifdef VERSION_SCPS_15096
    char gap[12], group[1];
#else
    char gap[8], group[1];
#endif
} Object;

extern char D_006AF960[];
extern int func_0037052C(void *);
extern void *func_003704E8(void *);
extern void func_001F0268(void *);
extern void func_002580AC(void *);
extern void func_0038D4FC(void *);
extern void func_00288530(int);
extern void func_00257D1C(void *);
extern void func_00256D2C(void *);
extern void func_0025B5F0(Object *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    /* Preserve the EE register allocation for the part cleanup loop. */
    register int i __asm__("s3");
    int j;
    register void **next __asm__("s2");
    register void *part __asm__("s0");
    char *cursor;

    p->vtable = D_006AF960;
    if ((unsigned char)func_0037052C(p->handles[0]))
        func_001F0268(func_003704E8(p->handles[0]));
    if ((unsigned char)func_0037052C(p->handles[1]))
        func_001F0268(func_003704E8(p->handles[1]));
    next = p->parts;
    func_002580AC(p->group);
    i = 4;
    for (; i >= 0; --i) {
        if ((part = *next++)) {
            func_0038D4FC(part);
            _ZdlPv(part);
        }
    }
    if ((part = p->last)) {
        func_0038D4FC(part);
        _ZdlPv(part);
    }
    cursor = (char *)p;
    for (j = 0; j < 2; j++) {
        int *id = (int *)(cursor + offsetof(Object, ids));
        if (*id != 34) {
            func_00288530(*id);
            *id = 34;
        }
        cursor += sizeof(int);
    }
    func_00257D1C(p->group);
    func_00256D2C(p->state);
    func_0025B5F0(p);
    /* Keep the destructor epilogue after the last call. */
    __asm__ volatile ("" ::: "memory");
}

void func_0028AF38(Object *p)
{
    destroy(p);
}

void func_0028B070(Object *p)
{
    destroy(p);
}

void func_0028B1A8(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
