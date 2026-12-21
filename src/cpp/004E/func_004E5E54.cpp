#include "common.h"

/* Layouts inferred from the stage lookups and panel allocations. */
struct Name { s128 lo, hi; };
struct Stage { Name name; u8 pad20[12]; s32 count, times[3]; };
struct Entry { u8 pad[0x68]; Stage *stage; };
struct Screen {
    u8 pad[16];
    Name name;
    enum Mode { Normal = 0, Timed = 3, Other = 4 };
    Mode mode;
    s32 pad34, list, items[3];
};
struct Layout { s32 pad[2]; f32 width; };
struct Group { Layout *layout; s32 fields[6]; };
struct Panel { Group *group; s32 pad4; f32 last, frame; };
struct Banner : Panel { bool active, done; f32 speed; };

extern "C" {
extern void *D_00647BA0, *D_00647BA4, *D_00647BA8, *D_00647BAC, *D_00647BB0;
extern void *D_00647BB4, *D_00647BB8, *D_00647BBC;
extern Banner *D_00647BC0, *D_00647BC4;
extern Panel *D_00647BC8;
extern void *D_006A3320, *D_00649670;
extern char D_00647B98[];
extern Name D_006E42A0, D_006E42C0, D_006E42E0, D_006E4300, D_006E4320;
extern Name D_006E4340, D_006E4360, D_006E4380, D_0073B4C0;
extern char D_006E43A0[], D_006E43A8[], D_006E43B8[], D_006E43C0[], D_006E43C8[];
extern char D_006E43D8[], D_006E43F0[], D_006E4400[], D_006E4228[], D_006E4080[];
extern char D_006E4418[], D_006E4420[], D_006E4428[], D_006E4430[];
extern char D_006E4438[], D_006E4440[], D_006E4448[];
extern s32 D_0073B4B8, D_0073B4E0, D_0073B4E4, D_0073B4E8, D_0073B4EC;
extern s32 D_0073B4F0, D_0073B4F4, D_0073B4F8, D_0073B4FC, D_0073B500;
extern bool D_0073B504, D_0073B505;

void *_Znwj(u32);
void func_0036EDFC(const char *);
void *func_002716BC();
Entry *func_00290F68(const Name *);
void func_003714A0(Name *, void *, const Name *);
void func_003714F4(void *, const Name *, const Name *);
void *func_00281870();
s32 func_002818B8(void *, Name *);
void func_00255718(const char *);
s32 func_0034A7FC();
void func_00255284(void *, s32, s32);
void func_00290630(s32);
void *func_002559A0();
void func_0026706C(void *);
void func_00286EA4(s32);
s32 func_0015A708(void *, void *);
void *func_00267608();
void *func_001683DC();
void func_00288498(s32, s32, s32);
void func_0038BE4C(void *, void (*)());
void func_002202D8();
void *func_00498A38(s32);
void func_0038D268(void *, s32, s32, f32);
s32 func_002364E8(const void *);
s32 func_0025C9E0(void *, u8);
s32 func_0025C8D0(void *, u8);
s32 func_00235824(Stage *);
s32 func_002358C4(Stage *, s32);
s32 func_00236928();
s32 strcmp(const char *, const char *) throw();
s32 strncmp(const char *, const char *, u32) throw();
void func_004E6E84(void *);
void func_004E716C(void *);
void func_004E72D8(void *);
void func_004E74FC(void *);
void func_004E76CC(void *);
void func_004E78AC(void *);
void func_004E7A7C(void *);
s32 func_0038FCC4(void *, const char *, const char *, const char *);
void func_0038D2DC(Group *, s32);
void func_0038D610(Group *, s32);
void func_0038DA5C(Group *, s32);
void func_0038E0F4(Group *, s32);
void func_0038D280(Group *);
s32 func_0038E4BC(Group *, const char *);
void func_0038F6A8(Group *, s32, f32, f32, f32, f32);
s32 func_00362A4C(const char *, s32);
void func_00362C94(s32);
void func_00255A4C(Name *);
}

typedef int v4si __attribute__((vector_size(16)));

static inline s32 allEqual(v4si eq)
{
    s32 same;
    /* matching device: reduce the four comparison lanes to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(eq));
    return same;
}

static inline s32 equalHalf(s128 a, s128 b)
{
    return allEqual(__builtin_mips5900_pceqw((v4si)a, (v4si)b));
}

static inline bool equalName(const Name &a, const Name &b)
{
    return equalHalf(a.lo, b.lo) && equalHalf(a.hi, b.hi);
}

/* matching device: keep both copies of the stage prefix tests inline. */
static inline __attribute__((always_inline)) void classify(const char *stage)
{
    if (!strncmp(stage, D_006E43B8, 5))
        D_0073B500 = 1;
    else if (!strncmp(stage, D_006E4418, 5))
        D_0073B500 = 2;
    else if (!strncmp(stage, D_006E4420, 5))
        D_0073B500 = 3;
    else if (!strncmp(stage, D_006E4438, 5))
        D_0073B500 = 4;
    else if (!strncmp(stage, D_006E4440, 5))
        D_0073B500 = 5;
    else if (!strncmp(stage, D_006E4448, 5))
        D_0073B500 = 6;
    else if (!strncmp(stage, D_006E4080, 7))
        D_0073B500 = 7;
    else
        D_0073B500 = 0;
}

/* matching device: instantiate a direct constructor call for each panel. */
template <void (*init)(void *)>
static inline void *create(u32 size)
{
    void *item = _Znwj(size);
    init(item);
    return item;
}

/* matching device: specialize the panel selection at each call site. */
static inline __attribute__((always_inline)) void selectPanel(bool timed, Stage *stage, Name *progress)
{
    if (D_0073B500 == 0) {
        if (timed) {
            D_00647BAC = create<func_004E72D8>(0x44);
        } else {
            if (func_00236928()) {
                D_0073B504 = true;
            } else {
                /* matching device: use the stage address directly as the second argument. */
                register const char *input asm("a1") = (const char *)stage;
                if (!strcmp((const char *)progress, input) || !D_0073B4E8)
                    D_0073B504 = true;
                else
                    D_0073B504 = false;
            }
            if (D_0073B504)
                D_00647BAC = create<func_004E72D8>(0x44);
            else
                D_00647BB0 = create<func_004E74FC>(0x38);
        }
    } else if (D_0073B500 == 8) {
        /* matching device: separate cases 8 and 7 to avoid a range check. */
        D_00647BB4 = create<func_004E76CC>(0x44);
    } else if (D_0073B500 == 7) {
        D_00647BB4 = create<func_004E76CC>(0x44);
    } else if (D_0073B500 == 6) {
        D_00647BB8 = create<func_004E78AC>(0x38);
    } else {
        D_00647BBC = create<func_004E7A7C>(0x38);
    }
}

/* matching device: inline group creation into each of the three panel types. */
static inline __attribute__((always_inline)) void initPanel(Panel *panel, const char *name, bool timed = false)
{
    Group *group = (Group *)_Znwj(sizeof(Group));
    group->layout = 0;
    group->fields[1] = 0;
    group->fields[0] = 0;
    group->fields[2] = 0;
    group->fields[3] = 0;
    group->fields[4] = 0;
    panel->group = group;
    if (!D_006A3320)
        D_006A3320 = _Znwj(1);
    void *manager = D_006A3320;
    /* matching device: make both float constants live before the timed group lookup. */
    if (timed)
        asm("" : "+r"(manager) : "f"(1.0f), "f"(0.0f));
    func_0038D2DC(group, func_0038FCC4(manager, name, D_006E43A8, D_006E43C8));
    func_0038D610(group, 15);
    func_0038DA5C(panel->group, 12);
    func_0038E0F4(panel->group, 5);
    func_0038D280(panel->group);
    panel->last = panel->group->layout->width - 1.0f;
    /* matching device: the timed panel clears the frame with an integer store. */
    if (timed)
        __builtin_memset(&panel->frame, 0, sizeof(panel->frame));
    else
        panel->frame = 0.0f;
}

static inline bool compareAndCopy(const Name &current, Name &copy, s128 lo, s128 hi)
{
    copy.lo = lo;
    v4si eq = __builtin_mips5900_pceqw((v4si)current.lo, (v4si)lo);
    /* matching device: issue the high store after the low comparison. */
    asm("sq %1,%0" : "=m"(copy.hi) : "r"(hi), "r"(eq));
    return allEqual(eq) && equalHalf(current.hi, hi);
}

extern "C" void func_004E5E54(Screen *screen)
{
    /* matching device: derive the name pointer from the incoming argument. */
    register Screen *input asm("a0") = screen;
    Screen *self = screen;
    Name *name = &input->name;
    Name current, lookup, key, query;
    func_0036EDFC(D_006E43A0);
    /* matching device: preserve the table across the stage lookup in s1. */
    register void *table asm("s1") = func_002716BC();
    Stage *initial = func_00290F68(name)->stage;
    current = D_006E42A0;
    func_003714F4(table, &current, &initial->name);
    lookup = D_006E42C0;
    func_003714A0(&current, table, &lookup);
    s128 lo = D_006E42E0.lo, hi;
    /* matching device: load the high half while keeping the low half live. */
    asm("lq %0,16(%2)" : "=&r"(hi), "+r"(lo) : "r"(&D_006E42E0), "m"(D_006E42E0.hi));
    if (compareAndCopy(current, lookup, lo, hi)) {
        key = D_006E4300;
        current = key;
    }
    if (equalName(initial->name, current)) {
        key = D_006E4320;
        func_003714F4(table, &key, &current);
    }
    key = D_006E4340;
    func_003714F4(table, &key, &initial->name);
    key.hi = D_006E4360.hi;
    key.lo = D_006E4360.lo;
    func_002818B8(func_00281870(), &key);
    func_00255718(D_006E43A8);
    void *owner = D_00649670;
    func_00255284(owner, func_0034A7FC(), 0);
    func_00290630(0);
    func_0026706C(func_002559A0());
    func_00286EA4(0);
    func_0015A708(&self->list, &self->items[0]);
    func_0015A708(&self->list, func_00267608());
    func_0015A708(&self->list, &self->items[1]);
    func_0015A708(&self->list, func_001683DC());
    func_0015A708(&self->list, &self->items[2]);
    func_00288498(33, 16, 32);
    func_00288498(15, 16, 32);
    func_0038BE4C(D_00647B98, func_002202D8);
    D_0073B4C0 = self->name;
    D_0073B505 = false;
    func_00498A38(0);
    func_0038D268(func_00498A38(0), 0, 1, 0.4f);

    Stage *stage = func_00290F68(name)->stage;
    D_0073B4E0 = func_002364E8(stage);
    D_0073B4E4 = func_0025C9E0(stage, 0);
    D_0073B4E8 = func_0025C8D0(stage, 0);
    D_0073B4F0 = 3;
    D_0073B4EC = 0;
    D_0073B4F4 = 1500;
    D_0073B4F8 = 2;
    D_0073B4FC = self->mode;
    const char *text = (const char *)stage;
    switch (D_0073B4FC) {
    case Screen::Normal:
        classify(text);
        table = func_002716BC();
        query.hi = D_006E4380.hi;
        query.lo = D_006E4380.lo;
        func_003714A0(&lookup, table, &query);
        key = lookup;
        /* Both comparisons run for each special stage. */
        if ((!strcmp((const char *)&key, D_006E4428)) & (!strcmp(text, D_006E4428)))
            D_0073B500 = 7;
        if ((!strcmp((const char *)&key, D_006E4430)) & (!strcmp(text, D_006E4430)))
            D_0073B500 = 7;
        break;
    case Screen::Timed:
        D_0073B500 = 0;
        classify(text);
        D_0073B4EC = func_00235824(stage);
        if (D_0073B4EC == 0)
            D_0073B4F0 = 3;
        else
            D_0073B4F0 = func_002358C4(stage, D_0073B4EC);
        D_0073B4E0 = func_00290F68(name)->stage->count;
        D_0073B4F8 = (D_0073B4F0 - 1) >? 0;
        D_0073B4F4 = func_00290F68(name)->stage->times[D_0073B4F8];
        break;
    case Screen::Other:
        D_0073B500 = 0;
        break;
    }

    D_00647BA8 = _Znwj(1);
    D_00647BA0 = create<func_004E6E84>(0x80);
    D_00647BA4 = create<func_004E716C>(0x30);
    D_00647BAC = 0;
    D_00647BB0 = 0;
    D_00647BB4 = 0;
    D_00647BB8 = 0;
    D_00647BBC = 0;
    D_00647BC0 = 0;
    D_00647BC4 = 0;
    D_00647BC8 = 0;

    if (D_0073B4FC == Screen::Normal) {
        selectPanel(false, stage, &key);
        if (func_00236928()) {
            Panel *panel = (Panel *)_Znwj(sizeof(Panel));
            initPanel(panel, D_006E43D8);
            D_00647BC8 = panel;
        }
    } else if (D_0073B4FC == Screen::Timed) {
        selectPanel(true, stage, &key);
        Banner *banner = (Banner *)_Znwj(sizeof(Banner));
        initPanel(banner, D_006E43F0, true);
        s32 id = func_0038E4BC(banner->group, D_006E4228);
        func_0038F6A8(banner->group, id, 0.0f, 1.0f, 0.0f, 0.0f);
        banner->frame = 0.0f;
        banner->active = true;
        banner->done = false;
        banner->speed = 0.001f;
        D_00647BC0 = banner;
    } else if (D_0073B4FC == Screen::Other) {
        Banner *banner = (Banner *)_Znwj(sizeof(Banner));
        initPanel(banner, D_006E4400);
        banner->active = false;
        banner->speed = 1.0f;
        D_00647BC4 = banner;
    }
    D_0073B4B8 = func_00362A4C(D_006E43C0, 1);
    func_00362C94(D_0073B4B8);
    func_00255A4C(&self->name);
}
