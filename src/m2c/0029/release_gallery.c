typedef struct { int words[8]; } Key;
typedef struct { char pad[0x25]; char active; char gap[10]; float value; } Widget;
typedef struct { char pad[0x114]; void *gallery; } Parent;
typedef struct {
    void *vtable;
    int reserved;
    Parent *parent;
    char pad[0x134];
    void *handles[2];
} Object;

extern char D_006AFFB0[], D_006AFFC8[], D_006F0AC0[], D_006F0AD0[];
extern int func_0037052C(void *);
extern void *func_003704E8(void *);
extern void func_001F0268(void *);
extern void Octaword_fromText(Key *, char *);
extern Widget *func_002A8F60(void *, Key *);
extern void _ZdlPv(void *);

static inline __attribute__((always_inline)) void destroy(Object *p)
{
    Key key;
    Widget *widget;
    void *gallery;

    p->vtable = D_006AFFB0;
    if ((unsigned char)func_0037052C(p->handles[1]))
        func_001F0268(func_003704E8(p->handles[1]));
    if ((unsigned char)func_0037052C(p->handles[0]))
        func_001F0268(func_003704E8(p->handles[0]));
    gallery = p->parent->gallery;
    if (gallery) {
        float zero = 0.0f;
        Octaword_fromText(&key, D_006F0AC0);
        widget = func_002A8F60(gallery, &key);
        /* Both widget resets share a floating-point zero across calls. */
        __asm__("" : "+f"(zero));
        widget->value = zero;
        widget->active = 0;
        Octaword_fromText(&key, D_006F0AD0);
        func_002A8F60(gallery, &key)->value = zero;
    }
    p->vtable = D_006AFFC8;
}

void func_00293510(Object *p)
{
    destroy(p);
}

void func_002935F4(Object *p)
{
    destroy(p);
}

void func_002936D8(Object *p)
{
    destroy(p);
    _ZdlPv(p);
}
