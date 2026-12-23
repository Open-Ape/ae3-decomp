#include "m2c_ee_packed.h"

namespace CinemaSave {

/* As in cinema_state.h, but start() and in_phase() return a bool: with u8 the function is 4 bytes too short. */
struct CinemaState { int unknown; u8 pending; int phase; int tail[2]; };
extern "C" {
/* Weak linkage preserves the conditional loads in the branch delay slots. */
extern CinemaState *D_006A5A98 __attribute__((weak));
void func_00132930(CinemaState *);
typedef struct MenuManager MenuManager;
typedef struct CinemaChoice CinemaChoice;
typedef int Words __attribute__((vector_size(16)));
struct NameWords { Words lo, hi; };

/* 32-byte text key, copied as one block. */
struct CinemaName {
    s128 lo, hi;
    CinemaName() {}
    CinemaName(const CinemaName &o) {
        /* matching device: the halves are read as quadwords and stored as vectors. */
        ((NameWords *)this)->lo = (Words)o.lo;
        ((NameWords *)this)->hi = (Words)o.hi;
    }
};

extern MenuManager *D_006A5B08;
extern void func_0038ADB4(MenuManager *);
extern int func_0038AE10(MenuManager *, int, int);
extern void func_0038B5C0(MenuManager *, int, const char *, const char *, CinemaName);
extern void func_0038B954(MenuManager *, int, int);
extern void func_0038B048(MenuManager *, int);
extern void func_0038C780(CinemaChoice *);
extern void func_0038C7A0(CinemaChoice *);
extern void func_0038C7B4(CinemaChoice *, int, int, int);
extern void func_0038CB18(CinemaChoice *, s128);
extern void func_0038CB90(CinemaChoice *, int, float);
extern int func_0038CC8C(CinemaChoice *);
extern void func_0038CC98(CinemaChoice *);
extern void func_0038CCB0(CinemaChoice *);
extern void *func_00497C90(int);
extern void func_00125F60(void *, int, const char *, int, float);
extern void func_00125E90(void *, int);
extern int func_0038AA78(void *, int);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
extern void func_00362178(CinemaName);
extern void func_0013296C(CinemaState *, void (*)());
typedef struct { s128 *vec; int index; } Component;
typedef struct { u8 pad[0x24]; int index; } Selection;
typedef struct { u8 pad[0x64]; s16 id[7], other[5]; s8 code[4]; } Save;
typedef struct { u8 pad[0x58]; s32 first, second; } Item;
extern void *D_006A5BA0, *D_006A5AAC, *D_006A5AA0, *D_006A5AA4, *D_0064968C;
extern char D_00699D38[];
extern const CinemaName D_006CB010, D_006CB030, D_006CB050, D_006CB070, D_006CB090;
extern s128 D_00730DD0;
extern void *D_00730DE0;
extern f32 D_00730DE8;
extern s32 D_00730DEC, D_00730DF0, D_00730DF8[2], D_00730E00[2];
extern s32 D_00730E0C, D_00730E10, D_00730E14, D_00730E28;
extern bool D_00730E18, D_00730E24;
extern CinemaChoice *D_00730E2C;
extern s32 D_006354CC;
extern u8 D_006354D0;
void func_00115884(void *, s128);
void func_001158B8(void *, s128);
s128 func_0044BD80(s128, s32, f32);
/* matching device: arguments typed as passed by this caller; the definition uses other types. */
Selection *func_001524C0(void *, s32);
Save *func_0012FB3C(void *);
int sprintf(char *, const char *, ...);
CinemaName Octaword_fromText(const char *);
void func_0038BC98(MenuManager *, int, s128);
void func_0038BC28(MenuManager *, int, s128);
void func_0038B320(MenuManager *, int, const char *, const char *);
Item *func_0025C298(void *, int);
void func_0037093C(char *, s32, s32);
char *func_0012FE40(void *, int);
char *func_0012FEE8(void *, int);
void func_00154760(void *);
f32 func_00117B04(void *, int, int, f32);
void func_00117C20(void *, int, int);
void func_0038D9CC(void *, int);
void func_0038DBF8(void *, f32, u8);
void func_0038DAC8(void *, int, u32);
void func_0014B59C();

}

/* x, y, z, w from the low lane up. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline MenuManager *manager()
{
    if (!D_006A5B08) {
        MenuManager *p = (MenuManager *)::operator new(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}
static inline void *saves() { return D_006A5AAC; }
static inline CinemaState *cinema()
{
    if (!D_006A5A98) {
        CinemaState *p = (CinemaState *)::operator new(sizeof(CinemaState));
        func_00132930(p);
        D_006A5A98 = p;
    }
    return D_006A5A98;
}
static inline bool start(CinemaState *state)
{
    if (state->pending) {
        state->pending = 0;
        return true;
    }
    return false;
}
template <int Phase> static inline bool in_phase(CinemaState *state) { return state->phase == Phase; }

extern "C" void func_0014ACC4() {
    MenuManager *m = manager();
    if (start(cinema())) {
        CinemaChoice *item;
        Selection *sel;
        Save *save;
        Item *info;
        u8 wide;
        Component ref;
        s128 pos;
        void *owner = D_006A5AA0;
        func_00115884(owner, D_00730DD0);
        pos = D_00730DD0;
        ref.vec = &pos;
        ref.index = 2;
        pos = func_0044BD80(pos, 2, 0.0f);
        owner = D_006A5AA0;
        func_001158B8(owner, pos);
        D_00730E28 = func_0038AE10(m, 4, 16);
        func_0038B5C0(m, D_00730E28, "cinema_text", "cinema_saru_222", D_006CB010);
        func_0038B954(m, D_00730E28, 1);
        item = (CinemaChoice *)::operator new(0x30);
        func_0038C780(item);
        D_00730E2C = item;
        func_0038C7B4(item, 16, 1, 0);
        func_0038CB18(D_00730E2C, Vec4(-0.12f, 0.02f, 0, 0));
        func_0038CB90(D_00730E2C, 1, 1.0f);
        sel = func_001524C0(D_006A5BA0, 2);
        save = func_0012FB3C(saves());
        CinemaName id;
        sprintf((char *)&id, "ape_name%d", save->id[sel->index]);
        D_00730E0C = func_0038AE10(m, 5, 16);
        func_0038B5C0(m, D_00730E0C, "monkeytext", (char *)&id, Octaword_fromText("default"));
        func_0038B954(m, D_00730E0C, 1);
        func_0038BC98(m, D_00730E0C, Vec4(0.07f, 0.31f, 0, 0));
        func_0038BC28(m, D_00730E0C, Vec4(0.5f, 0.5f, 0, 0));
        info = func_0025C298(D_0064968C, save->id[sel->index]);
        char label[16];
        s32 second = info->second;
        s32 first = info->first;
        func_0037093C(label, first, second);
        D_00730E10 = func_0038AE10(m, 5, 16);
        func_0038B320(m, D_00730E10, "monkeytext", label);
        func_0038B954(m, D_00730E10, 1);
        func_0038BC98(m, D_00730E10, Vec4(0.07f, 0.48f, 0, 0));
        func_0038BC28(m, D_00730E10, Vec4(0.5f, 0.5f, 0, 0));
        D_00730E14 = func_0038AE10(m, 5, 16);
        if (func_0012FE40(saves(), save->id[sel->index]))
#ifdef VERSION_SCPS_15096
            func_0038B320(m, D_00730E14, "monkeytext", func_0012FE40(saves(), save->id[sel->index]));
#else
            func_0038B5C0(m, D_00730E14, "cinema_text", func_0012FE40(saves(), save->id[sel->index]),
                          Octaword_fromText("default"));
#endif
        else
            func_0038B5C0(m, D_00730E14, "cinema_text", func_0012FEE8(saves(), save->code[sel->index]),
                          Octaword_fromText("default"));
        func_0038B954(m, D_00730E14, 1);
#ifdef VERSION_SCPS_15096
        func_0038BC98(m, D_00730E14, Vec4(0.63f, 0.305f, 0, 0));
#else
        wide = D_006354D0;
        if (D_006354CC == 2 || wide)
            func_0038BC98(m, D_00730E14, Vec4(0.55f, 0.305f, 0, 0));
        else
            func_0038BC98(m, D_00730E14, Vec4(0.63f, 0.305f, 0, 0));
#endif
        func_0038BC28(m, D_00730E14, Vec4(0.5f, 0.5f, 0, 0));
        func_00125F60(func_00497C90(0), 2, "cinema_saru_222", 0, -1.0f);
        func_00125E90(func_00497C90(0), 1);
        D_00730E24 = false;
    }
    cinema();
    if (in_phase<1>(cinema())) {
        char *pad = D_00699D38;
        if (func_0038AA78(pad, 0) == 5) {
            func_00362178(D_006CB030);
            func_0038B048(m, D_00730E28);
            D_00730E24 = true;
            if (func_0038CC8C(D_00730E2C)) {
                Selection *sel = func_001524C0(D_006A5BA0, 2);
                Save *save = func_0012FB3C(saves());
                save->other[sel->index] = save->id[sel->index] = -1;
                func_00154760(D_006A5BA0);
                func_00117B04(D_006A5AA4, 0, 5, 1.0f);
                func_00117C20(D_006A5AA4, 0, 0);
                D_00730E18 = true;
            } else {
                D_00730E18 = false;
            }
        } else if (func_0038AA78(pad, 0) == 6) {
            func_0038CB90(D_00730E2C, 1, 0.2f);
            func_00362178(D_006CB050);
        } else if (func_0038AA78(pad, 0) == 3) {
            func_0038CB90(D_00730E2C, 0, 0.2f);
            func_00362178(D_006CB070);
        } else if (func_0038AA78(pad, 0) == 4) {
            func_0038CB90(D_00730E2C, 1, 0.2f);
            func_00362178(D_006CB090);
        }
    }
    if (in_phase<2>(cinema())) {
        func_0038CCB0(D_00730E2C);
        func_0038D9CC(D_00730DE0, 8);
        func_0038DBF8(D_00730DE0, D_00730DE8, 0);
        func_0038DAC8(D_00730DE0, D_00730DEC, 8);
        func_0038DAC8(D_00730DE0, D_00730DF0, 8);
        func_0038DAC8(D_00730DE0, D_00730DF8[0], 8);
        func_0038DAC8(D_00730DE0, D_00730DF8[1], 8);
        func_0038DAC8(D_00730DE0, D_00730E00[0], 8);
        func_0038DAC8(D_00730DE0, D_00730E00[1], 8);
        if (D_00730DE8 >= 0.91999996f)
            D_00730DE8 = 1.0f;
        else
            D_00730DE8 += 0.08f;
    }
    if (in_phase<3>(cinema())) {
        func_0038CC98(D_00730E2C);
        if (D_00730E24) {
            CinemaChoice *item = D_00730E2C;
            if (item) {
                func_0038C7A0(item);
                ::operator delete(item);
            }
            func_0013296C(cinema(), func_0014B59C);
        }
    }
}

} // namespace CinemaSave
