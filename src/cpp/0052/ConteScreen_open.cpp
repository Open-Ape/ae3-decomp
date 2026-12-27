#include "m2c_ee_packed.h"
#include "text_message.h"

/* Layouts inferred from the initializers called here and the stores below. */
struct Name { s128 a, b; };
struct Matrix { s128 row[4]; };

struct Group {
    void *list;
    s32 pad04[6];
    bool enabled;
    s32 value;
    bool active, flag;
    f32 x, y, start, time, end;
    u64 mask, mask2, flags;
    u8 pad58[8];
};

struct Screen {
    u8 pad000[0x10];
    s64 savedMode;
    bool a, b;
    s32 state;
    u8 pad020[8];
    Group groups[4];
    u8 pad1A8[8];
    TextMessage message;
    Matrix matrix;
};

struct ModeOwner {
    u8 pad00[0x58];
    s64 mode;
};
struct Reader;

extern "C" {
void TextLabel_fadeShade(TextLabel *, f32, f32, f32, f32, f32, u32);
void TextLabel_fadeTint(TextLabel *, f32, f32, f32, f32, f32, u32);
void TextLabel_setStays(TextLabel *, s32);
void TextLabel_setScale(TextLabel *, s128);
void **fileReader();
s32 FileReader_getDefaultAllocator(void **);
s32 FileReader_load(void **, const char *, s32, s32);
void screenFade_showBars(u8);
void PackageReader_construct(Reader *, s32) throw();
void PackageReader_destruct(Reader *) throw();
void PackageReader_addResources(Reader *) throw();
void *getSceneManager();
/* matching device: the definition returns this address as s32. */
ModeOwner *SceneManager_getFirst(void *);
bool spriteLayers_create(s32, s32, s32);
void StatusEnergy_fadeTo(void *, f32, f32);
void GadgetButtons_fadeTo(void *, f32, f32);
void NamedLayout_load(Group *, const char *, const char *, s32);
/* matching device: the definition takes both addresses as s32. */
void TextMessage_setStyle(TextMessage *, const char *);
s32 sound_play(const Name &);
s32 SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
void Layout_setTextureFrame(Group *, f32);
extern void *D_006A3318, *gadgetButtons_instance;
extern const Name D_006EFDA0;
extern const char D_006EFDC0[], D_006EFDD8[], D_006EFDE8[], D_006EFDF8[], D_006EFE10[], D_006EFE28[], D_006EFE38[];
}

struct Reader {
    s32 words[4];
    Reader(s32 data) { PackageReader_construct(this, data); }
    ~Reader() { PackageReader_destruct(this); }
};

/* Set up the screen: dim the stage, load the four picture groups, choose the first state and hide the message. */
extern "C" void ConteScreen_open(Screen *self, bool a, bool b, const Matrix *matrix)
{
    bool on = true;
    self->a = a;
    self->b = b;
    self->matrix = *matrix;

    ModeOwner *owner = SceneManager_getFirst(getSceneManager());
    s64 mode = owner->mode;
    owner->mode = 2;
    self->savedMode = mode;
    StatusEnergy_fadeTo(D_006A3318, 0.0f, 0.03f);
    GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 0.03f);
    screenFade_showBars(0);
    {
        void **manager = fileReader();
        Reader reader(FileReader_load(manager, D_006EFDC0, FileReader_getDefaultAllocator(manager), 0));
        PackageReader_addResources(&reader);
    }

    spriteLayers_create(29, 64, 64);
    spriteLayers_create(30, 64, 64);
    NamedLayout_load(&self->groups[0], D_006EFDD8, D_006EFDE8, 29);
    NamedLayout_load(&self->groups[1], D_006EFDD8, D_006EFDF8, 29);
    NamedLayout_load(&self->groups[2], D_006EFDD8, D_006EFE10, 29);
    NamedLayout_load(&self->groups[3], D_006EFDD8, D_006EFE28, 29);
    self->groups[0].flags |= 4;
    Layout_setTextureFrame(&self->groups[0], 2.0f);
    self->groups[0].value = on;
    self->groups[0].active = false;
    self->groups[1].active = on;
    self->groups[3].value = on;
    self->groups[3].flags |= 4;
    self->groups[3].time = 10.0f;
    /* A negative frame selects the end of the animation. */
    f32 frame = -1.0f;
    f32 *end = &self->groups[3].end;
    *end = frame < 0.0f ? self->groups[3].start : self->groups[3].x;
    self->groups[3].active = true;
    self->groups[2].flag = false;

    s32 *state = &self->state;
    *state = (!a || b) ? 9 : 0;
    if (self->state == 9) {
        self->groups[3].active = false;
        self->groups[2].value = 1;
    }

    TextMessage_setStyle(&self->message, D_006EFE38);
    s128 size = m2c_ee_vec4_bits(0.65f, 0.65f, 0.75f, 0.75f);
    self->message.size = size;
    if ((u8)SHandle_isAlive(self->message.handle))
        TextLabel_setScale((TextLabel *)SHandle_h2p(self->message.handle), size);
    self->message.stays = true;
    if ((u8)SHandle_isAlive(self->message.handle))
        TextLabel_setStays((TextLabel *)SHandle_h2p(self->message.handle), 1);
    self->message.visible = false;
    if ((u8)SHandle_isAlive(self->message.handle)) {
        TextLabel *label = (TextLabel *)SHandle_h2p(self->message.handle);
        TextLabel_fadeTint(label, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
        TextLabel_fadeShade(label, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
    }

    Name name = D_006EFDA0;
    sound_play(name);
}
