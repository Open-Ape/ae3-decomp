#include "m2c_ee_packed.h"

typedef struct { int v[7]; } Object;
typedef union { s128 q[2]; int words[8]; } Params;
typedef struct { s128 q[2]; } Key;
typedef struct { Object *obj; int pad[3]; float scale; int id; float alpha; int state; } Item;
typedef struct {
    Item items[10];
    int unk140;
    int sel[10];
    int pad16C[2];
    int unk174;
    Object *title;
    u8 flag;
    u8 flags[4];
    u8 pad181[3];
    int a[4];
    int b[4];
} Self;
typedef struct { int pad[4]; int id; int pad2[3]; } Row;
typedef struct { Row rows[10]; int sel[10]; int pad168[6]; int a[4]; int b[4]; } Part;
typedef struct { int pad[4]; float alpha; int pad2[3]; } RowF;
typedef struct { int pad[4]; int state; int pad2[3]; } RowS;
typedef struct { char pad[0x170]; bool at[20]; } Bytes;
static inline Part *part(Self *self) { return (Part *)((char *)self + 4); }
static inline RowF *partF(Self *self) { return (RowF *)((char *)self + 8); }
static inline RowS *partS(Self *self) { return (RowS *)((char *)self + 12); }
extern "C" {
extern Key D_006CBD70;
extern char D_006CBD90[], D_006CBDC0[], D_006CBDD0[], D_006CBDA0[], D_006CBDB8[];
extern void *windowManager, *boss_cutinLoader, *D_006A5AA0;
extern float D_00731220;
extern s128 D_00731210;
void *_Znwj(unsigned);
void bzero(void *, unsigned);
int sprintf(char *, const char *, ...);
bool spriteLayers_create(int, int, int);
void CinemaMenu_initScreening(void *);
void CinemaMenu_initFile(void *);
void CinemaMenu_initActors(void *);
void CinemaMenu_initSets(void *);
void CinemaMenu_initCamera(void *);
void CinemaMenu_initRename(void *);
void CinemaMenu_initMusic(void *);
void CinemaMenu_initSounds(void *);
void CinemaMenu_initSubtitles(void *);
void CinemaMenu_initReturn(void *);
void WindowManager_construct(void *);
void *LayoutFinder_find(void *, char *, char *, char *);
void Layout_setFile(Object *, void *);
void Layout_createSprites(Object *, int);
void Layout_clearFlags(Object *, int);
void Layout_setTextureMode(Object *, int);
void Layout_visitPictures(Object *);
int *CinemaMenu_getItem(void *, int);
int WindowManager_open(void *, int, int);
void WindowManager_showMessage(void *, int, char *, char *, Params *);
int WindowManager_getText(void *, int);
int SHandle_h2p(int);
void TextLabel_setStepsPerFrame(void *, int);
void WindowManager_setTextPlace(void *, int, s128);
void WindowManager_setFrameOpacity(void *, int, float);
void WindowManager_setTextSize(void *, int, s128);
void WindowManager_setTextStays(void *, int, int);
void WindowManager_setTextInstant(void *, int, int);
void WindowManager_setTextCentred(void *, int, int);
float WindowManager_setTextOpacity(void *, int, float);
void cameraKeeper_select(void *, int);
void cameraKeeper_setPosition(void *, s128);
void cameraKeeper_setTarget(void *, s128);

}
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

/* Second copy of the constructor for derived classes, never called: sets up the main menu of Simian Cinema with its
 * ten icons and all lists below them. */
extern "C" void CinemaMenu_construct_base(Self *self)
{
    int i;
    char buf[16];
    void *mgr = manager();

    spriteLayers_create(6, 0x20, 0);
    spriteLayers_create(0x1F, 0x20, 0);
    CinemaMenu_initScreening(self);
    CinemaMenu_initFile(self);
    CinemaMenu_initActors(self);
    CinemaMenu_initSets(self);
    CinemaMenu_initCamera(self);
    CinemaMenu_initRename(self);
    CinemaMenu_initMusic(self);
    CinemaMenu_initSounds(self);
    CinemaMenu_initSubtitles(self);
    CinemaMenu_initReturn(self);
    for (i = 0; i < 10; ++i) {
        Item *e = self->items + i;
        Object *o;
        bzero(e, sizeof(Item));
        o = (Object *)_Znwj(sizeof(Object));
        o->v[0] = 0;
        o->v[2] = 0;
        o->v[1] = 0;
        o->v[3] = 0;
        o->v[4] = 0;
        o->v[5] = 0;
        e->obj = o;
        sprintf(buf, D_006CBD90, i);
        Object *obj = e->obj;
        Layout_setFile(obj, LayoutFinder_find(resource(), buf, D_006CBDA0, D_006CBDB8));
        Layout_createSprites(obj, 6);
        Layout_clearFlags(e->obj, 12);
        Layout_setTextureMode(e->obj, 5);
        partS(self)[i].state = 0;
        e->scale = 1;
        Layout_visitPictures(e->obj);
        {
            int *state = CinemaMenu_getItem(self, i);
            Params params;
            Params *name = &params;
            part(self)->rows[i].id = WindowManager_open(mgr, 5, 6);
            name->q[0] = D_006CBD70.q[0];
            name->q[1] = D_006CBD70.q[1];
            WindowManager_showMessage(mgr, part(self)->rows[i].id, D_006CBDC0, (char *)(state + 1), name);
        }
        TextLabel_setStepsPerFrame((void *)SHandle_h2p(WindowManager_getText(mgr, part(self)->rows[i].id)), 1);
        WindowManager_setTextPlace(mgr, part(self)->rows[i].id, m2c_ee_vec4_bits(0, 0, 0, 1));
        WindowManager_setFrameOpacity(mgr, part(self)->rows[i].id, 0);
        WindowManager_setTextSize(mgr, part(self)->rows[i].id, m2c_ee_vec4_bits(.7f, .7f, 1, 1));
        WindowManager_setTextStays(mgr, part(self)->rows[i].id, 1);
        WindowManager_setTextInstant(mgr, part(self)->rows[i].id, 1);
        WindowManager_setTextCentred(mgr, part(self)->rows[i].id, 1);
        partF(self)[i].alpha = 0;
        WindowManager_setTextOpacity(mgr, part(self)->rows[i].id, 0);
        part(self)->sel[i] = -1;
    }
    {
        Object *o = (Object *)_Znwj(sizeof(Object));
        o->v[0] = 0;
        o->v[2] = 0;
        o->v[1] = 0;
        o->v[3] = 0;
        o->v[4] = 0;
        o->v[5] = 0;
        self->title = o;
        Layout_setFile(o, LayoutFinder_find(resource(), D_006CBDD0, D_006CBDA0, D_006CBDB8));
        Layout_createSprites(o, 0x1F);
    }
    Layout_clearFlags(self->title, 12);
    Layout_setTextureMode(self->title, 5);
    Layout_visitPictures(self->title);
    cameraKeeper_select(D_006A5AA0, 0);
    cameraKeeper_setPosition(D_006A5AA0, m2c_ee_vec4_bits(0, 8, 0, 0));
    cameraKeeper_setTarget(D_006A5AA0, m2c_ee_vec4_bits(0, 0, 0, 0));
    D_00731220 = 0;
    D_00731210 = m2c_ee_vec4_bits(0, -220, 0, 0);
    for (i = 0; i < 4; ++i) {
        part(self)->a[i] = 0;
        part(self)->b[i] = 30;
        ((Bytes *)self)->at[i + 13] = 0;
    }
    self->unk174 = 0;
    self->flag = 0;
}
