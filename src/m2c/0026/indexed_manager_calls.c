typedef struct { char **begin, **end; } List;
typedef struct {
    char pad00[0x20];
    List list20;
    char pad28[0x58];
    List list80;
    char pad88[0x10];
    List list98;
} Manager;
extern Manager *D_006496D8;
extern void func_0026012C(void *, void *);
extern void func_002602F4(void *, const void *);
extern void func_00512610(void *, void *);
extern void func_00260534(void *, void *);

void func_002667D4(int index, void *arg1)
{
    List *list = &D_006496D8->list80;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_0026012C(*(char **)((char *)base + offset) + 100, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}

void func_0026681C(int index, const void *arg1)
{
    List *list = &D_006496D8->list80;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_002602F4(*(char **)((char *)base + offset) + 96, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}

void func_00266864(int index, void *arg1)
{
    List *list = &D_006496D8->list80;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_00512610(*(char **)((char *)base + offset) + 80, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}

void func_002668AC(int index, void *arg1)
{
    List *list = &D_006496D8->list80;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_00260534(*(char **)((char *)base + offset) + 104, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}

void func_00266928(int index, void *arg1)
{
    List *list = &D_006496D8->list20;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_0026012C(*(char **)((char *)base + offset) + 160, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}

void func_00266B4C(int index, void *arg1)
{
    List *list = &D_006496D8->list98;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_00512610(*(char **)((char *)base + offset) + 64, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}

void func_00266B94(int index, const void *arg1)
{
    List *list = &D_006496D8->list98;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_002602F4(*(char **)((char *)base + offset) + 80, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}

void func_00266BDC(int index, void *arg1)
{
    List *list = &D_006496D8->list98;
    unsigned offset = (unsigned)index * sizeof(char *);
    register char **base __asm__("t6") = list->begin;
    if (index < list->end - list->begin) {
        func_0026012C(*(char **)((char *)base + offset) + 84, arg1);
        __asm__ volatile ("" ::: "memory");
    }
}
