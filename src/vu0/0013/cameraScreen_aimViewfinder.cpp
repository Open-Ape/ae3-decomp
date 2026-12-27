/* matching device: -mvu0-use-vf1-vf31 enables full-width camera interpolation. */
#include "common.h"
#include "cinema_state.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

struct MenuManager;
struct CinemaName { s128 name[2]; };

extern "C" {
void WindowManager_construct(MenuManager *);
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
extern MenuManager *windowManager;
}

static inline MenuManager *manager()
{
    if (!windowManager) {
        MenuManager *m = (MenuManager *)_Znwj(0x1000);
        WindowManager_construct(m);
        windowManager = m;
    }
    return windowManager;
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Vec4;

/* A lane of a vector: reads shift it down, writes go through the out-of-line setter. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    void operator=(f32 f);
    void operator=(const ElemRef &other);
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: retain the EE shift latency and extract the low float word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void ElemRef::operator=(f32 f) { p->q = simd_Vector_with(p->q, i, f); }
inline void ElemRef::operator=(const ElemRef &other)
{
    f32 f = simd_Vector_get(other.p->q, other.i);
    p->q = simd_Vector_with(p->q, i, f);
}

extern "C" {
extern void *D_006A5AA0, *D_006A5AA4;
extern char menuKeys[];
extern u8 D_006326B0;
extern Vec4 D_00730460;
extern s32 D_00730450, D_00730474;
/* matching device: pass vectors as u128; the definition uses s128. */
void cameraKeeper_setPosition(void *, u128);
/* matching device: pass vectors as u128; the definition uses s128. */
void cameraKeeper_setTarget(void *, u128);
/* matching device: pass the display; the definition ignores it. */
int ButtonHelp_isActionOrShoulderPressed(void *);
void ButtonHelp_setKind(void *, int);
void ButtonHelp_toggleText(void *);
void ButtonHelp_setText(void *, int, char *, int, f32);
void CinemaClock_draw(void *, f32, f32, f32);
/* matching device: pass the next callback as a function pointer; the definition stores an integer. */
void CinemaState_setNext(CinemaState *, void (*)(void));
/* matching device: pass the frame; the definition ignores it. */
void cameraScreen_poseCast(int);
int screenFade_isBusy(void);
s32 sound_play(CinemaName *);
/* matching device: use the result as an integer; the definition returns a pointer. */
int MenuKeys_get(void *, int);
int WindowManager_open(MenuManager *, int, int);
/* matching device: type the menu as a pointer; the definition uses an integer. */
void WindowManager_close(MenuManager *, int);
/* matching device: pass the address of the caller's own copy; the definition takes the descriptor by value. */
void WindowManager_showMessage(MenuManager *, int, char *, char *, CinemaName *);
/* matching device: pass the color as u128; the definition takes an integer vector. */
void WindowManager_setTextSize(MenuManager *, int, u128);
void *buttonHelp_getInstance(int);
}

static inline u8 skipped()
{
    if (D_006326B0)
        return screenFade_isBusy() ^ 1;
    return 0;
}

struct Input {
    int unknown, buttons;
    f32 x, y, z, axis;
};

/* The camera path of the subject and the frames it runs between. */
struct Subject {
    Vec4 from, to;
    s32 start, end;
};

struct RecordState;
struct RecordResource {
    int unknown[2];
    f32 length;
};
struct ResourceLoader { char unknown; };

extern "C" {
void Layout_clear(RecordState *);
}

/* The recording that plays along with the studio camera. */
struct RecordState {
    RecordResource *resource;
    int unknown4, unknown8, unknownC, unknown10, unknown14, unknown18;
    RecordState()
    {
        resource = 0;
        unknown8 = 0;
        unknown4 = 0;
        unknownC = 0;
        unknown10 = 0;
        unknown14 = 0;
    }
    ~RecordState() { Layout_clear(this); }
};

extern "C" {
extern Subject D_00730430;
extern s32 D_00730454, D_00730470;
extern Vec4 D_00730410, D_007305C0, D_007305D0;
extern f32 D_007303E4, D_007303E8, D_007303EC, D_007303F0, D_00730420;
extern f32 D_007305B0, D_007305B4, D_007305E8, D_007305EC;
extern s8 D_00730598, D_007305A0;
extern u8 D_007305A8, D_007305E0;
extern int D_007305AC;
extern RecordState *D_007305E4;
extern ResourceLoader *boss_cutinLoader;
extern Input pads_states;
extern CinemaName D_006C8FF0, D_006C9010, D_006C9030, D_006C9050, D_006C9070;
extern char D_006C8B78[], D_006C8B88[], D_006C9090[], D_006C90D8[];
extern char D_006C90A8[], D_006C90C0[], D_006C90C8[], D_006C90F0[], D_006C90F8[];
void cameraKeeper_select(void *, int);
/* matching device: return the vector as u128; the definition uses s128. */
u128 cameraKeeper_getPosition(void *);
/* matching device: return the vector as u128; the definition uses s128. */
u128 cameraKeeper_getTarget(void *);
/* matching device: pass the field of view as a float; the definition omits the second argument. */
void cameraKeeper_setFieldOfView(void *, f32);
f32 cameraKeeper_getFieldOfView(void *);
/* matching device: pass vectors as u128; the definition uses s128. */
void castKeeper_setActorPosition(void *, int, u128);
/* matching device: type the cast as a pointer; the definition uses an integer. */
void castKeeper_showActor(void *, int, int);
void castKeeper_playNamedMotion(void *, int, CinemaName *, f32);
void screenFade_fromBlack(f32);
void *getGameValues(void);
CinemaName Octaword_fromText(char *);
s32 Variables_getNumber(void *, CinemaName *);
/* matching device: use the result as a pointer; the definition returns an integer. */
void *LayoutFinder_find(ResourceLoader *, char *, char *, char *);
void Layout_visitPictures(RecordState *);
void Layout_setFile(RecordState *, void *);
void Layout_createSprites(RecordState *, int);
void Layout_setFlags(RecordState *, int);
void Layout_clearFlags(RecordState *, int);
/* matching device: pass the scaled flag as an int; the definition takes a byte. */
void Layout_setPictureOpacity(RecordState *, int, int, f32);
int Layout_findPictureOrFirst(RecordState *, char *);
/* matching device: type the recording as a pointer; the definition uses an integer. */
void Layout_setFrame(RecordState *, f32);
f32 sinf(f32);
f32 cosf(f32);
void cameraScreen_close(void);
void cameraScreen_chooseEndPlace(void);
void cameraScreen_showAction(void);
void cameraScreen_aimViewfinder(void);
}

static inline ResourceLoader *loader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = new ResourceLoader;
    return boss_cutinLoader;
}

static inline bool is_reversed(void *settings, CinemaName *name)
{
    return (u8)Variables_getNumber(settings, name) ^ 1;
}

static inline void release()
{
    Layout_clear(D_007305E4);
    delete D_007305E4;
}

/* Shows the view through the film camera at the start place, where the player sets direction and zoom before the
 * recording. */
extern "C" void cameraScreen_aimViewfinder(void)
{
    MenuManager *m = manager();
    if (!D_00730598)
        D_00730598 = 1;
    if (!D_007305A0)
        D_007305A0 = 1;
    if (start(cinema())) {
        D_007305A8 = 0;
        D_007303E4 = 0.0f;
        D_007303EC = 0.0f;
        void *view = D_006A5AA0;
        cameraKeeper_select(view, D_00730470);
        if (D_00730430.start) {
            {
                void *view = D_006A5AA0;
                cameraKeeper_setPosition(view, D_00730430.from.q);
            }
            {
                void *view = D_006A5AA0;
                cameraKeeper_setTarget(view, D_00730410.q);
            }
            if ((D_00730420 < 20.0f) | (D_00730420 > 60.0f))
                D_00730420 = 60.0f;
            {
                void *view = D_006A5AA0;
                cameraKeeper_setFieldOfView(view, D_00730420);
            }
            {
                void *view = D_006A5AA0;
                D_007305C0.q = cameraKeeper_getPosition(view);
            }
            {
                void *view = D_006A5AA0;
                D_007305D0.q = cameraKeeper_getTarget(view);
            }
            D_007303E4 = D_007303E8;
            D_007303EC = D_007303F0;
        } else {
            D_007305C0.q = D_00730430.from.q;
            D_007305C0[1] = 8.0f;
            void *camera = D_006A5AA0;
            cameraKeeper_setPosition(camera, D_007305C0.q);
            D_007305D0.q = D_00730430.from.q;
            D_007305D0[2] = 1.0f;
            D_007305D0[1] = 8.0f;
            {
                void *view = D_006A5AA0;
                cameraKeeper_setTarget(view, D_007305D0.q);
            }
            {
                void *view = D_006A5AA0;
                D_007305B4 = cameraKeeper_getFieldOfView(view);
            }
            camera = D_006A5AA0;
            cameraKeeper_setFieldOfView(camera, 60.0f);
            f32 high = 22.0f;
            D_007303EC = 0.0f;
            /* matching device: refer to the upper limit once more so that it takes the first float register. */
            __asm__("" : "+m"(D_007303EC) : "f"(high));
            if (D_007303EC >= high)
                D_007303EC = high;
            else if (D_007303EC <= -22.0f)
                D_007303EC = -22.0f;
        }
        CinemaName name;
        CinemaName *key = &name;
        D_007305AC = WindowManager_open(m, 4, 16);
        __builtin_memcpy(key, &D_006C8FF0, sizeof(*key));
        WindowManager_showMessage(m, D_007305AC, D_006C8B78, D_006C9090, key);
        WindowManager_setTextSize(m, D_007305AC, MakeVec4(0.7f, 0.7f, 0.7f, 0.7f));
        RecordState *record = new RecordState;
        D_007305E4 = record;
        Layout_setFile(record, LayoutFinder_find(loader(), D_006C90C8, D_006C90A8, D_006C90C0));
        Layout_createSprites(record, 16);
        Layout_clearFlags(D_007305E4, 12);
        Layout_visitPictures(D_007305E4);
        D_007305E8 = D_007305E4->resource->length - 1.0f;
        D_007305EC = 0.0f;
        D_007305E0 = 1;
        set_clock(D_00730450);
        D_007305B0 = 0.0f;
        screenFade_fromBlack(0.1f);
        ButtonHelp_setText(buttonHelp_getInstance(0), 0, D_006C8B88, 0, -1.0f);
        ButtonHelp_setKind(buttonHelp_getInstance(0), 8);
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        char *pad = menuKeys;
        Input *stick = &pads_states;
        MenuKeys_get(pad, 0);
        if (D_007305E0) {
            if (ButtonHelp_isActionOrShoulderPressed(buttonHelp_getInstance(0))) {
                CinemaName name = D_006C9010;
                sound_play(&name);
                WindowManager_close(m, D_007305AC);
                D_007305E0 = 0;
                ButtonHelp_setText(buttonHelp_getInstance(0), 1, D_006C90D8, 0, -1.0f);
                ButtonHelp_setKind(buttonHelp_getInstance(0), 4);
            }
        } else {
            if (MenuKeys_get(pad, 0) == 5) {
                CinemaName name = D_006C9030;
                sound_play(&name);
                D_007305A8 = 1;
            } else if (MenuKeys_get(pad, 0) == 6) {
                CinemaName name = D_006C9050;
                sound_play(&name);
                castKeeper_showActor(D_006A5AA4, D_00730474, 1);
                castKeeper_setActorPosition(D_006A5AA4, D_00730474, D_00730460.q);
                name = D_006C9070;
                {
                    void *cast = D_006A5AA4;
                    castKeeper_playNamedMotion(cast, D_00730474, &name, 1.0f);
                }
                set_clock(D_00730454);
                CinemaState_setNext(cinema(), cameraScreen_chooseEndPlace);
            } else if (MenuKeys_get(pad, 0) == 10) {
                ButtonHelp_toggleText(buttonHelp_getInstance(0));
            }
            if (stick->x != 0.0f) {
                D_007303E4 -= stick->x * 0.01f;
                if (D_007303E4 <= -3.1415927f)
                    D_007303E4 += 6.2831855f;
                if (D_007303E4 >= 3.1415927f)
                    D_007303E4 -= 6.2831855f;
            }
            if (stick->y != 0.0f) {
                void *settings = getGameValues();
                f32 rate = 0.1f;
                CinemaName name = Octaword_fromText(D_006C90F8);
                if (is_reversed(settings, &name))
                    rate = -0.1f;
                D_007303EC += stick->y * rate;
                if (D_007303EC >= 22.0f)
                    D_007303EC = 22.0f;
                else if (D_007303EC <= -22.0f)
                    D_007303EC = -22.0f;
            }
        }
        f32 x = -sinf(D_007303E4) * 10.0f;
        f32 z = -cosf(D_007303E4) * 10.0f;
        D_007305D0[0] = D_007305C0[0] + x;
        D_007305D0[2] = D_007305C0[2] + z;
        D_007305D0[1] = D_007305C0[1] - D_007303EC;
        void *camera = D_006A5AA0;
        cameraKeeper_setTarget(camera, D_007305D0.q);
        f32 zoom = cameraKeeper_getFieldOfView(D_006A5AA0);
        if (stick->axis != 0.0f) {
            zoom += stick->axis * 0.4f;
            zoom >?= 20.0f;
            zoom <?= 60.0f;
        }
        if ((s32)(D_007305B4 * 100.0f) != (s32)(zoom * 100.0f)) {
            if (D_007305B0 >= 0.44f - 0.04f)
                D_007305B0 = 0.44f;
            else
                D_007305B0 += 0.04f;
        } else {
            if (D_007305B0 <= 0.016f)
                D_007305B0 = 0.0f;
            else
                D_007305B0 -= 0.016f;
        }
        camera = D_006A5AA0;
        D_007305B4 = zoom;
        cameraKeeper_setFieldOfView(camera, zoom);
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        f32 zoom = cameraKeeper_getFieldOfView(D_006A5AA0);
        zoom -= 20.0f;
        zoom *= (1.0f / 40.0f);
        Layout_setFlags(D_007305E4, 8);
        Layout_setFrame(D_007305E4, 1.0f - zoom);
        Layout_setPictureOpacity(D_007305E4, Layout_findPictureOrFirst(D_007305E4, D_006C90F0), 0, 0.7f);
        release_state_register();
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730450);
        if (skipped()) {
            release();
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (D_007305A8) {
            release();
            CinemaState_setNext(cinema(), cameraScreen_showAction);
        }
    }
}
