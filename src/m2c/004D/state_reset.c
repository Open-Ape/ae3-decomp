typedef int Quad __attribute__((mode(TI)));
typedef struct { Quad slots[8]; float x, y; unsigned char flags[2]; } State;
typedef struct { void *vtable; char pad[0x9C]; } Owner;
extern State D_0073B3E0;
extern int D_00647948;
extern char StageIntroEvent_vtable[], ModelEvent_vtable[];
extern void StageIntroSettings_construct(State *);
extern void DemoCameraPlayer_destruct(void *);
extern void _ZdlPv(void *);

/* Ends the intro of a stage: clears the stored settings and the pointer to the event and removes its camera. */
void StageIntroEvent_destruct(Owner *self)
{
    State empty;
    self->vtable = StageIntroEvent_vtable;
    StageIntroSettings_construct(&empty);
    D_0073B3E0 = empty;
    D_00647948 = 0;
    DemoCameraPlayer_destruct(self + 1);
    self->vtable = ModelEvent_vtable;
}

/* Ends the intro of a stage as the destructor does and frees the event. */
void StageIntroEvent_delete(Owner *self)
{
    State empty;
    self->vtable = StageIntroEvent_vtable;
    StageIntroSettings_construct(&empty);
    D_0073B3E0 = empty;
    D_00647948 = 0;
    DemoCameraPlayer_destruct(self + 1);
    self->vtable = ModelEvent_vtable;
    _ZdlPv(self);
    __asm__ volatile("");
}

/* Start values for the settings of a stage intro: no motions, both blend times one second. */
void StageIntroSettings_construct(State *state)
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

/* Start values for the settings of a camera player: no motions, blend times of one second, no fades and no skipping. */
void DemoCameraSettings_construct(State *state)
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
extern char DemoLauncherEvent_vtable[], D_006DFE88[];
extern void luaParam_setNamespaceFromName(Quad *);
extern int luaParam_getFlag(const char *);

/* Prepares the event of a demo launcher and reads "flg_copy_cam": whether the play camera takes over the last view of
 * the demo. */
void DemoLauncherEvent_construct(Context *self, const Config *config)
{
    Quad key[2];
    self->vtable = DemoLauncherEvent_vtable;
    self->config = *config;
    DemoCameraSettings_construct(&self->state);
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
    luaParam_setNamespaceFromName(ptr);
    if (luaParam_getFlag(D_006DFE88)) self->enabled = 1;
}
