typedef int Quad __attribute__((mode(TI)));
typedef struct { Quad slots[8]; float x, y; unsigned char flags[2]; } State;
typedef struct { void *vtable; char pad[0x9C]; } Owner;
extern State D_0073B3E0;
extern int D_00647948;
extern char D_006ADB60[], D_006A32A8[];
extern void func_004DA704(State *);
extern void func_004DB5F0(void *);
extern void _ZdlPv(void *);

void func_004DA748(Owner *self)
{
    State empty;
    self->vtable = D_006ADB60;
    func_004DA704(&empty);
    D_0073B3E0 = empty;
    D_00647948 = 0;
    func_004DB5F0(self + 1);
    self->vtable = D_006A32A8;
}

void func_004DA804(Owner *self)
{
    State empty;
    self->vtable = D_006ADB60;
    func_004DA704(&empty);
    D_0073B3E0 = empty;
    D_00647948 = 0;
    func_004DB5F0(self + 1);
    self->vtable = D_006A32A8;
    _ZdlPv(self);
    __asm__ volatile("");
}

void func_004DA704(State *state)
{
    /* Preserve the two-quadword temporary area in the retail frame. */
    Quad pair[2];
    __asm__("" : "=m"(pair));
    state->y = 1.0f;
    state->x = 1.0f;
    state->slots[7] = 0;
    state->slots[4] = 0;
    state->slots[5] = 0;
    state->slots[2] = 0;
    state->slots[3] = 0;
    state->slots[0] = 0;
    state->slots[1] = 0;
    state->slots[6] = 0;
}

void func_004DAE44(State *state)
{
    /* Preserve the two-quadword temporary area in the retail frame. */
    Quad pair[2];
    __asm__("" : "=m"(pair));
    state->flags[1] = 0;
    state->flags[0] = 0;
    state->x = 1.0f;
    state->y = 1.0f;
    state->slots[7] = 0;
    state->slots[4] = 0;
    state->slots[5] = 0;
    state->slots[2] = 0;
    state->slots[3] = 0;
    state->slots[0] = 0;
    state->slots[1] = 0;
    state->slots[6] = 0;
}

typedef struct { Quad key[2]; char rest[0x310]; } Config;
typedef struct {
    void *vtable;
    Config config;
    char unknown[0x48];
    unsigned char active;
    int field38C, field390;
    State state;
    unsigned char enabled;
    char pad[15];
    int field440;
} Context;
extern char D_006ADC78[], D_006DFE88[];
extern void func_0037C27C(Quad *);
extern int func_0037BBAC(const char *);

void func_004DB658(Context *self, const Config *config)
{
    Quad key[2];
    self->vtable = D_006ADC78;
    self->config = *config;
    func_004DAE44(&self->state);
    key[0] = config->key[0];
    key[1] = config->key[1];
    /* Keep the temporary key address in the first argument register. */
    register Quad *ptr __asm__("$4") = key;
    __asm__("" : "+r"(ptr));
    __asm__ volatile("");
    self->enabled = 0;
    self->active = 0;
    self->field38C = 0;
    self->field390 = 0;
    self->field440 = 0;
    func_0037C27C(ptr);
    if (func_0037BBAC(D_006DFE88)) self->enabled = 1;
}
