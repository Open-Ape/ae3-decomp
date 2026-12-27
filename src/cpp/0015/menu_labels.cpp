#include "m2c_ee_packed.h"

namespace {
/* Layout inferred from the four signed slot numbers and 0x54-byte entry stride. */
struct SlotTable { u8 pad[0x64]; s16 slots[4]; s8 flag; };
struct Object { int v[7]; };
struct Entry { char name[64]; Object *obj; float pos; int size, id; float alpha; };
struct Params { s128 data[2]; };
struct State { int group; char name[32]; int selected; float x; u8 forward; u8 pad[3]; };
struct Menu { u8 pad[0x17c]; u8 active; };

extern "C" {
extern Entry D_00633FE0[];
extern Params D_006CC080;
extern char D_006CC040[], D_006CC050[], D_006CC058[], D_006CC068[];
/* The first argument is the result buffer for the pair of quadwords. */
void Octaword_fromText(Params *, const char *);
extern void *D_006A5AAC, *windowManager;
extern char D_006CBDC0[], D_006CC350[], D_006CC360[];
extern Entry D_00634918[];
extern Params D_006CC310, D_006CC330, D_006CC370;
extern void *boss_cutinLoader;
extern Entry D_00634970[];
extern float D_00633EA0[], D_00633EC0[];
extern char D_006CBED0[], D_006CBDA0[], D_006CBDB8[];
extern int D_0073122C, D_00731230;
void WindowManager_setTextColor(void *, int, s128);
void WindowManager_setFrameOpacity(void *, int, float);
void Layout_setOffset(Object *, float, float);
void *LayoutFinder_find(void *, char *, char *, char *);
void Layout_setFile(Object *, void *);
void Layout_createSprites(Object *, int);
void Layout_clearFlags(Object *, int);
void Layout_setTextureFrame(Object *, float);
void Layout_setTextureMode(Object *, int);
State *CinemaMenu_getItem(Menu *, int);
int WindowManager_open(void *, int, int);
SlotTable *FilmList_getCurrentFilm(void *);
int sprintf(char *, const char *, ...);
void *_Znwj(unsigned);
void WindowManager_construct(void *);
void WindowManager_showMessage(void *, int, char *, char *, Params *);
void *WindowManager_getText(void *, int);
void *SHandle_h2p(void *);
void TextLabel_setStepsPerFrame(void *, int);
void WindowManager_setTextSize(void *, int, s128);
float WindowManager_setTextOpacity(void *, int, float);
void WindowManager_setTextPlace(void *, int, s128);
void WindowManager_setTextStays(void *, int, int);
void WindowManager_setTextInstant(void *, int, int);
}

static inline void *manager()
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

static inline void formatLabel()
{
    SlotTable *table = FilmList_getCurrentFilm(D_006A5AAC);
    /* matching device: Keep both halves of each format address in the argument register. */
    register const char *fmt asm("a1");
    if (!table->flag)
        fmt = D_006CC360;
    else
        fmt = D_006CC350;

    sprintf(D_00634918[0].name, fmt);
}

static inline void initEntry(void *mgr, Entry *e, Params *name, const Params &key)
{
    e->id = WindowManager_open(mgr, 5, 6);
    *name = key;
    WindowManager_showMessage(mgr, e->id, D_006CBDC0, e->name, name);
    TextLabel_setStepsPerFrame(SHandle_h2p(WindowManager_getText(mgr, e->id)), 1);
    WindowManager_setTextPlace(mgr, e->id, m2c_ee_vec4_bits(0, 0, 0, 1));
    WindowManager_setFrameOpacity(mgr, e->id, 0);
    WindowManager_setTextSize(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
    WindowManager_setTextStays(mgr, e->id, 1);
    WindowManager_setTextInstant(mgr, e->id, 1);
    e->alpha = 0;
    WindowManager_setTextOpacity(mgr, e->id, 0);
}

}

/* Makes the entry below the item Camera, called 'Create/Edit film data' until something is filmed and then 'Film', and
 * its command Start filming. */
extern "C" void CinemaMenu_initCamera(Menu *self)
{
    formatLabel();
    void *mgr = manager();
    Params params;
    for (int i = 0; i < 1; ++i) {
        Entry *e = &D_00634918[i];
        Object *o = (Object *)_Znwj(sizeof(Object));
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
        CinemaMenu_getItem(self, i);
        initEntry(mgr, e, &params, D_006CC310);
    }

    /* matching device: Keep the manager and the single entry index live across both lookups. */
    int row = 0;
    asm("" : "+r"(mgr), "+r"(row));
    D_00634918[CinemaMenu_getItem(self, 4)->selected].alpha = 1;

    {
        State *state = CinemaMenu_getItem(self, 4);
        int index = -state->selected;
        /* matching device: Keep the shifted index in v0 through the clamp. */
        register int value asm("v0") = index + 3;
        asm("" : "+r"(value) : "r"(index));
        int n = value;
        if (n <= 0) n = 0;
        else if (n >= 7) n = 7;
        Entry *e = &D_00634918[row];
        e->pos = D_00633EA0[n];
        /* matching device: Reuse the row register for the direction across the position call. */
        register int one asm("s1") = 1;
        Layout_setOffset(e->obj, 0, e->pos);
        D_0073122C = 0;
        D_00731230 = one;
    }
    for (int i = 0; i < 1; ++i) {
        Entry *e = &D_00634970[i];
        initEntry(mgr, e, &params, D_006CC330);
        int n = i - D_0073122C + 3;
        if (n <= 0) n = 0;
        else if (n >= 6) n = 6;
        Entry *item = &D_00634970[i];
        item->pos = D_00633EC0[n];
        WindowManager_setTextPlace(mgr, item->id, m2c_ee_vec4_bits(.5f, item->pos, 0, 1));
        WindowManager_setTextColor(mgr, item->id, m2c_ee_vec4_bits(1, 1, 0, 1));
    }
}

/* Changes the caption of the Camera entry from 'Create/Edit film data' to 'Film' after filming and closes its command
 * Start filming. */
extern "C" void CinemaMenu_refreshCamera(Menu *menu)
{
    formatLabel();
    void *mgr = manager();
    for (int i = 0; i < 1; ++i) {
        Entry *e = &D_00634918[i];
        Params params;
        Params *name = &params;
        *name = D_006CC370;
        WindowManager_showMessage(mgr, e->id, D_006CBDC0, e->name, name);
        TextLabel_setStepsPerFrame(SHandle_h2p(WindowManager_getText(mgr, e->id)), 1);
        WindowManager_setTextSize(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        WindowManager_setTextOpacity(mgr, e->id, e->alpha);
        WindowManager_setTextPlace(mgr, e->id, m2c_ee_vec4_bits(0, 0, 1, 1));
        WindowManager_setTextStays(mgr, e->id, 1);
        WindowManager_setTextInstant(mgr, e->id, 1);
    }
    menu->active = 0;
}

/* Shows the names of the four actors again after one was hired, fired or directed, and closes the list of commands. */
extern "C" void CinemaMenu_refreshActors(Menu *menu)
{
    SlotTable *table = FilmList_getCurrentFilm(D_006A5AAC);
    for (int i = 0; i < 4; ++i) {
        if (table->slots[i] == -1)
            sprintf(D_00633FE0[i].name, D_006CC040);
        else
            sprintf(D_00633FE0[i].name, D_006CC068, table->slots[i]);
    }

    void *mgr = manager();
    for (int i = 0; i < 4; ++i) {
        Params params;
        Params *name = &params;
        if (table->slots[i] == -1) {
            Entry *e = &D_00633FE0[i];
            *name = D_006CC080;
            WindowManager_showMessage(mgr, e->id, D_006CBDC0, e->name, name);
            TextLabel_setStepsPerFrame(SHandle_h2p(WindowManager_getText(mgr, e->id)), 1);
            WindowManager_setTextStays(mgr, e->id, 1);
            WindowManager_setTextInstant(mgr, e->id, 1);
        } else {
            Octaword_fromText(name, D_006CC050);
            Entry *e = &D_00633FE0[i];
            WindowManager_showMessage(mgr, e->id, D_006CC058, e->name, name);
            TextLabel_setStepsPerFrame(SHandle_h2p(WindowManager_getText(mgr, e->id)), 1);
            WindowManager_setTextSize(mgr, e->id, m2c_ee_vec4_bits(.5f, .5f, 1, 1));
        }
        /* matching device: Build XY first to keep the final pack in the call delay slot. */
        s128 xy = m2c_ee_ppacw_bits(0.0f, 0.0f);
        Entry *e = &D_00633FE0[i];
        WindowManager_setTextPlace(mgr, e->id, m2c_ee_ppacw(m2c_ee_ppacw_bits(1.0f, 1.0f), xy));
        WindowManager_setTextOpacity(mgr, e->id, e->alpha);
    }
    menu->active = 0;
}
