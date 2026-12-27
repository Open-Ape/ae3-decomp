/* TravelDemoManagerEntity in each frame. It stands beside trap_functions.cpp: it has classes for matrices and parts of the
 * screen of its own. */
#include "game/scripts/travel_station.h"
#include "demo_disc.h"
#include "m2c_ee_packed.h"
#include "screen_layout.h"

/* matching device: -mvu0-use-vf1-vf31, with vf0 supplying zero in XYZ and one in W. */
typedef float Vec __attribute__((vector_size(16)));
typedef m2c_ee_v4si Words;
typedef m2c_ee_v2di Pair;
register Vec unit asm("vf0");

struct Matrix;
extern "C" void Matrix_construct(Matrix *);
struct Row { s128 q; };
struct Matrix {
    Row r[4];
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = m.r[3];
    }
};
typedef simd::Octaword Name;

/* matching device: the wide result keeps the compared constant in its own register. */
static inline s64 wideType(const TravelItem &item) { return item.type; }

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

struct Npc;
struct NpcTable {
    void (*start)(Npc *, const char *);
    void (*queue)(Npc *, const char *);
    void (*idle)(Npc *);
    void (*leave)(Npc *);
};
struct Npc { NpcTable *table; };

struct Resource { u8 data[0x10]; } __attribute__((aligned(16)));
struct Items { u8 data[0x10]; } __attribute__((aligned(16)));
typedef StationDialog Dialog;

extern "C" {
extern const s128 D_0071D1F0;                /* "stationCharIf" */
extern const char D_0071D050[];              /* "c_s01", in the table travelDemo_items */
extern const f32 D_0071D36C;                 /* -0.475 or a number near it */
extern s32 playerStatus;
extern const char *D_00699CC0[][3];
extern u8 menuKeys[];
extern void *D_006A3318, *gadgetButtons_instance;
void *_Znwj(u32);
void _ZdlPv(void *);
char *strcpy(char *, const char *);
char *strcat(char *, const char *);
int strcmp(const char *, const char *);
void YesNoWindow_update(Dialog *);
void MenuTween_update(TravelDemoTime *);       /* moves the time on */
void stageFiles_endPreload();
void spriteLayers_create(s32, s32, s32);
Name Octaword_fromText(const char *);
void Camera_construct(Camera *, const Name &);
void cameras_add(void *);
void *cameras_getCurrent();
/* matching device: this call passes more arguments than the matched definition takes. */
void cameras_change(void *, s32, f32);
void cameras_remove(void *);
void StatusEnergy_fadeTo(void *, f32, f32);
void GadgetButtons_fadeTo(void *, f32, f32);
void *getSceneManager();
void *SceneManager_getFirst(void *);
Model *Scene_createModel(void *, const Name &, const Matrix &, s32);
s128 simd_Vector_make(f32, f32, f32, f32);
Model *screenModels_create(const Name &, const Matrix *);
void Model_setContext(Model *, s32);
void Animator_setMotionByName(void *, const Name &);
void *fileReader();
s32 FileReader_getDefaultAllocator(void *);
void *FileReader_load(void *, const char *, s32, s32);
void music_fadeTo(f32, f32);
Entity *entities_find(const Name &);
void LayoutSet_update(Page *);
s32 FileReader_isIdle(void *);
void *getGameValues();
s32 Variables_getNumber(void *, const Name &);
void Variables_setNumber(void *, const Name &, s32);
s32 text_create(const char *, const char *, Name);
void *SHandle_h2p(s32);
void TextLabel_setListener(void *, Name);
void TextLabel_resetColorAfterText(void *);
void TextLabel_setShowsNextPage(void *, s32);
void TextLabel_setCanHurry(void *, s32);
void TextLabel_ignoreButtons(void *);
void TextLabel_mute(void *);
void TextLabel_goOn(void *);
s32 TextLabel_hasEnded(void *);
/* matching device: this call passes more arguments than the matched definition takes. */
void music_endAll(void *);
s32 bgm_load(const char *, s32);
void bgm_play(s32);
void PackageReader_construct(Resource *, void *);
void PackageReader_destruct(Resource *);
void PackageReader_addResources(Resource *);
void PackageReader_removeResources(Resource *);
void PackageReader_getSection(Resource *, const char *, Items *);
void PackageSection_construct(Items *);
void PackageSection_destruct(Items *);
s32 PackageSection_getCount(Items *);
Item *PackageSection_getEntry(Items *, s32);
void YesNoWindow_construct(Dialog *, const char *, const char *, s32, s32, s32);
/* matching device: this call passes more arguments than the matched definition takes. */
Part *LayoutSet_add(Page *, const Name &, s32, s32);
Part *LayoutSet_find(Page *, const Name &);
Part *LayoutSet_findText(Page *, const char *);
s32 MenuKeys_get(void *, s32);
s32 SHandle_isAlive(s32);
void CTask_kill(void *);
s32 YesNoWindow_isClosed(Dialog *);
s32 YesNoWindow_getAnswer(Dialog *);
void YesNoWindow_destruct(Dialog *);
void Scene_deleteModel(void *, Model *);
void screenModels_delete(Model *);
void LayoutSet_clear(Page *);
void spriteLayers_delete(s32);
void FileReader_free(void *, const char *);
void bgm_setVolume(s32, f32);
void bgm_stop(s32, s32);
void bgm_unload(s32);
void bgm_kill(s32);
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
    Vec s = (Vec)simd_Vector_make(scale, scale, scale, 0.0f);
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

static inline Item *at(Items *items, s32 index) { return PackageSection_getEntry(items, index); }

/* Fades both image layers. */
static inline void fadeLayers(f32 level, f32 time)
{
    StatusEnergy_fadeTo(D_006A3318, level, time);
    GadgetButtons_fadeTo(gadgetButtons_instance, level, time);
}

static inline Dialog *openDialog()
{
    Dialog *dialog = (Dialog *)_Znwj(4);
    YesNoWindow_construct(dialog, "monitor", "comment_QUERY_TUTORIAL", 0, 1, 1);
    return dialog;
}

static inline void stopComment(TravelDemoManagerEntity *self)
{
    if ((u8)SHandle_isAlive(self->comment))
        CTask_kill(SHandle_h2p(self->comment));
}

/* Akie shows the item: loads what is needed, opens the text, asks whether to repeat it, and puts everything away. */
extern "C" void TravelDemoManagerEntity_update(TravelDemoManagerEntity *self)
{
    if (self->dialog)
        YesNoWindow_update((Dialog *)self->dialog);
    if (self->wait > 0)
        self->wait--;
    if (self->model) {
        MenuTween_update(&self->motion);
        self->pitch += 0.006283183116f;
        self->yaw += 0.01361356303f;
    }
    if (!self->active)
        return;

    switch (self->step) {
    case TRAVEL_DEMO_LOAD: {
        stageFiles_endPreload();
        spriteLayers_create(25, 16, 32);
        Camera *camera = (Camera *)_Znwj(sizeof(Camera));
        Camera_construct(camera, Octaword_fromText("CDemoCamera"));
        self->camera = camera;
        camera->position = vec4(30.6f, 18.6f, -59.9f, 0.0f);
        if (self->order.item.type == TRAVEL_GADGET)
            camera->target = vec4(85.8f, 17.6f, -196.1f, 0.0f);
        else
            camera->target = vec4(103.8f, 17.6f, -196.1f, 0.0f);
        cameras_add(self->camera);
        self->previousCamera = cameras_getCurrent();
        cameras_change(self->camera, 0, 0.2f);
        self->step = TRAVEL_DEMO_OPEN;
        self->frames = 0;
        if (self->order.item.type == TRAVEL_TEXT) {
            fadeLayers(0.0f, 0.08f);
        }
        if (wideType(self->order.item) == TRAVEL_IN_HAND) {
            self->model = Scene_createModel(SceneManager_getFirst(getSceneManager()), Octaword_fromText("itm_datadisk"), identity(), 0);
        } else if (self->order.item.type == TRAVEL_GADGET) {
            const TravelGadgetModel *entry = travelDemo_findGadgetModel(&self->order.item);
            if (entry) {
                char name[64], motion[64];
                strcpy(name, entry->model);
                if (playerStatus)
                    name[3] = 'g';
                Matrix place = scaling(entry->scale);
                Vec position = (Vec)self->modelPosition.quad;
                Vec offset = (Vec)vec4(0.0f, 10.0f, 0.0f, 0.0f);
                offset = __builtin_mips5900_vadd(15, position, offset, offset);
                place.r[3].q = withW((s128)(Words)offset, 1.0f);
                self->model = screenModels_create(Octaword_fromText(name), &place);
                Model_setContext(self->model, 14);
                if (entry->motion) {
                    strcpy(motion, entry->motion);
                    if (playerStatus)
                        motion[3] = 'g';
                    void *player = self->model->motion;
                    Animator_setMotionByName(player, Octaword_fromText(motion));
                    self->motion.value = 10.0f;
                    self->motion.target = 10.0f;
                    self->motion.mode = 1;
                }
                if (entry->number == 6) {
                    strcpy(name, "gm_b_rcc_prop");
                    strcpy(motion, "gm_b_rcc_prop_sel");
                    if (playerStatus) {
                        name[3] = 'g';
                        motion[3] = 'g';
                    }
                    self->secondModel = screenModels_create(Octaword_fromText(name), &place);
                    Model_setContext(self->secondModel, 14);
                    void *player = self->secondModel->motion;
                    Animator_setMotionByName(player, Octaword_fromText(motion));
                }
            }
        }
        void *files = fileReader();
        if (self->order.item.type == TRAVEL_GADGET || self->order.item.type == TRAVEL_IN_HAND) {
            s32 set = self->order.item.type != TRAVEL_GADGET;
            for (s32 i = 0; i < 3; i++)
                FileReader_load(files, D_00699CC0[set][i], FileReader_getDefaultAllocator(files), 1);
            music_fadeTo(0.0f, 0.6f);
        }
        Entity *station = entities_find(Octaword_fromText("StationAkie"));
        if (station) {
            Npc *npc = (Npc *)station->query(D_0071D1F0);
            npc->table->idle(npc);
        }
        break;
    }
    case TRAVEL_DEMO_OPEN: {
        if (cameras_getCurrent() != self->camera) {
            self->previousCamera = cameras_getCurrent();
            cameras_change(self->camera, 0, 0.2f);
        }
        void *files = fileReader();
        if (self->frames <= 40)
            break;
        if (!FileReader_isIdle(files))
            break;
        char text[64];
        const TravelItemRow *entry = travelDemo_findItem(&self->order.item);
        strcpy(text, entry->text);
        if (isDemo() && strcmp(entry->text, D_0071D050) == 0)
            strcpy(text, "c_s01_t");
        if (self->order.item.type == TRAVEL_GADGET || self->order.item.type == TRAVEL_IN_HAND) {
            char path[64];
            strcpy(path, "akie_comment_");
            strcat(path, text);
            void *flags = getGameValues();
            if ((u8)Variables_getNumber(flags, Octaword_fromText(path)) == 1)
                self->commented = true;
            else
                Variables_setNumber(flags, Octaword_fromText(path), 1);
        }
        if (self->order.item.type < TRAVEL_TEXT)
            strcat(text, playerStatus == 0 ? "_b" : "_g");
        if (!self->commented) {
            {
                /* matching device: an unused name takes the newest stack slot during this call. */
                Name spare;
                self->comment = text_create("area", text, Octaword_fromText("c_demo"));
            }
            void *object = SHandle_h2p(self->comment);
            TextLabel_setListener(object, Octaword_fromText("c_demo"));
#ifndef VERSION_SCPS_15096
            TextLabel_resetColorAfterText(SHandle_h2p(self->comment));
#endif
            if (self->order.item.type == TRAVEL_TEXT) {
                PLACE_LABEL(SHandle_h2p(self->comment), vec4(42.0f, 300.0f, 1.0f, 1.0f));
                TextLabel_setShowsNextPage(SHandle_h2p(self->comment), 1);
            } else {
                PLACE_LABEL(SHandle_h2p(self->comment), vec4(42.0f, 300.0f, 1.0f, 1.0f));
                TextLabel_setShowsNextPage(SHandle_h2p(self->comment), 0);
                TextLabel_setCanHurry(SHandle_h2p(self->comment), 0);
                TextLabel_ignoreButtons(SHandle_h2p(self->comment));
                TextLabel_mute(SHandle_h2p(self->comment));
                self->wait = 70;
            }
        }
        if (self->order.item.type == TRAVEL_GADGET || self->order.item.type == TRAVEL_IN_HAND) {
            s32 &voice = self->voice;
            music_endAll(files);
            voice = bgm_load(self->order.item.type == TRAVEL_GADGET ? "j_3" : "j_4", 1);
            bgm_play(self->voice);
            self->volume = 1.0f;
        }
        Resource resource;
        PackageReader_construct(&resource, FileReader_load(files, "/etc/travel/ui_travel.pck.sz", FileReader_getDefaultAllocator(files), 0));
        Items items;
        PackageSection_construct(&items);
        PackageReader_addResources(&resource);
        PackageReader_getSection(&resource, "uis", &items);
        for (s32 i = 0; i < PackageSection_getCount(&items); i++) {
            Item *item = at(&items, i);
            Name key = Octaword_fromText(item->name);
            if (!self->commented && strcmp(at(&items, i)->name, "ui_tel_talkwindow") == 0) {
                LayoutSet_add((Page *)&self->parts, key, at(&items, i)->image, 25);
                slideIn(LayoutSet_find((Page *)&self->parts, key));
            }
            if (self->order.item.type == TRAVEL_GADGET) {
                if (strcmp(at(&items, i)->name, "ui_mecha_info") == 0) {
                    slideIn(LayoutSet_add((Page *)&self->parts, key, at(&items, i)->image, 25));
                } else if (strcmp(at(&items, i)->name, "ui_training_mechaname") == 0) {
                    Part *part = LayoutSet_add((Page *)&self->parts, key, at(&items, i)->image, 25);
                    part->centred = false;
                    part->right = part->left = -0.474999994f;
                    part->placed = true;
                    part->bottom = part->top = 0.2f;
                    part->toX = part->x = travelDemo_findGadgetModel(&self->order.item)->picture;
                }
            } else if (self->order.item.type == TRAVEL_IN_HAND) {
                if (strcmp(at(&items, i)->name, "ui_training_changename") == 0) {
                    Part *part = LayoutSet_add((Page *)&self->parts, key, at(&items, i)->image, 25);
                    part->centred = false;
                    part->right = part->left = D_0071D36C;
                    part->toX = part->x = self->order.item.number - 1;
                    part->placed = true;
                }
            }
        }
        if (self->commented) {
            self->dialog = openDialog();
            self->step = TRAVEL_DEMO_ASK;
        } else {
            self->step = TRAVEL_DEMO_TEXT;
        }
        PackageSection_destruct(&items);
        PackageReader_destruct(&resource);
        break;
    }
    case TRAVEL_DEMO_TEXT: {
        if (self->wait == 0) {
            TextLabel_goOn(SHandle_h2p(self->comment));
            self->wait = 600;
        }
        bool pressed = MenuKeys_get(menuKeys, 0) == 9;
        if (TextLabel_hasEnded(SHandle_h2p(self->comment)) || pressed) {
            if (self->order.item.type == TRAVEL_TEXT) {
                stopComment(self);
                self->step = TRAVEL_DEMO_CLOSE;
            } else {
                self->dialog = openDialog();
                stopComment(self);
                self->step = TRAVEL_DEMO_ASK;
            }
            Entity *station = entities_find(Octaword_fromText("StationAkie"));
            if (station) {
                Npc *npc = (Npc *)station->query(D_0071D1F0);
                npc->table->start(npc, "npc_aki_std");
                npc->table->queue(npc, "npc_aki_std");
            }
            Part *part = LayoutSet_findText((Page *)&self->parts, "ui_tel_talkwindow");
            if (part)
                part->visible = 0.0f;
        }
        break;
    }
    case TRAVEL_DEMO_ASK:
        if (YesNoWindow_isClosed((Dialog *)self->dialog)) {
            if (!YesNoWindow_getAnswer((Dialog *)self->dialog))
                self->answer = 0;
            else
                self->answer = 1;
            self->step = TRAVEL_DEMO_CLOSE;
            Dialog *dialog = (Dialog *)self->dialog;
            if (dialog) {
                YesNoWindow_destruct(dialog);
                _ZdlPv(dialog);
                self->dialog = 0;
            }
        }
        break;
    case TRAVEL_DEMO_CLOSE:
        if (!self->closing) {
            cameras_change(self->previousCamera, 0, 0.2f);
            cameras_remove(self->camera);
            self->closing = true;
            if (self->order.item.type == TRAVEL_TEXT) {
                fadeLayers(1.0f, 0.08f);
            }
            stopComment(self);
            if (self->model) {
                if (self->order.item.type == TRAVEL_IN_HAND) {
                    Scene_deleteModel(SceneManager_getFirst(getSceneManager()), self->model);
                } else {
                    screenModels_delete(self->model);
                    if (self->secondModel)
                        screenModels_delete(self->secondModel);
                }
                self->model = 0;
                self->secondModel = 0;
            }
            void *files = fileReader();
            Resource resource;
            PackageReader_construct(&resource, FileReader_load(files, "/etc/travel/ui_travel.pck.sz", FileReader_getDefaultAllocator(files), 0));
            PackageReader_removeResources(&resource);
            LayoutSet_clear((Page *)&self->parts);
            spriteLayers_delete(25);
            FileReader_free(files, "/etc/travel/ui_travel.pck");
            Entity *station = entities_find(Octaword_fromText("StationAkie"));
            if (station) {
                Npc *npc = (Npc *)station->query(D_0071D1F0);
                npc->table->start(npc, "npc_aki_std");
                npc->table->queue(npc, "npc_aki_std");
                npc->table->leave(npc);
            }
            tags_removeHandler(&self->tag);
            PackageReader_destruct(&resource);
        } else if ((u8)SHandle_isAlive(self->voice)) {
            if (self->volume > 0.0f) {
                f32 volume = self->volume - 0.01666666567f;
                asm("max.s %0,%0,%1" : "+f"(volume) : "f"(0.0f));
                self->volume = volume;
                bgm_setVolume(self->voice, volume);
            } else {
                bgm_stop(self->voice, 0);
                bgm_unload(self->voice);
                bgm_kill(self->voice);
            }
        }
        break;
    }
    LayoutSet_update((Page *)&self->parts);
}
