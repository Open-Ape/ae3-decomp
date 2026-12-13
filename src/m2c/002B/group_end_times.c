typedef struct { int pad[2]; float end; } Data;
typedef struct { Data *data; int a, b, c, d, e, tail; } Group;
typedef struct { Group *group; float time; int pad; unsigned char active; } Control;
extern void *D_006A3320;
extern char D_006F69C0[], D_006F69C8[], D_006F7330[];
extern const float D_006F7344[], D_006F7348[];
void *_Znwj(unsigned);
void *func_0038FCC4(void *, const char *, const char *, const char *);
void func_0038D2DC(Group *, void *);
void func_0038D610(Group *, int);
void func_0038DA5C(Group *, int);

void func_002B2D1C(Control *self)
{
    Group *group = _Znwj(sizeof(Group));
    group->data = 0;
    group->b = 0;
    group->a = 0;
    group->c = 0;
    group->d = 0;
    group->e = 0;
    self->group = group;
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    func_0038D2DC(group, func_0038FCC4(D_006A3320, D_006F7330, D_006F69C0, D_006F69C8));
    func_0038D610(group, 7);
    func_0038DA5C(self->group, 4);
    register Group *current asm("t7") = self->group;
    __asm__("" : "+r"(current));
    self->active = 0;
    __asm__ volatile("" ::: "memory");
    Data *data = current->data;
    float end = data->end;
    register const float *offset asm("t7") = D_006F7344;
    __asm__("" : "+r"(offset) : "f"(end));
    self->time = end - *offset;
}

void func_002B2DF8(Control *self)
{
    Group *group = _Znwj(sizeof(Group));
    group->data = 0;
    group->b = 0;
    group->a = 0;
    group->c = 0;
    group->d = 0;
    group->e = 0;
    self->group = group;
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    func_0038D2DC(group, func_0038FCC4(D_006A3320, D_006F7330, D_006F69C0, D_006F69C8));
    func_0038D610(group, 7);
    func_0038DA5C(self->group, 4);
    register Group *current asm("t7") = self->group;
    __asm__("" : "+r"(current));
    self->active = 0;
    __asm__ volatile("" ::: "memory");
    Data *data = current->data;
    float end = data->end;
    register const float *offset asm("t7") = D_006F7348;
    __asm__("" : "+r"(offset) : "f"(end));
    self->time = end - *offset;
}
