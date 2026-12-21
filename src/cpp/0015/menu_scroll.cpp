#include "m2c_ee_packed.h"

namespace {
/* Types inferred from the menu entry stride and the state lookups. */
struct Object { int v[7]; };
struct Entry { char name[64]; Object *obj; float pos; int size, id; float alpha; };
struct State { int group; char name[32]; int selected; float x; u8 forward; u8 pad[3]; };
struct Menu { u8 pad[0x17c]; u8 active; };

extern "C" {
extern void *D_006A5B08;
extern State D_00633C18[];
extern float D_00633EA0[], D_00633EC0[];
extern Entry D_00634918[], D_00634970[], D_00633FE0[], D_00634130[];
extern int D_00731224, D_00731228, D_0073122C, D_00731230;
int func_001531D4(Menu *, int);
State *func_001524C0(Menu *, int);
void *_Znwj(unsigned);
void func_0038ADB4(void *);
void func_0038BC98(void *, int, s128);
float func_0038BB7C(void *, int, float);
void func_0038BA34(void *, int, s128);
void func_0038D9CC(Object *, int);
void func_0038EBB8(Object *, float, float);
void func_0038DBF8(Object *, float, u8);
}

static inline void *manager()
{
    if (!D_006A5B08) {
        void *p = _Znwj(4096);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}

static inline void fadeOut(Entry *e)
{
    if (e->alpha <= .16f)
        e->alpha = 0;
    else
        e->alpha -= .16f;
}

static inline void fadeIn(Entry *e)
{
    if (e->alpha >= .84f)
        e->alpha = 1;
    else
        e->alpha += .16f;
}

}

/* Both groups highlight the entries in D_00634130 using D_00731224. */
/* matching device: Expand both loops with named arrays to preserve each base register. */
#define DEFINE_SCROLL(fn, Group, Rows, Options, rows, options, selectedOption, direction) \
extern "C" void fn(Menu *menu, float scale) \
{ \
    int index = func_001531D4(menu, Group); \
    State *state = func_001524C0(menu, Group); \
    void *mgr = manager(); \
    for (int i = 0; i < Rows; ++i) { \
        Entry *e = &rows[i]; \
        func_0038BC98(mgr, e->id, m2c_ee_vec4_bits(D_00633C18[index].x + .05f, e->pos + .5f - .02f, 1, 1)); \
        if (i == state->selected && !menu->active) \
            fadeIn(e); \
        else \
            fadeOut(&rows[i]); \
        func_0038BB7C(mgr, rows[i].id, rows[i].alpha * scale); \
    } \
 \
    for (int i = 0; i < Rows; ++i) { \
        int n = i - state->selected + 3; \
        if (n <= 0) n = 0; \
        else if (n >= 7) n = 7; \
        if (state->forward) \
            rows[i].pos += (D_00633EA0[n] - rows[i].pos) * .16f; \
        else \
            rows[i].pos -= (rows[i].pos - D_00633EA0[n]) * .16f; \
        Entry *e = &rows[i]; \
        func_0038D9CC(e->obj, 12); \
        func_0038EBB8(e->obj, D_00633C18[index].x - .51f, e->pos); \
        func_0038DBF8(e->obj, scale, 0); \
    } \
 \
    int i; \
    if (menu->active) { \
        for (i = 0; i < Options; ++i) { \
            int n = i - selectedOption + 3; \
            if (n <= 0) n = 0; \
            else if (n >= 6) n = 6; \
            if (direction) \
                options[i].pos += (D_00633EC0[n] - options[i].pos) * .16f; \
            else \
                options[i].pos -= (options[i].pos - D_00633EC0[n]) * .16f; \
            Entry *e = &options[i]; \
            func_0038BC98(mgr, e->id, m2c_ee_vec4_bits(.3f, e->pos, 0, 1)); \
            fadeIn(e); \
            func_0038BB7C(mgr, options[i].id, options[i].alpha * scale); \
            if (i == D_00731224) { \
                /* matching device: Pack XY first. Group 2 schedules the last pack as an inline instruction. */ \
                s128 xy = m2c_ee_ppacw_bits(1.f, 1.f); \
                s128 zw = m2c_ee_ppacw_bits(1.f, 0.f); \
                if (Group == 2) \
                    func_0038BA34(mgr, D_00634130[i].id, m2c_ee_ppacw_bits(zw, xy)); \
                else \
                    func_0038BA34(mgr, D_00634130[i].id, m2c_ee_ppacw(zw, xy)); \
            } else { \
                func_0038BA34(mgr, D_00634130[i].id, m2c_ee_vec4_bits(1, 1, 1, 1)); \
            } \
        } \
    } else { \
        for (i = 0; i < Options; ++i) { \
            fadeOut(&options[i]); \
            func_0038BB7C(mgr, options[i].id, options[i].alpha * scale); \
        } \
    } \
}

DEFINE_SCROLL(func_0015623C, 4, 1, 1, D_00634918, D_00634970, D_0073122C, D_00731230)
DEFINE_SCROLL(func_001549D0, 2, 4, 3, D_00633FE0, D_00634130, D_00731224, D_00731228)
