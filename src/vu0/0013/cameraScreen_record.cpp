#include "common.h"
#include "cinema_state.h"

/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring vector code. */

typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 w[2]; Name(const Name &); };
struct Layout { u8 head[8]; f32 length; };
struct Group { Layout *layout; s32 tracks, slots, field0C, field10, field14, field18; };
struct Loader { u8 empty; };
struct Table;
struct Camera;
struct Actors;
struct Input { s32 unk00, buttons; f32 x, y, z, axis; };
struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32 value) const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Path { Vec4 start, end; s32 first, last; };

extern "C" {
extern Loader *boss_cutinLoader;
extern Camera *D_006A5AA0;
extern Actors *D_006A5AA4;
extern Input pads_states;
extern char menuKeys[];
extern u8 D_006326B0;
extern const char D_006C90A8[], D_006C90C0[], D_006C90C8[], D_006C90F8[];
extern f32 D_007303E4, D_007303E8, D_007303EC, D_007303F0;
extern Vec4 D_00730400, D_00730410;
extern f32 D_00730420;
extern Path D_00730430;
extern Vec4 D_00730440;
extern s32 D_00730470;
extern s8 D_00730608;
extern s32 D_00730610, D_00730614, D_00730618;
extern Vec4 D_00730620;
extern f32 D_00730630, D_00730634;
extern Group *D_00730638;
extern f32 D_0073063C, D_00730640;

/* matching device: objects are typed here, and names are returned and passed by value; several matched definitions take
   plain words or untyped pointers, or declare fewer arguments. */
void *_Znwj(unsigned int);
void _ZdlPv(void *);
void cameraKeeper_setPosition(Camera *, u128);
u128 cameraKeeper_getPosition(Camera *);
void cameraKeeper_setTarget(Camera *, u128);
u128 cameraKeeper_getTarget(Camera *);
void cameraKeeper_setFieldOfView(Camera *, f32);
f32 cameraKeeper_getFieldOfView(Camera *);
void cameraKeeper_recordPosition(Camera *, s32, s32, u128);
void cameraKeeper_recordTarget(Camera *, s32, s32, u128);
void cameraKeeper_recordFieldOfView(Camera *, s32, s32, f32);
void castKeeper_showFrame(Actors *, s32);
void CinemaClock_draw(CinemaClock *, f32, f32, f32);
void CinemaState_setNext(CinemaState *, void (*)());
void cameraScreen_drawNothing(s32, s32);
void cameraScreen_poseCast(s32);
void cameraScreen_showCut();
void cameraScreen_close();
/* matching device: the matched definition returns a s32. */
bool screenFade_isBusy();
/* matching device: the matched definition returns an untyped pointer. */
Table *getGameValues();
Name Octaword_fromText(const char *);
s32 Variables_getNumber(Table *, Name);
/* matching device: the matched definition returns an untyped pointer. */
s32 MenuKeys_get(void *, s32);
void Layout_visitPictures(Group *);
void Layout_setFile(Group *, Layout *);
void Layout_clear(Group *);
void Layout_createSprites(Group *, s32);
void Layout_setFlags(Group *, s32);
void Layout_clearFlags(Group *, s32);
void Layout_setFrame(Group *, f32);
Layout *LayoutFinder_find(Loader *, const char *, const char *, const char *);
u128 simd_Vector_with(u128, s32, f32);
f32 sinf(f32);
f32 cosf(f32);
}

inline Lane::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: shift the lane down to the low word and read it as a scalar. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

inline void Lane::operator=(f32 value) const { vector->q = simd_Vector_with(vector->q, index, value); }

static inline Loader *loader()
{
    if (!boss_cutinLoader)
        boss_cutinLoader = (Loader *)_Znwj(sizeof(Loader));
    return boss_cutinLoader;
}

static inline Group *newGroup()
{
    Group *g = (Group *)_Znwj(sizeof(Group));
    g->layout = 0;
    g->slots = 0;
    g->tracks = 0;
    g->field0C = 0;
    g->field10 = 0;
    g->field14 = 0;
    return g;
}

static inline void load(Group *g, const char *name)
{
    Layout_setFile(g, LayoutFinder_find(loader(), name, D_006C90A8, D_006C90C0));
    Layout_createSprites(g, 16);
}

static inline void deleteGroup(Group *g)
{
    if (g) {
        Layout_clear(g);
        _ZdlPv(g);
    }
}

static inline bool skipped()
{
    if (!D_006326B0)
        return false;
    return !screenFade_isBusy();
}

/* Plays back the camera path of a recording, lets the player turn and zoom the camera, and records the result. */
extern "C" void cameraScreen_record()
{
    if (!D_00730608)
        D_00730608 = 1;
    if (start(cinema())) {
        s32 last = D_00730430.last;
        /* matching device: fixed register for the first frame. */
        register s32 first asm("$14") = D_00730430.first;
        /* matching device: "last" is read before "first" is stored. */
        asm("" : "+r"(first) : "r"(last));
        D_00730610 = first;
        D_00730614 = last;
        D_00730618 = 0;
        D_00730634 = 0.0f;
        D_00730620.q = cameraKeeper_getTarget(D_006A5AA0);
        D_00730630 = cameraKeeper_getFieldOfView(D_006A5AA0);
        D_00730638 = newGroup();
        load(D_00730638, D_006C90C8);
        Layout_clearFlags(D_00730638, 12);
        Layout_visitPictures(D_00730638);
        D_0073063C = D_00730638->layout->length - 1.0f;
        D_00730640 = 0.0f;
    }
    cinema();
    if (in_phase(cinema(), 1)) {
        if (D_006326B0)
            return;
        MenuKeys_get(menuKeys, 0);
        Vec4 pos; /* the step of this frame first, then the camera position */
        Vec from = (Vec)D_00730430.start.q;
        f32 t = (f32)D_00730618 / ((f32)D_00730430.last - (f32)D_00730430.first);
        Vec to = (Vec)D_00730440.q;
        Vec delta = __builtin_mips5900_vsub(15, to, from, to);
        delta = __builtin_mips5900_vmulf(15, delta, t, delta);
        pos.q = (u128)delta;
        cameraKeeper_setPosition(D_006A5AA0, (u128)__builtin_mips5900_vadd(15, from, delta, from));
        D_00730620.q = (u128)__builtin_mips5900_vadd(15, (Vec)D_00730620.q, (Vec)pos.q, (Vec)D_00730620.q);
        set_clock(D_00730610);
        pos.q = cameraKeeper_getPosition(D_006A5AA0);
        Input *input = &pads_states;
        if (input->x != 0.0f) {
            D_007303E4 -= input->x * 0.01f;
            if (D_007303E4 <= -3.1415927f)
                D_007303E4 += 6.2831855f;
            if (D_007303E4 >= 3.1415927f)
                D_007303E4 -= 6.2831855f;
        }
        f32 x = -sinf(D_007303E4) * 10.0f;
        f32 z = -cosf(D_007303E4) * 10.0f;
        D_00730620[0] = pos[0] + x;
        D_00730620[2] = pos[2] + z;
        if (input->y != 0.0f) {
            Table *table = getGameValues();
            f32 rate = 0.1f;
            u8 differs = Variables_getNumber(table, Octaword_fromText(D_006C90F8));
            differs ^= 1;
            if (differs)
                rate = -0.1f;
            D_007303EC += input->y * rate;
            if (D_007303EC >= 22.0f)
                D_007303EC = 22.0f;
            else if (D_007303EC <= -22.0f)
                D_007303EC = -22.0f;
        }
        D_00730620[1] = pos[1] - D_007303EC;
        /* matching device: read the object pointer before the other arguments, as a member call does. */
        Camera *camera = D_006A5AA0;
        cameraKeeper_setTarget(camera, D_00730620.q);
        f32 zoom = cameraKeeper_getFieldOfView(D_006A5AA0);
        if (input->axis != 0.0f) {
            zoom += input->axis * 0.4f;
            zoom = zoom >? 20.0f;
            zoom = zoom <? 60.0f;
        }
        if ((s32)(D_00730630 * 100.0f) != (s32)(zoom * 100.0f)) {
            if (D_00730634 >= 0.39999998f)
                D_00730634 = 0.44f;
            else
                D_00730634 += 0.04f;
        } else {
            if (D_00730634 <= 0.016f)
                D_00730634 = 0.0f;
            else
                D_00730634 -= 0.016f;
        }
        D_00730630 = zoom;
        cameraKeeper_setFieldOfView(D_006A5AA0, zoom);
        cameraKeeper_recordPosition(D_006A5AA0, D_00730470, D_00730610, cameraKeeper_getPosition(D_006A5AA0));
        cameraKeeper_recordTarget(D_006A5AA0, D_00730470, D_00730610, cameraKeeper_getTarget(D_006A5AA0));
        cameraKeeper_recordFieldOfView(D_006A5AA0, D_00730470, D_00730610, cameraKeeper_getFieldOfView(D_006A5AA0));
        castKeeper_showFrame(D_006A5AA4, D_00730610);
    }
    if (in_phase(cinema(), 2)) {
        CinemaClock_draw(D_006A59F8, 0.0f, 0.0f, 1.0f);
        cameraScreen_drawNothing(0, 0);
        f32 t = cameraKeeper_getFieldOfView(D_006A5AA0);
        t -= 20.0f;
        t *= 0.0249999985f; /* 1 / 40, rounded down */
        /* matching device: keeps a saved register in use here, which moves the state address to the next one. */
        register s32 busy asm("$17");
        asm("" : "=r"(busy));
        asm("" : "+f"(t) : "r"(busy));
        f32 level = 1.0f - t;
        Layout_setFlags(D_00730638, 8);
        Layout_setFrame(D_00730638, level);
        /* matching device: keeps t in its own register up to here. */
        asm("" : : "f"(t));
    }
    if (in_phase(cinema(), 3)) {
        cameraScreen_poseCast(D_00730610);
        if (skipped()) {
            Layout_clear(D_00730638);
            deleteGroup(D_00730638);
            CinemaState_setNext(cinema(), cameraScreen_close);
        }
        if (D_00730614 <= D_00730610) {
            D_007303E8 = D_007303E4;
            D_007303F0 = D_007303EC;
            D_00730400.q = cameraKeeper_getPosition(D_006A5AA0);
            D_00730410.q = cameraKeeper_getTarget(D_006A5AA0);
            D_00730420 = cameraKeeper_getFieldOfView(D_006A5AA0);
            Layout_clear(D_00730638);
            deleteGroup(D_00730638);
            CinemaState_setNext(cinema(), cameraScreen_showCut);
        }
        if (!D_006326B0) {
            D_00730610++;
            D_00730618++;
        }
    }
}
