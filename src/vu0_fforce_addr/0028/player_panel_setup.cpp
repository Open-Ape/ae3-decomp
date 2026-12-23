/* Loads the layouts of one status panel from a package, looks up their parts, and starts the state of the panel.
   matching device: -fforce-addr keeps the stack addresses in registers, as in the other files of this folder. */
#include "common.h"
#include "name_entry_panel.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* A 2D point with zero Z and W. */
static inline v4si MakePoint(f32 x, f32 y)
{
    /* matching device: the XY pack stays in t5 while the zero pair is formed. */
    register v4si xy asm("$13");
    v4si zw;
    s32 zero = 0;
    /* matching device: pack pairs of lanes; the early clobber keeps the zero and its pair in separate registers. */
    __asm__("ppacw %0,%1,%1" : "=&r"(zw) : "r"(zero));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* The same vector without the fixed register. */
static inline v4si MakeOffset(f32 x, f32 y)
{
    v4si xy, zw;
    s32 zero = 0;
    /* matching device: the same pair of packs as above, so that the zero pair is shared. */
    __asm__("ppacw %0,%1,%1" : "=&r"(zw) : "r"(zero));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack pairs of floating lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf Add(v4si a, v4si b)
{
    v4sf sum;
    return __builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, sum);
}

/* Partial layouts inferred from the calls and the member offsets. */
struct Part {
    u8 pad[0x10];
    f32 x, y;
};
struct Layout {
    f32 *header;
    void *f4, *f8, *fC, *f10, *f14, *f18;
};
struct Loader { u8 pad; };
struct File { void *entries; };
struct Reader { void *table; u8 pad[12]; };
struct List { void *items; s32 index; };
struct Entry { const char *name; s32 other, value, size; };
struct NameWords { u128 q[2]; };
/* matching device: the text member of the union keeps the name copy in order with the loads after it. */
struct Name {
    union {
        char text[32];
        u128 q[2];
    };
    Name(const NameWords &o)
    {
        q[0] = o.q[0];
        q[1] = o.q[1];
    }
};
struct Names { const char *n[9]; };
struct Pair { s32 a, b; };
/* A state object. The three views start at the object plus the scaled current slot. */
struct Node {
    u8 pad0[0x40];
    s32 slot;
    u8 pad44[0x2EC];
};
struct SlotView {
    u8 pad0[0x44];
    s32 depth;
    u8 pad48[0x21C];
    s32 kind;
};
struct StepView {
    u8 pad0[0x64];
    s32 step;
    u8 pad68[0xFC];
    s32 time;
};
struct MethodView {
    u8 pad0[0x284];
    Pair method;
    void *owner;
};
/* One name that is recognised, or the entry for any other name when it has no code. */
struct Icon {
    const char *key;
    const char *code;
    u8 accepted;
    const char *texture;
    const char *name;
};

extern "C" {
/* matching device: declared throw(), as every call here, so that no cleanup code is added. */
void *_Znwj(u32) throw();
s32 strcmp(const char *, const char *) throw();
void func_0024DA28(File *) throw();
void func_0024DAC0(File *) throw();
s32 func_0024DC84(File *, const char *) throw();
void **func_00252E1C() throw();
/* matching device: the result is unused and declared void here; the definition returns s32. */
void func_00252BC4(void **, File *, const char *, const char *) throw();
void func_0025AD04(Node *) throw();
/* matching device: the name is passed as a pointer; the definition takes a word. */
void func_0025B1BC(Node *, const char *) throw();
void func_0025B9F4(void *, Node *, s32) throw();
void func_0026DD4C(Reader *, s32) throw();
void func_0026DDC8(Reader *) throw();
void func_0026DF38(Reader *, const char *, List *) throw();
void func_0026D030(List *) throw();
void func_0026D0D0(List *) throw();
s32 func_0026D120(List *) throw();
/* matching device: the result is a pointer to an entry; the definition returns a word. */
Entry *func_0026D214(List *, s32) throw();
s32 func_0028843C(s32) throw();
/* matching device: the result is unused and declared void here; the definition returns bool. */
void func_00288498(s32, s32, s32) throw();
s32 func_0038FCC4(Loader *, const char *, const char *, const char *) throw();
void func_0038D2DC(Layout *, s32) throw();
void func_0038D610(Layout *, s32) throw();
void func_0038DA5C(Layout *, s32) throw();
s32 func_0038E4BC(Layout *, const char *) throw();
Part *func_0038EBA0(Layout *, s32) throw();
void func_0038F10C(Layout *, f32) throw();
s32 func_0037052C(s32) throw();
s32 func_003704E8(s32) throw();
/* matching device: the object is passed as a word; the definition takes a pointer. */
void func_001F0268(s32) throw();
void func_001E3F70(s32) throw();
s32 func_001E8BE8(const char *, const char *, const Name &) throw();
/* matching device: the name is passed as a pointer; the definition takes a word. */
s32 func_001E8D68(const char *, const char *) throw();
void func_001E7510(s32, v4sf) throw();
void func_001E744C(s32, s32) throw();
void func_001E7484(s32, s32) throw();
extern s32 D_006354CC;
extern u8 D_006354D0;
extern Loader *D_006A3320;
extern const Names D_006EEF48;
extern const NameWords D_006EEF70;
extern const Pair D_006EEF90;
extern const char D_006EEA18[], D_006EEF98[], D_006EEFA0[], D_006EEFA8[], D_006EEFB0[], D_006EEFC0[], D_006EEFD0[];
extern const char D_006EEFE0[], D_006EEFF0[], D_006EF008[], D_006EF020[], D_006EF038[], D_006EF048[], D_006EF058[];
extern const char D_006EF068[], D_006EF070[], D_006EF078[], D_006EF080[], D_006EF088[], D_006EF090[], D_006EF098[];
extern const char D_006EF0A0[], D_006EF0A8[], D_006EF0B0[], D_006EF0B8[], D_006EF0C0[], D_006EF0C8[], D_006EF0D8[];
extern const char D_006EF0E8[], D_006EF0F8[], D_006EF108[], D_006EF120[], D_006EF128[], D_006EF130[], D_006EF148[];
extern const char D_006EF150[], D_006EF158[], D_006EF168[], D_006EF178[], D_006EF188[], D_006EF198[], D_006EF1A8[];
}

struct Archive {
    File f;
    Archive() { func_0024DA28(&f); }
    ~Archive() { func_0024DAC0(&f); }
};
struct Parser {
    Reader r;
    Parser(s32 data) { func_0026DD4C(&r, data); }
    ~Parser() { func_0026DDC8(&r); }
};
struct Entries {
    List l;
    Entries(Reader *r, const char *name)
    {
        func_0026D030(&l);
        l.index = 0;
        func_0026DF38(r, name, &l);
    }
    ~Entries() { func_0026D0D0(&l); }
    bool done() { return l.index >= func_0026D120(&l); }
    void next() { ++l.index; }
    Entry *get() { return func_0026D214(&l, l.index); }
};

static inline Layout *CreateLayout()
{
    Layout *layout = (Layout *)_Znwj(sizeof(Layout));
    layout->header = 0;
    layout->f8 = 0;
    layout->f4 = 0;
    layout->fC = 0;
    layout->f10 = 0;
    layout->f14 = 0;
    return layout;
}

static inline Loader *GetLoader()
{
    if (!D_006A3320)
        D_006A3320 = (Loader *)_Znwj(sizeof(Loader));
    return D_006A3320;
}

static inline Node *CreateNode(void *owner, const char *name, Pair method, s32 flags)
{
    Node *p = (Node *)_Znwj(0x330);
    func_0025AD04(p);
    if (p != 0) {
        Pair copy = method;
        s32 slot = p->slot;
        SlotView *view = (SlotView *)(slot * 4 + (u32)p);
        MethodView *entry = (MethodView *)((u8 *)p + slot * 16);
        view->kind = 2;
        entry->owner = owner;
        StepView *steps = (StepView *)((slot * 8 + view->depth) * 4 + (u32)p);
        steps->step = 0;
        steps->time = 0;
        entry->method.a = copy.a;
        entry->method.b = copy.b;
        func_0025B1BC(p, name);
        func_0025B9F4(owner, p, flags);
    }
    return p;
}

static inline bool IsMode(s32 mode) { return D_006354CC == mode; }

extern "C" void func_0028B560(Panel *self, s32 side, s32 bank, const char *package, const char *file, Icon *icon)
{
    self->side = side;
#ifndef VERSION_SCPS_15096
    self->offset = 0.0f;
    self->mode = 2;
    self->pitch = 16.0f;
    self->lineLength = 10;
    if (D_006354D0) {
        if (side == 0) {
            self->mode = 1;
            self->lineLength = 12;
            self->offset = 4.0f;
            self->letterSize = MakeVec4(0.85f, 0.9f, 1.0f, 1.0f);
        } else {
            self->mode = 1;
            self->lineLength = 20;
            self->offset = 4.0f;
            self->letterSize = MakeVec4(0.5f, 0.9f, 1.0f, 1.0f);
        }
    } else if (D_006354CC == 2 ? 1 : D_006354CC == 3) {
        if (side == 0) {
            self->mode = 2;
            self->lineLength = 12;
            self->offset = 4.0f;
            self->letterSize = MakeVec4(0.85f, 0.9f, 1.0f, 1.0f);
        } else {
            self->mode = 2;
            self->lineLength = 20;
            self->offset = 4.0f;
            self->letterSize = MakeVec4(0.5f, 0.9f, 1.0f, 1.0f);
        }
    } else if (D_006354CC == 14) {
        self->mode = 2;
        self->lineLength = 10;
        self->offset = 13.0f;
        self->letterSize = MakeVec4(1.0f, 0.9f, 1.0f, 1.0f);
    } else {
        self->mode = 0;
        self->lineLength = 10;
        self->offset = 0.0f;
        self->letterSize = MakeVec4(1.0f, 0.9f, 1.0f, 1.0f);
    }
#endif
    for (s32 i = 0; i < 2; ++i) {
        s32 id = bank + i;
        if (!func_0028843C(id)) {
            func_00288498(id, 0x20, 0);
            self->loaded[i] = id;
        }
        self->banks[i] = id;
    }
    void **mgr = func_00252E1C();
    Archive archive;
    func_00252BC4(mgr, &archive.f, package, D_006EEF98);
    Parser reader(func_0024DC84(&archive.f, file));
    {
        Entries list(&reader.r, D_006EEFA0);
        for (; !list.done(); list.next()) {
            if (!strcmp(list.get()->name, D_006EEFE0)) {
                Layout *layout = CreateLayout();
                self->layouts[BASE_LAYOUT] = layout;
                func_0038D2DC(layout, list.get()->value);
                func_0038D610(layout, bank);
                func_0038DA5C(self->layouts[BASE_LAYOUT], 4);
                self->modeParts[0] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EEFF0);
                self->modeParts[1] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF008);
                self->modeParts[2] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF020);
                self->modeParts[3] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF038);
                self->modeParts[4] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF048);
                self->modeParts[5] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF058);
                self->keyParts[0] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF068);
                self->keyParts[1] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF070);
                self->keyParts[2] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF078);
                self->keyParts[3] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF080);
                self->keyParts[4] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF088);
                self->keyParts[5] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF090);
                self->keyParts[6] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF098);
                self->keyParts[7] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF0A0);
                self->keyParts[8] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF0A8);
                self->keyParts[9] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF0B0);
                self->keyParts[10] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF0B8);
                self->keyParts[11] = func_0038E4BC(self->layouts[BASE_LAYOUT], D_006EF0C0);
            } else if (!strcmp(list.get()->name, D_006EF0C8)) {
                Layout *layout = CreateLayout();
                self->layouts[BAR_LAYOUT] = layout;
                func_0038D2DC(layout, list.get()->value);
                func_0038D610(layout, bank + 1);
                func_0038DA5C(self->layouts[BAR_LAYOUT], 4);
            } else if (!strcmp(list.get()->name, D_006EF0D8)) {
                Layout *layout = CreateLayout();
                self->layouts[DIGITS_LAYOUT] = layout;
                func_0038D2DC(layout, list.get()->value);
                func_0038D610(layout, bank + 1);
                func_0038DA5C(self->layouts[DIGITS_LAYOUT], 4);
                Names names = D_006EEF48;
                for (s32 i = 0; i < 9; ++i)
                    self->digitParts[i] = func_0038E4BC(self->layouts[DIGITS_LAYOUT], names.n[i]);
            } else if (side == 0 && !strcmp(list.get()->name, D_006EF0E8)) {
                Layout *layout = CreateLayout();
                self->layouts[GAUGE_LAYOUT] = layout;
                func_0038D2DC(layout, list.get()->value);
                func_0038D610(layout, bank + 1);
                self->m318 = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF0F8);
                self->leftParts[0] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF108);
                self->leftParts[1] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF120);
                self->leftParts[2] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF128);
                self->m340 = 0.0f;
                self->m344 = self->layouts[GAUGE_LAYOUT]->header[2];
                self->rightParts[0] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF130);
                self->rightParts[1] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF148);
                self->rightParts[2] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF150);
                self->m348 = 0.0f;
                self->m34C = self->layouts[GAUGE_LAYOUT]->header[2];
                func_0038DA5C(self->layouts[GAUGE_LAYOUT], 4);
            } else if (side == 1 && !strcmp(list.get()->name, D_006EF158)) {
                Layout *layout = CreateLayout();
                self->layouts[GAUGE_LAYOUT] = layout;
                func_0038D2DC(layout, list.get()->value);
                func_0038D610(layout, bank + 1);
                self->m318 = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF168);
                self->leftParts[0] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF178);
                self->leftParts[1] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF120);
                self->leftParts[2] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF128);
                self->m340 = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                self->m344 = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                self->rightParts[0] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF188);
                self->rightParts[1] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF148);
                self->rightParts[2] = func_0038E4BC(self->layouts[GAUGE_LAYOUT], D_006EF150);
                self->m348 = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                self->m34C = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                func_0038DA5C(self->layouts[GAUGE_LAYOUT], 4);
            } else if (!strcmp(list.get()->name, D_006EF198)) {
                Layout *layout = CreateLayout();
                self->layouts[MARK_LAYOUT] = layout;
                func_0038D2DC(layout, list.get()->value);
                func_0038D610(layout, bank);
                func_0038DA5C(self->layouts[MARK_LAYOUT], 4);
                self->markPart = func_0038E4BC(self->layouts[MARK_LAYOUT], D_006EF1A8);
            }
        }
    }
    Layout *layout = CreateLayout();
    self->fade = layout;
    func_0038D2DC(layout, func_0038FCC4(GetLoader(), D_006EEFC0, D_006EEFA8, D_006EEFB0));
    func_0038D610(layout, bank);
    func_0038DA5C(self->fade, 4);
    func_0038F10C(self->fade, 10.0f);
    self->fadeTime = 0.0f;
    self->fadeEnd = self->fade->header[2] - 1.0f;
    self->icon = icon;
    if (icon && !icon->code && icon->name) {
        if (func_0037052C(self->sprite) & 0xFF)
            func_001F0268(func_003704E8(self->sprite));
        Icon *shown = self->icon;
        if (shown->texture) {
            self->sprite = func_001E8BE8(shown->texture, shown->name, D_006EEF70);
            func_001E3F70(func_003704E8(self->sprite));
        } else {
            self->sprite = func_001E8D68(D_006EEA18, shown->name);
        }
        Part *part = func_0038EBA0(self->layouts[DIGITS_LAYOUT], self->digitParts[0]);
        func_001E7510(func_003704E8(self->sprite),
                      Add(MakePoint(part->x, part->y), MakeOffset(0.03125f, 0.0513392799f)));
        func_001E744C(func_003704E8(self->sprite), 1);
        func_001E7484(func_003704E8(self->sprite), 1);
    }
    CreateNode(self, D_006EEFD0, D_006EEF90, 16);
}
