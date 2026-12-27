/* Loads the layouts of one status panel from a package, looks up their parts, and starts the state of the panel.
   matching device: -fforce-addr keeps the stack addresses in registers, as in the other files of this folder. */
#include "common.h"
#include "name_entry_panel.h"
#include "game/screen/Task.h"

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
void FileList_construct(File *) throw();
void FileList_destruct(File *) throw();
s32 FileList_findData(File *, const char *) throw();
void **fileReader() throw();
/* matching device: the result is unused and declared void here; the definition returns s32. */
void FileReader_listDirectory(void **, File *, const char *, const char *) throw();
void Task_construct(Task *) throw();
/* matching device: the name is passed as a pointer; the definition takes a word. */
void Task_setName(Task *, const char *) throw();
void TaskList_add(void *, Task *, s32) throw();
void PackageReader_construct(Reader *, s32) throw();
void PackageReader_destruct(Reader *) throw();
void PackageReader_getSection(Reader *, const char *, List *) throw();
void PackageSection_construct(List *) throw();
void PackageSection_destruct(List *) throw();
s32 PackageSection_getCount(List *) throw();
/* matching device: the result is a pointer to an entry; the definition returns a word. */
Entry *PackageSection_getEntry(List *, s32) throw();
s32 spriteLayers_exists(s32) throw();
/* matching device: the result is unused and declared void here; the definition returns bool. */
void spriteLayers_create(s32, s32, s32) throw();
s32 LayoutFinder_find(Loader *, const char *, const char *, const char *) throw();
void Layout_setFile(Layout *, s32) throw();
void Layout_createSprites(Layout *, s32) throw();
void Layout_clearFlags(Layout *, s32) throw();
s32 Layout_findPictureOrFirst(Layout *, const char *) throw();
Part *Layout_getSprite(Layout *, s32) throw();
void Layout_setPlaceFrame(Layout *, f32) throw();
s32 SHandle_isAlive(s32) throw();
s32 SHandle_h2p(s32) throw();
/* matching device: the object is passed as a word; the definition takes a pointer. */
void CTask_kill(s32) throw();
void TextLabel_allowMoving(s32) throw();
s32 text_create(const char *, const char *, const Name &) throw();
/* matching device: the name is passed as a pointer; the definition takes a word. */
s32 text_createUtf8(const char *, const char *) throw();
void TextLabel_setScreenPlace(s32, v4sf) throw();
void TextLabel_setStays(s32, s32) throw();
void TextLabel_setInstant(s32, s32) throw();
extern s32 language_current;
extern u8 language_isEuropean;
extern Loader *boss_cutinLoader;
extern const Names D_006EEF48;
extern const NameWords D_006EEF70;
extern const Pair TextEditor_StepMethod;
extern const char D_006EEA18[], D_006EEF98[], D_006EEFA0[], D_006EEFA8[], D_006EEFB0[], D_006EEFC0[], D_006EEFD0[];
extern const char D_006EEFE0[], D_006EEFF0[], D_006EF008[], D_006EF020[], D_006EF038[], D_006EF048[], D_006EF058[];
extern const char D_006EF068[], D_006EF070[], D_006EF078[], D_006EF080[], D_006EF088[], D_006EF090[], D_006EF098[];
extern const char D_006EF0A0[], D_006EF0A8[], D_006EF0B0[], D_006EF0B8[], D_006EF0C0[], D_006EF0C8[], D_006EF0D8[];
extern const char D_006EF0E8[], D_006EF0F8[], D_006EF108[], D_006EF120[], D_006EF128[], D_006EF130[], D_006EF148[];
extern const char D_006EF150[], D_006EF158[], D_006EF168[], D_006EF178[], D_006EF188[], D_006EF198[], D_006EF1A8[];
}

struct Archive {
    File f;
    Archive() { FileList_construct(&f); }
    ~Archive() { FileList_destruct(&f); }
};
struct Parser {
    Reader r;
    Parser(s32 data) { PackageReader_construct(&r, data); }
    ~Parser() { PackageReader_destruct(&r); }
};
struct Entries {
    List l;
    Entries(Reader *r, const char *name)
    {
        PackageSection_construct(&l);
        l.index = 0;
        PackageReader_getSection(r, name, &l);
    }
    ~Entries() { PackageSection_destruct(&l); }
    bool done() { return l.index >= PackageSection_getCount(&l); }
    void next() { ++l.index; }
    Entry *get() { return PackageSection_getEntry(&l, l.index); }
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
    if (!boss_cutinLoader)
        boss_cutinLoader = (Loader *)_Znwj(sizeof(Loader));
    return boss_cutinLoader;
}

static inline Task *CreateNode(void *owner, const char *name, Pair method, s32 flags)
{
    Task *p = (Task *)_Znwj(0x330);
    Task_construct(p);
    if (p != 0) {
        Pair copy = method;
        s32 slot = p->current;
        SlotView *view = (SlotView *)(slot * 4 + (u32)p);
        MethodView *entry = (MethodView *)((u8 *)p + slot * 16);
        view->kind = 2;
        entry->owner = owner;
        StepView *steps = (StepView *)((slot * 8 + view->depth) * 4 + (u32)p);
        steps->step = 0;
        steps->time = 0;
        entry->method.a = copy.a;
        entry->method.b = copy.b;
        Task_setName(p, name);
        TaskList_add(owner, p, flags);
    }
    return p;
}

static inline bool IsMode(s32 mode) { return language_current == mode; }

extern "C" void TextEditor_open(Panel *self, s32 side, s32 bank, const char *package, const char *file, Icon *icon)
{
    self->side = side;
#ifndef VERSION_SCPS_15096
    self->offset = 0.0f;
    self->mode = 2;
    self->pitch = 16.0f;
    self->lineLength = 10;
    if (language_isEuropean) {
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
    } else if (language_current == 2 ? 1 : language_current == 3) {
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
    } else if (language_current == 14) {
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
        if (!spriteLayers_exists(id)) {
            spriteLayers_create(id, 0x20, 0);
            self->loaded[i] = id;
        }
        self->banks[i] = id;
    }
    void **mgr = fileReader();
    Archive archive;
    FileReader_listDirectory(mgr, &archive.f, package, D_006EEF98);
    Parser reader(FileList_findData(&archive.f, file));
    {
        Entries list(&reader.r, D_006EEFA0);
        for (; !list.done(); list.next()) {
            if (!strcmp(list.get()->name, D_006EEFE0)) {
                Layout *layout = CreateLayout();
                self->layouts[BASE_LAYOUT] = layout;
                Layout_setFile(layout, list.get()->value);
                Layout_createSprites(layout, bank);
                Layout_clearFlags(self->layouts[BASE_LAYOUT], 4);
                self->modeParts[0] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EEFF0);
                self->modeParts[1] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF008);
                self->modeParts[2] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF020);
                self->modeParts[3] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF038);
                self->modeParts[4] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF048);
                self->modeParts[5] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF058);
                self->keyParts[0] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF068);
                self->keyParts[1] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF070);
                self->keyParts[2] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF078);
                self->keyParts[3] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF080);
                self->keyParts[4] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF088);
                self->keyParts[5] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF090);
                self->keyParts[6] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF098);
                self->keyParts[7] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF0A0);
                self->keyParts[8] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF0A8);
                self->keyParts[9] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF0B0);
                self->keyParts[10] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF0B8);
                self->keyParts[11] = Layout_findPictureOrFirst(self->layouts[BASE_LAYOUT], D_006EF0C0);
            } else if (!strcmp(list.get()->name, D_006EF0C8)) {
                Layout *layout = CreateLayout();
                self->layouts[BAR_LAYOUT] = layout;
                Layout_setFile(layout, list.get()->value);
                Layout_createSprites(layout, bank + 1);
                Layout_clearFlags(self->layouts[BAR_LAYOUT], 4);
            } else if (!strcmp(list.get()->name, D_006EF0D8)) {
                Layout *layout = CreateLayout();
                self->layouts[DIGITS_LAYOUT] = layout;
                Layout_setFile(layout, list.get()->value);
                Layout_createSprites(layout, bank + 1);
                Layout_clearFlags(self->layouts[DIGITS_LAYOUT], 4);
                Names names = D_006EEF48;
                for (s32 i = 0; i < 9; ++i)
                    self->digitParts[i] = Layout_findPictureOrFirst(self->layouts[DIGITS_LAYOUT], names.n[i]);
            } else if (side == 0 && !strcmp(list.get()->name, D_006EF0E8)) {
                Layout *layout = CreateLayout();
                self->layouts[GAUGE_LAYOUT] = layout;
                Layout_setFile(layout, list.get()->value);
                Layout_createSprites(layout, bank + 1);
                self->m318 = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF0F8);
                self->leftParts[0] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF108);
                self->leftParts[1] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF120);
                self->leftParts[2] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF128);
                self->m340 = 0.0f;
                self->m344 = self->layouts[GAUGE_LAYOUT]->header[2];
                self->rightParts[0] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF130);
                self->rightParts[1] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF148);
                self->rightParts[2] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF150);
                self->m348 = 0.0f;
                self->m34C = self->layouts[GAUGE_LAYOUT]->header[2];
                Layout_clearFlags(self->layouts[GAUGE_LAYOUT], 4);
            } else if (side == 1 && !strcmp(list.get()->name, D_006EF158)) {
                Layout *layout = CreateLayout();
                self->layouts[GAUGE_LAYOUT] = layout;
                Layout_setFile(layout, list.get()->value);
                Layout_createSprites(layout, bank + 1);
                self->m318 = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF168);
                self->leftParts[0] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF178);
                self->leftParts[1] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF120);
                self->leftParts[2] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF128);
                self->m340 = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                self->m344 = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                self->rightParts[0] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF188);
                self->rightParts[1] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF148);
                self->rightParts[2] = Layout_findPictureOrFirst(self->layouts[GAUGE_LAYOUT], D_006EF150);
                self->m348 = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                self->m34C = self->layouts[GAUGE_LAYOUT]->header[2] - 1.0f;
                Layout_clearFlags(self->layouts[GAUGE_LAYOUT], 4);
            } else if (!strcmp(list.get()->name, D_006EF198)) {
                Layout *layout = CreateLayout();
                self->layouts[MARK_LAYOUT] = layout;
                Layout_setFile(layout, list.get()->value);
                Layout_createSprites(layout, bank);
                Layout_clearFlags(self->layouts[MARK_LAYOUT], 4);
                self->markPart = Layout_findPictureOrFirst(self->layouts[MARK_LAYOUT], D_006EF1A8);
            }
        }
    }
    Layout *layout = CreateLayout();
    self->fade = layout;
    Layout_setFile(layout, LayoutFinder_find(GetLoader(), D_006EEFC0, D_006EEFA8, D_006EEFB0));
    Layout_createSprites(layout, bank);
    Layout_clearFlags(self->fade, 4);
    Layout_setPlaceFrame(self->fade, 10.0f);
    self->fadeTime = 0.0f;
    self->fadeEnd = self->fade->header[2] - 1.0f;
    self->icon = icon;
    if (icon && !icon->code && icon->name) {
        if (SHandle_isAlive(self->sprite) & 0xFF)
            CTask_kill(SHandle_h2p(self->sprite));
        Icon *shown = self->icon;
        if (shown->texture) {
            self->sprite = text_create(shown->texture, shown->name, D_006EEF70);
            TextLabel_allowMoving(SHandle_h2p(self->sprite));
        } else {
            self->sprite = text_createUtf8(D_006EEA18, shown->name);
        }
        Part *part = Layout_getSprite(self->layouts[DIGITS_LAYOUT], self->digitParts[0]);
        TextLabel_setScreenPlace(SHandle_h2p(self->sprite),
                      Add(MakePoint(part->x, part->y), MakeOffset(0.03125f, 0.0513392799f)));
        TextLabel_setStays(SHandle_h2p(self->sprite), 1);
        TextLabel_setInstant(SHandle_h2p(self->sprite), 1);
    }
    CreateNode(self, D_006EEFD0, TextEditor_StepMethod, 16);
}
