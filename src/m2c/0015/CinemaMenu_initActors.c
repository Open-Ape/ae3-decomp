#include "m2c_ee_packed.h"

/* Types inferred from the 28-byte allocation and the 84-byte menu entry stride. */
typedef struct { int v[7]; } Object;
typedef struct { char name[64]; Object *obj; float pos; int size, id; float alpha; } Entry;
typedef struct { s128 data[2]; } Params;
extern char D_006CBDC0[], D_006CBED0[], D_006CBDA0[], D_006CBDB8[];
extern float D_00633EA0[];
extern void *windowManager, *boss_cutinLoader;
void *_Znwj(unsigned);
void WindowManager_construct(void *);
s32 LayoutFinder_find(void *, const char *, const char *, const char *);
void Layout_setFile(Object *, s32);
void Layout_createSprites(Object *, int);
void Layout_clearFlags(Object *, int);
void Layout_setTextureFrame(Object *, float);
void Layout_setTextureMode(Object *, int);
int *CinemaMenu_getItem(void *, int);
int WindowManager_open(void *, int, int);
void WindowManager_showMessage(void *, int, char *, char *, Params *);
s32 WindowManager_getText(void *, int);
s32 SHandle_h2p(s32);
void TextLabel_setStepsPerFrame(void *, int);
void WindowManager_setTextPlace(void *, int, s128);
void WindowManager_setFrameOpacity(void *, int, float);
void WindowManager_setTextSize(void *, int, s128);
void WindowManager_setTextStays(void *, int, int);
void WindowManager_setTextInstant(void *, int, int);
float WindowManager_setTextOpacity(void *, int, float);
void Layout_setOffset(Object *, float, float);

static inline void *manager(void)
{
    if (!windowManager) {
        void *p = _Znwj(4096);
        WindowManager_construct(p);
        windowManager = p;
    }
    return windowManager;
}

static inline void *resource(void)
{
    if (!boss_cutinLoader)
        boss_cutinLoader = _Znwj(1);
    return boss_cutinLoader;
}

extern void *D_006A5AAC;
extern float D_00633EC0[];
typedef struct { u8 pad[0x64]; s16 slots[4]; s8 flag; } Table;
Table *FilmList_getCurrentFilm(void *);
int sprintf(char *, const char *, ...);
extern Entry D_00633FE0[], D_00634130[];
extern Params D_006CC000, D_006CC020;
extern s32 D_00731224, D_00731228;
extern char D_006CC040[], D_006CC050[], D_006CC058[], D_006CC068[];
void Octaword_fromText(Params *, const char *);

/* Makes the list of the four actors of the film below Monkey Actors and the three commands Choose monkey, Perform
 * action and Fire. */
void CinemaMenu_initActors(void *self)
{
    Params params;
    int i;
    Table *table = FilmList_getCurrentFilm(D_006A5AAC);
    for (i = 0; i < 4; ++i) {
        if (table->slots[i] == -1)
            sprintf(D_00633FE0[i].name, D_006CC040);
        else
            sprintf(D_00633FE0[i].name, D_006CC068, table->slots[i]);
    }
    void *mgr = manager();
    for (i = 0; i < 4; ++i) {
        Entry *e = &D_00633FE0[i];
        Object *o = _Znwj(sizeof(Object));
        o->v[0] = 0;
        o->v[2] = 0;
        o->v[1] = 0;
        o->v[3] = 0;
        o->v[4] = 0;
        o->v[5] = 0;
        e->obj = o;
        Layout_setFile(o, LayoutFinder_find(resource(), D_006CBED0, D_006CBDA0, D_006CBDB8));
        Layout_createSprites(o, 6);
        Layout_clearFlags(e->obj, 12);
        Layout_setTextureFrame(e->obj, e->size);
        Layout_setTextureMode(e->obj, 5);
        e->id = WindowManager_open(mgr, 5, 6);
        Params *name = &params;
        if (table->slots[i] == -1) {
            *name = D_006CC000;
            WindowManager_showMessage(mgr, e->id, D_006CBDC0, e->name, name);
            TextLabel_setStepsPerFrame((void *)SHandle_h2p(WindowManager_getText(mgr, e->id)), 1);
            WindowManager_setTextStays(mgr, e->id, 1);
            WindowManager_setTextInstant(mgr, e->id, 1);
        } else {
            Octaword_fromText(name, D_006CC050);
            WindowManager_showMessage(mgr, e->id, D_006CC058, e->name, name);
            TextLabel_setStepsPerFrame((void *)SHandle_h2p(WindowManager_getText(mgr, e->id)), 1);
            WindowManager_setTextSize(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        }
        WindowManager_setTextPlace(mgr, D_00633FE0[i].id, m2c_ee_vec4_bits(0, 0, 0, 1));
        WindowManager_setFrameOpacity(mgr, D_00633FE0[i].id, 0);
        WindowManager_setTextSize(mgr, D_00633FE0[i].id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        WindowManager_setTextStays(mgr, D_00633FE0[i].id, 1);
        WindowManager_setTextInstant(mgr, D_00633FE0[i].id, 1);
        D_00633FE0[i].alpha = 0;
        WindowManager_setTextOpacity(mgr, D_00633FE0[i].id, 0);
    }
    int *state = CinemaMenu_getItem(self, 2);
    D_00633FE0[state[9]].alpha = 1;
    for (i = 0; i < 4; ++i) {
        int n = i - state[9] + 3;
        if (n <= 0) n = 0;
        else if (n >= 7) n = 7;
        Entry *e = &D_00633FE0[i];
        e->pos = D_00633EA0[n];
        Layout_setOffset(e->obj, 0, e->pos);
    }
    D_00731224 = 0;
    D_00731228 = 1;
    for (i = 0; i < 3; ++i) {
        Entry *e = &D_00634130[i];
        e->id = WindowManager_open(mgr, 5, 6);
        Params *name = &params;
        *name = D_006CC020;
        WindowManager_showMessage(mgr, e->id, D_006CBDC0, e->name, name);
        TextLabel_setStepsPerFrame((void *)SHandle_h2p(WindowManager_getText(mgr, e->id)), 1);
        WindowManager_setTextPlace(mgr, e->id, m2c_ee_vec4_bits(0, 0, 0, 1));
        WindowManager_setFrameOpacity(mgr, e->id, 0);
        WindowManager_setTextSize(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        WindowManager_setTextStays(mgr, e->id, 1);
        WindowManager_setTextInstant(mgr, e->id, 1);
        e->alpha = 0;
        WindowManager_setTextOpacity(mgr, e->id, 0);
        int n = i - D_00731224 + 3;
        if (n <= 0) n = 0;
        else if (n >= 6) n = 6;
        Entry *item = &D_00634130[i];
        item->pos = D_00633EC0[n];
        WindowManager_setTextPlace(mgr, item->id, m2c_ee_vec4_bits(.5f, item->pos, 0, 1));
    }
}
