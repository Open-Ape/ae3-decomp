#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31, with vf0 supplying zero in XYZ and one in W. */
typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v4si Words;
typedef m2c_ee_v2di Pair;
register Vec unit asm("vf0");

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Row { s128 q; };
struct Matrix {
    Row r[4];
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = m.r[3];
    }
};
struct Name { s128 lo, hi; };

/* One row of the training item table. */
struct Entry {
    s32 type;
    const char *name;
    const char *motion;
    f32 scale;
    u8 pad10[0x18];
    s32 value;
};
struct Query {
    s32 type, id;
    /* matching device: the wide result keeps the compared constant in its own register. */
    s64 kind() const { return type; }
    bool is(s32 other) const { return type == other; }
};

struct Model {
    u8 pad0[0xFC];
    void *motion;
};
struct Camera {
    u8 pad0[0x30];
    s128 position, target;
    u8 pad50[0x50];
};

/* A user interface part. The three groups are the horizontal move, the fade and the placement. */
struct Rect { f32 v[4]; };
struct Part {
    u8 pad0[0x20];
    bool centred;
    u8 pad21[3];
    u8 moving, placed;
    u8 pad26[2];
    f32 x, fromX, toX;
    u8 pad34[8];
    bool fading;
    u8 pad3D[3];
    f32 elapsed;
    f32 step, visible;
    u8 pad4C[0xC];
    f32 left;
    u8 pad5C[4];
    f32 right;
    u8 pad64[0xC];
    f32 top;
    u8 pad74[4];
    f32 bottom;
    u8 pad7C[0xC];
    Rect **image;
};
struct Page { void *parts; };
struct Item { const char *name; s32 kind; s32 image; };

struct Station;
struct Npc;
struct StationTable {
    void *unused[2];
    Npc *(*find)(Station *, s128);
};
struct Station { StationTable *table; };
struct NpcTable {
    void (*start)(Npc *, const char *);
    void (*queue)(Npc *, const char *);
    void (*idle)(Npc *);
    void (*leave)(Npc *);
};
struct Npc { NpcTable *table; };

struct Resource { u8 data[0x10]; } __attribute__((aligned(16)));
struct Items { u8 data[0x10]; } __attribute__((aligned(16)));
struct Dialog { void *data; };
struct Spin { f32 frame; s32 pad4; f32 speed; s32 playing; u8 pad10[8]; f32 angleX, angleY; };

/* Layout inferred from the state machine. */
struct Demo {
    u8 pad0[0x58];
    Page page;
    u8 pad5C[4];
    Camera *camera, *previous;
    Model *model, *propeller;
    Spin spin;
    s128 position;
    s32 comment, wait;
    u8 padA8[8];
    Query query;
    u8 padB8[0x28];
    Dialog *dialog;
    s32 state, frames;
    bool active, closing, commented;
    u8 padEF;
    s32 answer, voice;
    f32 volume;
    u8 padFC[0x14];
    u8 list[4];
};

extern "C" {
extern const s128 D_0071D1F0;
extern const char D_0071D050[], D_0071D200[], D_0071D210[], D_0071D220[], D_0071D230[], D_0071D240[], D_0071D258[],
    D_0071D260[], D_0071D270[], D_0071D278[], D_0071D280[], D_0071D288[], D_0071D290[], D_0071D298[], D_0071D2A0[],
    D_0071D2C0[], D_0071D2C8[], D_0071D2D0[], D_0071D2E8[], D_0071D300[], D_0071D310[], D_0071D328[], D_0071D340[],
    D_0071D350[];
extern const f32 D_0071D36C;
extern s32 D_00649910;
extern const char *D_00699CC0[][3];
extern u8 D_00699D38[];
extern void *D_006A3318, *D_006A331C;
void *_Znwj(u32);
void _ZdlPv(void *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strcmp(const char *, const char *);
void func_002A7B3C(Dialog *);
void func_002A7CF0(Spin *);
void func_00255B34();
void func_00288498(s32, s32, s32);
Name func_0035AB88(const char *);
void func_0020B56C(Camera *, const Name &);
void func_0020B8F0(Camera *);
Camera *func_0020BA94();
/* matching device: this call passes more arguments than the matched definition takes. */
void func_0020BC3C(Camera *, s32, f32);
void func_0020B944(Camera *);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void *func_00281870();
void *func_00281994(void *);
Model *func_0027F8CC(void *, const Name &, const Matrix &, s32);
Entry *func_00385DBC(const Query *);
Entry *func_00385D18(const Query *);
s128 func_0044BD3C(f32, f32, f32, f32);
Model *func_00240118(const Name &, const Matrix *);
void func_0026B524(Model *, s32);
void func_0023C3D8(void *, const Name &);
void *func_00252E1C();
s32 func_00252C18(void *);
void *func_00252B3C(void *, const char *, s32, s32);
void func_00202DE8(f32, f32);
Station *func_0020B130(const Name &);
void func_002A9174(Page *);
s32 func_00252DE4(void *);
void *func_002716BC();
s32 func_003713F8(void *, const Name &);
void func_00371424(void *, const Name &, s32);
s32 func_001E8BE8(const char *, const char *, Name);
void *func_003704E8(s32);
void func_001E48FC(void *, Name);
void func_001E611C(void *);
/* The later versions have a third argument: 0 for a place in pixels, which is then fitted to a European screen. */
#ifdef VERSION_SCPS_15096
void func_001E7614(void *, s128);
#define PLACE_LABEL(label, position) func_001E7614(label, position)
#else
void func_001E7614(void *, s128, s32);
#define PLACE_LABEL(label, position) func_001E7614(label, position, 0)
#endif
void func_001E45A0(void *, s32);
void func_001E45AC(void *, s32);
void func_001E71C0(void *);
void func_001E7470(void *);
void func_001E71B0(void *);
s32 func_001E497C(void *);
/* matching device: this call passes more arguments than the matched definition takes. */
void func_00203660(void *);
s32 func_00362A4C(const char *, s32);
void func_00362C94(s32);
void func_0026DD4C(Resource *, void *);
void func_0026DDC8(Resource *);
void func_0026DF50(Resource *);
void func_0026DF68(Resource *);
void func_0026DF38(Resource *, const char *, Items *);
void func_0026D030(Items *);
void func_0026D0D0(Items *);
s32 func_0026D120(Items *);
Item *func_0026D214(Items *, s32);
void func_002A7A24(Dialog *, const char *, const char *, s32, s32, s32);
/* matching device: this call passes more arguments than the matched definition takes. */
Part *func_002A8DF4(Page *, const Name &, s32, s32);
Part *func_002A8F60(Page *, const Name &);
Part *func_002A8FFC(Page *, const char *);
s32 func_0038AA78(void *, s32);
s32 func_0037052C(s32);
void func_001F0268(void *);
s32 func_002A7B6C(Dialog *);
s32 func_002A7B78(Dialog *);
void func_002A7AF8(Dialog *);
void func_002801EC(void *, Model *);
void func_0024025C(Model *);
void func_002A8D84(Page *);
void func_00288530(s32);
void func_00252B8C(void *, const char *);
void func_001EE590(void *);
void func_00362DA4(s32, f32);
void func_00362D14(s32, s32);
void func_00362C1C(s32);
void func_00363028(s32);
}

/* matching device: always_inline and const parameters load each constant where it is packed. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w) __attribute__((always_inline));
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    return m2c_ee_ppacw(m2c_ee_ppacw_bits(w, z), m2c_ee_ppacw_bits(y, x));
}

/* Replaces the fourth component. */
static inline s128 withW(s128 v, const f32 w)
{
    s128 t = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(t, v);
}

static inline Matrix identity()
{
    Matrix m;
    Pair zero = (Pair)(s128)0;
    s128 w = (s128)__builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    m.r[3].q = w;
    s128 y = (s128)__builtin_mips5900_pcpyud((Pair)w, zero);
    m.r[1].q = y;
    s128 x = (s128)__builtin_mips5900_prot3w((Words)y);
    m.r[0].q = x;
    s128 z = (s128)__builtin_mips5900_prot3w((Words)x);
    m.r[2].q = z;
    return Matrix(m);
}

static inline Matrix scaling(f32 scale)
{
    Matrix m;
    Vec s = (Vec)func_0044BD3C(scale, scale, scale, 0.0f);
    Vec z = __builtin_mips5900_vsub(11, s, s, s);
    Vec x = __builtin_mips5900_vsub(14, s, s, s);
    s = __builtin_mips5900_vsub(13, s, s, s);
    m.r[0].q = (s128)x;
    m.r[2].q = (s128)z;
    m.r[1].q = (s128)s;
    Vec w = unit;
    m.r[3].q = (s128)w;
    return Matrix(m);
}

/* Slides the part in from the left and fades it in. */
static inline void slideIn(Part *part)
{
    f32 width = (*part->image)->v[2];
    part->moving = true;
    part->fromX = 0.5f;
    part->toX = width - 1.0f;
    part->fading = true;
    part->visible = 1.0f;
    part->placed = true;
    part->elapsed = 0;
    part->step = 0.1f;
}

static inline Item *at(Items *items, s32 index) { return func_0026D214(items, index); }

/* Fades both image layers. */
static inline void fadeLayers(f32 level, f32 time)
{
    func_002ABCA0(D_006A3318, level, time);
    func_002B8354(D_006A331C, level, time);
}

static inline Dialog *openDialog()
{
    Dialog *dialog = (Dialog *)_Znwj(sizeof(Dialog));
    func_002A7A24(dialog, D_0071D2C8, D_0071D2D0, 0, 1, 1);
    return dialog;
}

static inline void stopComment(Demo *self)
{
    if ((u8)func_0037052C(self->comment))
        func_001F0268(func_003704E8(self->comment));
}

/* Is this a demo disc? The Japanese version compares the language number, the later versions keep the answer in a flag. */
#ifdef VERSION_SCPS_15096
extern "C" s32 D_006354CC;
static inline bool isDemo() { return D_006354CC == 1; }
#else
extern "C" u8 D_00647930;
static inline bool isDemo() { return D_00647930; }
#endif

extern "C" void func_00385E08(Demo *self)
{
    if (self->dialog)
        func_002A7B3C(self->dialog);
    if (self->wait > 0)
        self->wait--;
    if (self->model) {
        func_002A7CF0(&self->spin);
        self->spin.angleX += 0.006283183116f;
        self->spin.angleY += 0.01361356303f;
    }
    if (!self->active)
        return;

    switch (self->state) {
    case 0: {
        func_00255B34();
        func_00288498(25, 16, 32);
        Camera *camera = (Camera *)_Znwj(sizeof(Camera));
        func_0020B56C(camera, func_0035AB88(D_0071D200));
        self->camera = camera;
        camera->position = vec4(30.6f, 18.6f, -59.9f, 0.0f);
        if (self->query.type == 0)
            camera->target = vec4(85.8f, 17.6f, -196.1f, 0.0f);
        else
            camera->target = vec4(103.8f, 17.6f, -196.1f, 0.0f);
        func_0020B8F0(self->camera);
        self->previous = func_0020BA94();
        func_0020BC3C(self->camera, 0, 0.2f);
        self->state = 1;
        self->frames = 0;
        if (self->query.type == 2) {
            fadeLayers(0.0f, 0.08f);
        }
        if (self->query.kind() == 1) {
            self->model = func_0027F8CC(func_00281994(func_00281870()), func_0035AB88(D_0071D210), identity(), 0);
        } else if (self->query.type == 0) {
            Entry *entry = func_00385DBC(&self->query);
            if (entry) {
                char name[64], motion[64];
                strcpy(name, entry->name);
                if (D_00649910)
                    name[3] = 0x67;
                Matrix place = scaling(entry->scale);
                Vec position = (Vec)self->position;
                Vec offset = (Vec)vec4(0.0f, 10.0f, 0.0f, 0.0f);
                offset = __builtin_mips5900_vadd(15, position, offset, offset);
                place.r[3].q = withW((s128)(Words)offset, 1.0f);
                self->model = func_00240118(func_0035AB88(name), &place);
                func_0026B524(self->model, 14);
                if (entry->motion) {
                    strcpy(motion, entry->motion);
                    if (D_00649910)
                        motion[3] = 0x67;
                    void *player = self->model->motion;
                    func_0023C3D8(player, func_0035AB88(motion));
                    self->spin.frame = 10.0f;
                    self->spin.speed = 10.0f;
                    self->spin.playing = 1;
                }
                if (entry->type == 6) {
                    strcpy(name, D_0071D230);
                    strcpy(motion, D_0071D240);
                    if (D_00649910) {
                        name[3] = 0x67;
                        motion[3] = 0x67;
                    }
                    self->propeller = func_00240118(func_0035AB88(name), &place);
                    func_0026B524(self->propeller, 14);
                    void *player = self->propeller->motion;
                    func_0023C3D8(player, func_0035AB88(motion));
                }
            }
        }
        void *files = func_00252E1C();
        if (self->query.type == 0 || self->query.type == 1) {
            s32 set = self->query.type != 0;
            for (s32 i = 0; i < 3; i++)
                func_00252B3C(files, D_00699CC0[set][i], func_00252C18(files), 1);
            func_00202DE8(0.0f, 0.6f);
        }
        Station *station = func_0020B130(func_0035AB88(D_0071D220));
        if (station) {
            Npc *npc = station->table->find(station, D_0071D1F0);
            npc->table->idle(npc);
        }
        break;
    }
    case 1: {
        if (func_0020BA94() != self->camera) {
            self->previous = func_0020BA94();
            func_0020BC3C(self->camera, 0, 0.2f);
        }
        void *files = func_00252E1C();
        if (self->frames <= 40)
            break;
        if (!func_00252DE4(files))
            break;
        char text[64];
        Entry *entry = func_00385D18(&self->query);
        strcpy(text, entry->motion);
        if (isDemo() && strcmp(entry->motion, D_0071D050) == 0)
            strcpy(text, D_0071D258);
        if (self->query.type == 0 || self->query.type == 1) {
            char path[64];
            strcpy(path, D_0071D260);
            strcat(path, text);
            void *flags = func_002716BC();
            if ((u8)func_003713F8(flags, func_0035AB88(path)) == 1)
                self->commented = true;
            else
                func_00371424(flags, func_0035AB88(path), 1);
        }
        if (self->query.type < 2)
            strcat(text, D_00649910 == 0 ? D_0071D278 : D_0071D270);
        if (!self->commented) {
            {
                /* matching device: an unused name takes the newest stack slot during this call. */
                Name spare;
                self->comment = func_001E8BE8(D_0071D288, text, func_0035AB88(D_0071D280));
            }
            void *object = func_003704E8(self->comment);
            func_001E48FC(object, func_0035AB88(D_0071D280));
#ifndef VERSION_SCPS_15096
            func_001E611C(func_003704E8(self->comment));
#endif
            if (self->query.type == 2) {
                PLACE_LABEL(func_003704E8(self->comment), vec4(42.0f, 300.0f, 1.0f, 1.0f));
                func_001E45A0(func_003704E8(self->comment), 1);
            } else {
                PLACE_LABEL(func_003704E8(self->comment), vec4(42.0f, 300.0f, 1.0f, 1.0f));
                func_001E45A0(func_003704E8(self->comment), 0);
                func_001E45AC(func_003704E8(self->comment), 0);
                func_001E71C0(func_003704E8(self->comment));
                func_001E7470(func_003704E8(self->comment));
                self->wait = 70;
            }
        }
        if (self->query.type == 0 || self->query.type == 1) {
            s32 &voice = self->voice;
            func_00203660(files);
            voice = func_00362A4C(self->query.type == 0 ? D_0071D298 : D_0071D290, 1);
            func_00362C94(self->voice);
            self->volume = 1.0f;
        }
        Resource resource;
        func_0026DD4C(&resource, func_00252B3C(files, D_0071D2A0, func_00252C18(files), 0));
        Items items;
        func_0026D030(&items);
        func_0026DF50(&resource);
        func_0026DF38(&resource, D_0071D2C0, &items);
        for (s32 i = 0; i < func_0026D120(&items); i++) {
            Item *item = at(&items, i);
            Name key = func_0035AB88(item->name);
            if (!self->commented && strcmp(at(&items, i)->name, D_0071D2E8) == 0) {
                func_002A8DF4(&self->page, key, at(&items, i)->image, 25);
                slideIn(func_002A8F60(&self->page, key));
            }
            if (self->query.type == 0) {
                if (strcmp(at(&items, i)->name, D_0071D300) == 0) {
                    slideIn(func_002A8DF4(&self->page, key, at(&items, i)->image, 25));
                } else if (strcmp(at(&items, i)->name, D_0071D310) == 0) {
                    Part *part = func_002A8DF4(&self->page, key, at(&items, i)->image, 25);
                    part->centred = false;
                    part->right = part->left = -0.474999994f;
                    part->placed = true;
                    part->bottom = part->top = 0.2f;
                    part->toX = part->x = func_00385DBC(&self->query)->value;
                }
            } else if (self->query.type == 1) {
                if (strcmp(at(&items, i)->name, D_0071D328) == 0) {
                    Part *part = func_002A8DF4(&self->page, key, at(&items, i)->image, 25);
                    part->centred = false;
                    part->right = part->left = D_0071D36C;
                    part->toX = part->x = self->query.id - 1;
                    part->placed = true;
                }
            }
        }
        if (self->commented) {
            self->dialog = openDialog();
            self->state = 3;
        } else {
            self->state = 2;
        }
        func_0026D0D0(&items);
        func_0026DDC8(&resource);
        break;
    }
    case 2: {
        if (self->wait == 0) {
            func_001E71B0(func_003704E8(self->comment));
            self->wait = 600;
        }
        bool pressed = func_0038AA78(D_00699D38, 0) == 9;
        if (func_001E497C(func_003704E8(self->comment)) || pressed) {
            if (self->query.type == 2) {
                stopComment(self);
                self->state = 4;
            } else {
                self->dialog = openDialog();
                stopComment(self);
                self->state = 3;
            }
            Station *station = func_0020B130(func_0035AB88(D_0071D220));
            if (station) {
                Npc *npc = station->table->find(station, D_0071D1F0);
                npc->table->start(npc, D_0071D340);
                npc->table->queue(npc, D_0071D340);
            }
            Part *part = func_002A8FFC(&self->page, D_0071D2E8);
            if (part)
                part->visible = 0.0f;
        }
        break;
    }
    case 3:
        if (func_002A7B6C(self->dialog)) {
            if (!func_002A7B78(self->dialog))
                self->answer = 0;
            else
                self->answer = 1;
            self->state = 4;
            Dialog *dialog = self->dialog;
            if (dialog) {
                func_002A7AF8(dialog);
                _ZdlPv(dialog);
                self->dialog = 0;
            }
        }
        break;
    case 4:
        if (!self->closing) {
            func_0020BC3C(self->previous, 0, 0.2f);
            func_0020B944(self->camera);
            self->closing = true;
            if (self->query.type == 2) {
                fadeLayers(1.0f, 0.08f);
            }
            stopComment(self);
            if (self->model) {
                if (self->query.type == 1) {
                    func_002801EC(func_00281994(func_00281870()), self->model);
                } else {
                    func_0024025C(self->model);
                    if (self->propeller)
                        func_0024025C(self->propeller);
                }
                self->model = 0;
                self->propeller = 0;
            }
            void *files = func_00252E1C();
            Resource resource;
            func_0026DD4C(&resource, func_00252B3C(files, D_0071D2A0, func_00252C18(files), 0));
            func_0026DF68(&resource);
            func_002A8D84(&self->page);
            func_00288530(25);
            func_00252B8C(files, D_0071D350);
            Station *station = func_0020B130(func_0035AB88(D_0071D220));
            if (station) {
                Npc *npc = station->table->find(station, D_0071D1F0);
                npc->table->start(npc, D_0071D340);
                npc->table->queue(npc, D_0071D340);
                npc->table->leave(npc);
            }
            func_001EE590(self->list);
            func_0026DDC8(&resource);
        } else if ((u8)func_0037052C(self->voice)) {
            if (self->volume > 0.0f) {
                f32 volume = self->volume - 0.01666666567f;
                asm("max.s %0,%0,%1" : "+f"(volume) : "f"(0.0f));
                self->volume = volume;
                func_00362DA4(self->voice, volume);
            } else {
                func_00362D14(self->voice, 0);
                func_00362C1C(self->voice);
                func_00363028(self->voice);
            }
        }
        break;
    }
    func_002A9174(&self->page);
}
