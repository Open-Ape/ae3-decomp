#include "m2c_ee_packed.h"

/* Layout inferred from the selection, scroll and model setup paths. */
struct Name { s128 lo, hi; };
struct Record { s32 id, value; };
struct List { Record *items; s32 count; };
struct Model {
    u8 pad[0x80];
    s128 scale;
    u8 pad90[0x1C];
    bool active;
    u8 padAD[0x70];
    bool flag11D;
    u8 pad11E[3];
    bool flag121;
    u8 pad122[0x54];
    bool flag176;
};
struct Panel {
    u8 pad[0x6C];
    s32 first;
    u8 pad70[0x14];
    s32 second;
    u8 pad88[0x2A];
    bool mode;
    s32 id;
    void *source, *data;
    u8 padC0[8];
    s32 count; s32 current;

    bool busy() { return first >= 0 || second >= 0; }
};
struct Preview {
    s128 a, b;
    f32 height;
    u8 pad24[0x24];
    bool active;
    u32 flags;
};
struct State {
    u8 pad[0x68];
    Panel *panel;
    Preview *preview;
    List *list;
    s32 selected;
    u8 loader[0xCC];
    s32 current, top;
    u8 pad14C[0x3C];
    s32 id, handle;
    Model *extra;
    u8 pad194[9];
    bool showAll, skip, mode;
};
struct Camera {
    void *vt;
    u8 pad4[0x10];
    f32 height;
    u8 pad18[8];
    s128 a, b;
    u8 pad40[0x60];
};
struct Work {
    Name name, extra, other, main;
    Camera camera;
};
struct Config { u8 pad[0xCC]; bool enabled[]; };
extern "C" {
extern Config D_00649910;
extern u8 D_00699D38[], D_006B01B8[], D_0073FE20[];
extern Name D_006F2AD0, D_006F2AF0, D_006F2B10, D_006F2B30, D_006F2B50;
extern char D_006F2B70[];
void func_002B5508(State *);
#ifdef VERSION_SCPS_15096
void func_00275C90(Model *);
void func_0025DF0C(void *, s32);
void func_0025D738(void *, s32);
#endif
bool func_0025D878(void *, s32, s32);
s32 func_0038AA78(void *, s32);
s32 func_0025D6A4(void *, s32);
void func_00362178(const Name &);
void *func_0025C298(void *, s32);
void func_005339F0(Panel *);
void func_005349B0(State *);
Model *func_0025DEE4(void *, s32);
void Octaword_fromText(Name *, const char *);
Model *func_0025DC98(void *, s32, const Name &);
void func_0025D910(Name *, void *, s32, s32);
s32 func_00276B68(Model *, const Name &, u8, u32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
s32 func_00277138(Model *, const Name &, const Name &);
f32 func_00271EAC();
void func_002773BC(Model *);
void func_00276274(Model *, s128, f32);
Model *func_0025DEA4(void *, s32, void *);
void func_00509948(Camera *);
s32 func_0025E048(void *, s32);
s32 func_0025E0F0(void *, s32);
void func_0036C3B4(Camera *, s32, s32, s32);
void func_0029C7D4(Camera *, Model *, s32);
void *func_0025DFA0(void *, s32);
void func_005358BC(Panel *, void *);
void func_0036C308(Camera *);
void func_002782E0(Model *);
void func_00278550(Model *);
void func_005347D8(State *);
}

/* matching device: pack the low pair first so the scale can share one float register. */
static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline bool enabled(s32 id)
{
    return D_00649910.enabled[id];
}

extern "C" void func_00534188(State *s)
{
    Work w;
    func_002B5508(s);
    if (!s->list)
        return;
    s32 count = s->list->count;
    if (!count)
        return;

    void *input = D_00699D38;
    s32 previous = s->current;
    bool loading = false;
    if (s->handle >= 0)
        loading = !func_0025D878(s->loader, s->handle, 0);
    /* matching device: widen the combined flag from t4 before both input tests. */
    register bool active asm("t4") = loading || s->panel->busy();
    s32 busy = active;
    if (!busy && func_0038AA78(input, 4) == 1) {
        if (s->skip) {
            for (s32 i = s->current - 1; i >= 0; i--) {
                if (enabled(s->list->items[i].id)) {
                    s->current = i;
                    break;
                }
            }
        } else {
            s->current--;
        }
    }
    if (!busy && func_0038AA78(input, 4) == 2) {
        if (s->skip) {
            for (s32 i = s->current + 1; i < count; i++) {
                if (enabled(s->list->items[i].id)) {
                    s->current = i;
                    break;
                }
            }
        } else {
            s->current++;
        }
    }
    if (s->current < 0)
        s->current = 0;
    if (s->current >= count)
        s->current = count - 1;

    if (s->id < 0) {
        s->id = s->list->items[s->current].id;
        s->handle = func_0025D6A4(s->loader, s->id);
    } else {
        s32 id = s->list->items[s->current].id;
        if (func_0025D878(s->loader, s->handle, 0)) {
            if (s->id == id) {
                Model *model = func_0025DEE4(s->loader, s->handle);
                if (!model) {
                    if (!s->extra) {
                        Octaword_fromText(&w.name, D_006F2B70);
                        Model *extra = func_0025DC98(s->loader, s->handle, w.name);
                        s->extra = extra;
                        extra->flag176 = false;
                        func_0025D910(&w.extra, s->loader, s->handle, 1);
                        if (func_00276B68(extra, w.extra, 0, 0, 0.0f))
                            func_002767F4(extra);
                        func_002773D4(extra, 0, 0);
                        s->extra->flag11D = false;
                        w.name = D_006F2AD0;
                        /* matching device: order the two name copies before playback. */
                        __builtin_memcpy(&w.other, &D_006F2AF0, sizeof(Name));
                        func_00277138(s->extra, w.other, w.name);
                        Model *target = s->extra;
                        f32 scale = func_00271EAC();
                        target->scale = vec(scale, scale, scale, 0.0f);
                        func_002773BC(s->extra);
                        s->extra->active = false;
                        if (!s->showAll && !enabled(id))
                            func_00276274(s->extra, vec(0, 0, 0, 1), 1.0f);
                    }
                    model = func_0025DEA4(s->loader, s->handle, D_0073FE20);
                    model->flag176 = false;
                    func_0025D910(&w.main, s->loader, s->handle, 0);
                    if (func_00276B68(model, w.main, 0, 0, 0.0f))
                        func_002767F4(model);
                    func_002773D4(model, 0, 0);
                    model->flag121 = false;
                    model->flag11D = false;
                    /* matching device: preserve the reverse order of the name arguments. */
                    __builtin_memcpy(&w.other, &D_006F2B10, sizeof(Name));
                    w.name = D_006F2B30;
                    func_00277138(model, w.name, w.other);
                    f32 scale = func_00271EAC();
                    model->scale = vec(scale, scale, scale, 0.0f);
                    func_002773BC(model);
                    model->active = false;
                    func_00509948(&w.camera);
                    s32 a = func_0025E048(s->loader, 0);
                    s32 b = func_0025E0F0(s->loader, 0);
                    func_0036C3B4(&w.camera, a, b, 1);
                    func_0029C7D4(&w.camera, model, 0);
                    Preview *p = s->preview;
                    s128 b1 = w.camera.b;
                    p->a = w.camera.a;
                    p->b = b1;
                    p->height = w.camera.height;
                    void *data = func_0025DFA0(s->loader, 0);
                    if (data)
                        func_005358BC(s->panel, data);
                    w.camera.vt = D_006B01B8;
                    func_0036C308(&w.camera);
                }
                func_002782E0(model);
                func_00278550(model);
                if (s->extra) {
                    func_002782E0(s->extra);
                    func_00278550(s->extra);
                }
            } else {
#ifdef VERSION_SCPS_15096
                if (func_0025DEE4(s->loader, s->handle)) {
                    Model *extra = s->extra;
                    if (extra) {
                        func_00275C90(extra);
                        ::operator delete(extra);
                    }
                    s->extra = 0;
                    func_0025DF0C(s->loader, s->handle);
                }
                func_0025D738(s->loader, s->handle);
                s->id = id;
#else
                func_005347D8(s);
                s->id = id;
#endif
                s->handle = func_0025D6A4(s->loader, id);
            }
        }
    }

    if (previous != s->current) {
        w.other = D_006F2B50;
        func_00362178(w.other);
        s->selected = s->list->items[s->current].id;
        Panel *panel = s->panel;
        panel->id = s->selected;
        panel->data = func_0025C298(panel->source, panel->id);
        func_005339F0(panel);
        s32 n = s->list->count;
        Panel *updated = s->panel;
        s32 i = s->current;
        updated->count = n;
        updated->current = i;
        updated->mode = s->mode;
        s->preview->flags = 0x80000000;
        s->preview->active = false;
    }
    s32 oldTop = s->top;
    if (s->current < s->top)
        s->top = s->current;
    if (s->current - 7 >= s->top)
        s->top = s->current - 6;
    if (oldTop != s->top)
        func_005349B0(s);
}
