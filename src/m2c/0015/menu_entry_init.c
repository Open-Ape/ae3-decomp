#include "m2c_ee_packed.h"

typedef struct { int v[7]; } Object;
typedef struct { char name[64]; Object *obj; float pos; int size, id; float alpha; } Entry;
typedef struct { s128 data[2]; } Params;
extern Params D_006CBEB0, D_006CC490, D_006CC630, D_006CC6D0;
extern char D_006CBDC0[], D_006CBED0[], D_006CBDA0[], D_006CBDB8[];
extern Entry D_00633EE0[], D_006349C8[], D_00635108[], D_00635160[];
extern float D_00633EA0[];
extern void *windowManager, *boss_cutinLoader;
void *_Znwj(unsigned);
void WindowManager_construct(void *);
void *LayoutFinder_find(void *, char *, char *, char *);
void Layout_setFile(Object *, void *);
void Layout_createSprites(Object *, int);
void Layout_clearFlags(Object *, int);
void Layout_setTextureFrame(Object *, float);
void Layout_setTextureMode(Object *, int);
int *CinemaMenu_getItem(void *, int);
int WindowManager_open(void *, int, int);
void WindowManager_showMessage(void *, int, char *, char *, Params *);
void *WindowManager_getText(void *, int);
void *SHandle_h2p(void *);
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

extern Entry D_006351B8[];
extern Params D_006CC770;
extern int D_00731234;

/* Layout names are provisional. The two-entry menu also resets D_00731234.
 * The single-entry handlers keep the shifted position in v0 through the clamp. */
#define DEFINE_MENU_INIT(fn, entries, key, selection, count) \
void fn(void *self) \
{ \
    int i; \
    void *mgr = manager(); \
 \
    for (i = 0; i < count; ++i) { \
        Entry *e = &entries[i]; \
        Object *o = _Znwj(sizeof(Object)); \
        o->v[0] = 0; \
        o->v[2] = 0; \
        o->v[1] = 0; \
        o->v[3] = 0; \
        o->v[4] = 0; \
        o->v[5] = 0; \
        e->obj = o; \
        Layout_setFile(o, LayoutFinder_find(resource(), D_006CBED0, D_006CBDA0, D_006CBDB8)); \
        Layout_createSprites(o, 6); \
        Layout_clearFlags(e->obj, 12); \
        Layout_setTextureFrame(e->obj, e->size); \
        Layout_setTextureMode(e->obj, 5); \
        CinemaMenu_getItem(self, i); \
        e->id = WindowManager_open(mgr, 5, 6); \
        Params params; \
        Params *name = &params; \
        *name = key; \
        WindowManager_showMessage(mgr, e->id, D_006CBDC0, e->name, name); \
        TextLabel_setStepsPerFrame(SHandle_h2p(WindowManager_getText(mgr, e->id)), 1); \
        WindowManager_setTextPlace(mgr, e->id, m2c_ee_vec4_bits(0, 0, 0, 1)); \
        WindowManager_setFrameOpacity(mgr, e->id, 0); \
        WindowManager_setTextSize(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1)); \
        WindowManager_setTextStays(mgr, e->id, 1); \
        WindowManager_setTextInstant(mgr, e->id, 1); \
        e->alpha = 0; \
        WindowManager_setTextOpacity(mgr, e->id, 0); \
    } \
    entries[CinemaMenu_getItem(self, selection)[9]].alpha = 1; \
    int *state = CinemaMenu_getItem(self, selection); \
    for (i = 0; i < count; ++i) { \
        int n; \
        int index = i - state[9]; \
        if (count == 1) { \
            register int value __asm__("v0") = index + 3; \
            __asm__("" : "+r"(value) : "r"(index)); \
            n = value; \
        } else n = index + 3; \
        if (n <= 0) n = 0; \
        else if (n >= 7) n = 7; \
        Entry *e = &entries[i]; \
        e->pos = D_00633EA0[n]; \
        Layout_setOffset(e->obj, 0, e->pos); \
    } \
    if (count == 2) D_00731234 = -1; \
}

DEFINE_MENU_INIT(CinemaMenu_initScreening, D_00633EE0, D_006CBEB0, 0, 1)
DEFINE_MENU_INIT(CinemaMenu_initRename, D_006349C8, D_006CC490, 5, 1)
DEFINE_MENU_INIT(CinemaMenu_initSounds, D_00635108, D_006CC630, 7, 1)
DEFINE_MENU_INIT(CinemaMenu_initSubtitles, D_00635160, D_006CC6D0, 8, 1)
DEFINE_MENU_INIT(CinemaMenu_initReturn, D_006351B8, D_006CC770, 9, 2)
