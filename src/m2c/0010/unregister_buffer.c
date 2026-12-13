typedef struct {
    void *vtable;
    char pad[0x20];
    void *data;
} Object;

extern char D_006A3550[];
extern void *D_00630278;
extern void func_0044E2D8(void *, Object **);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    Object *entry;

    p->vtable = D_006A3550;
    _ZdlPv(p->data);
    p->data = 0;
    if (D_00630278) {
        entry = p;
        func_0044E2D8(D_00630278, &entry);
    }
}

void func_0010C83C(Object *p)
{
    destroy(p);
}

void func_0010C890(Object *p)
{
    destroy(p);
}

void func_0010C8E4(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
