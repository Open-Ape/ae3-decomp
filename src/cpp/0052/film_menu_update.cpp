#include "common.h"
#include "screen_layout.h"
#include "text_message.h"

typedef int v4si __attribute__((vector_size(16)));

extern "C" void Octaword_fromText(struct Name *, const char *);

struct Name {
    u128 a, b;

    Name() {}
    Name(const char *text) { Octaword_fromText(this, text); }
    char *text() { return (char *)this; }
};

/* The layouts and field names are inferred from field accesses. */
struct Panel {
    void *model;
    u8 pad04[0x1C];
    s32 playing;
    bool visible;
    bool looping;
    f32 frame;
    f32 speed;
    f32 last;
    u8 pad34[0x2C];
};

struct FilmMenu;

extern "C" {
extern f32 game_pictureTime;
extern bool D_00647930;
extern s32 playerStatus;
extern u8 menuKeys[];
extern const Name D_006EFB60, D_006EFB80, D_006EFBA0, D_006EFBC0, D_006EFBE0, D_006EFC00;
extern const Name D_006EFC20, D_006EFC40, D_006EFC60, D_006EFC80, D_006EFCA0;
extern const char D_006EFCC0[], D_006EFCD0[], D_006EFCD8[], D_006EFCF8[], D_006EFD10[], D_006EFD28[], D_006EFD38[];
int snprintf(char *, u32, const char *, ...);
char *strrchr(const char *, int);
s32 TextLabel_hasEnded(void *);
void TextLabel_fadeShade(void *, f32, f32, f32, f32, f32, s32);
void TextLabel_fadeTint(void *, f32, f32, f32, f32, f32, s32);
void TextLabel_setStays(void *, s32);
void TextLabel_setCentred(void *, s32);
void TextLabel_setInstant(void *, s32);
s32 text_exists(const char *, const char *);
void music_fadeTo(f32, f32);
const char *stage_getAreaName();
void *getGameValues();
void NamedLayout_free(Panel *);
void NamedLayout_advance(Panel *);
s32 NamedLayout_hasEnded(Panel *);
void TextMessage_showKey(TextMessage *, const char *, const char *);
void TextMessage_showText(TextMessage *, const char *);
void TextMessage_remove(TextMessage *);
void SoundEffect_stop(void *, s32);
s32 sound_play(const Name &);
void *SHandle_h2p(s32);
s32 SHandle_isAlive(s32);
void Variables_setNumber(void *, const Name &, s32);
s32 MenuKeys_get(void *, s32);
void Layout_setTextureFrame(Panel *, f32);
void ConteScreen_close(FilmMenu *);
void ConteScreen_update(FilmMenu *self);
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low float words in pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct FilmMenu {
    u8 pad00[5];
    bool active;
    u8 pad06[0x12];
    bool cleared;
    bool failed;
    s32 state;
    f32 timer;
    u8 pad24[4];
    Panel panel[4];
    u8 pad1A8[8];
    TextMessage message;
    u8 pad200[0x40];
    s32 sound;
};

static inline void enable(void *flags, const Name &name)
{
    /* matching device: set the value argument before the name argument. */
    register s32 on asm("a2") = 1;
    Variables_setNumber(flags, name, on);
}

static inline void setPosition(FilmMenu *self, u128 v)
{
    self->message.place = v;
    if ((u8)SHandle_isAlive(self->message.handle))
        PLACE_LABEL(SHandle_h2p(self->message.handle), v);
}

static inline void setStays(FilmMenu *self, bool on)
{
    self->message.stays = on;
    if ((u8)SHandle_isAlive(self->message.handle))
        TextLabel_setStays(SHandle_h2p(self->message.handle), on);
}

static inline void setInstant(FilmMenu *self, bool on)
{
    self->message.instant = on;
    if ((u8)SHandle_isAlive(self->message.handle))
        TextLabel_setInstant(SHandle_h2p(self->message.handle), on);
}

static inline void setCentred(FilmMenu *self, bool on)
{
    self->message.centred = on;
    if ((u8)SHandle_isAlive(self->message.handle))
        TextLabel_setCentred(SHandle_h2p(self->message.handle), on);
}

/* Shows the message at full level. */
static inline void showOn(FilmMenu *self)
{
    self->message.visible = true;
    if ((u8)SHandle_isAlive(self->message.handle)) {
        void *label = SHandle_h2p(self->message.handle);
        /* matching device: set a1 before the label goes into a0. */
        register s32 channel asm("a1") = 2;
        TextLabel_fadeTint(label, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, channel);
        /* matching device: separate the two sets of outgoing arguments. */
        asm("");
        TextLabel_fadeShade(label, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 2);
        /* matching device: keep both constants live through the second call. */
        asm("" :: "f"(0.0f), "f"(1.0f));
    }
}

/* Hides the message. */
static inline void showOff(FilmMenu *self)
{
    self->message.visible = false;
    if ((u8)SHandle_isAlive(self->message.handle)) {
        void *label = SHandle_h2p(self->message.handle);
        TextLabel_fadeTint(label, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
        TextLabel_fadeShade(label, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 2);
    }
}

/* Advances the film menu: opens the panels, shows the message and leaves when it ends. */
void ConteScreen_update(FilmMenu *self)
{
    if (!self->active)
        return;
    music_fadeTo(0.4f, 0.33f);
    void *manager = menuKeys;
    switch (self->state) {
    case 0:
        if (MenuKeys_get(manager, 0) == 5) {
            sound_play(Name(D_006EFB60));
            self->panel[3].visible = false;
            self->state = 1;
            self->timer = 0.5f;
        }
        break;
    case 1:
        self->timer -= game_pictureTime;
        if (self->timer < 0.0f) {
            self->panel[1].playing = 1;
            self->panel[1].last = 60.0f;
            self->state = 2;
            self->panel[1].looping = false;
        }
        break;
    case 2:
        if (self->panel[1].frame > 30.0f) {
            sound_play(Name(D_006EFB80));
            Layout_setTextureFrame(&self->panel[0], 0.0f);
            self->panel[0].visible = true;
            self->state = 3;
        }
        break;
    case 3:
        if (NamedLayout_hasEnded(&self->panel[1])) {
            self->sound = sound_play(Name(D_006EFBA0));
            Name file;
            snprintf(file.text(), sizeof(file), D_006EFCC0, stage_getAreaName());
            if (text_exists(D_006EFCD0, file.text())) {
                TextMessage_showKey(&self->message, D_006EFCD0, file.text());
            } else {
                char message[128];
                snprintf(message, sizeof(message), D_006EFCD8, file.text());
                TextMessage_showText(&self->message, message);
            }
            setPosition(self, Pack(256.0f, 320.0f, 1.0f, 1.0f));
            setInstant(self, true);
            setStays(self, true);
            setCentred(self, true);
            showOn(self);
            Layout_setTextureFrame(&self->panel[3], 1.0f);
            sound_play(Name(D_006EFBC0));
            self->state = 4;
            self->timer = 20.0f;
        }
        break;
    case 4: {
        bool done = false;
        self->timer -= game_pictureTime;
        if (self->timer < 0.0f) {
            done = true;
        } else if (self->timer < 19.0f) {
            self->panel[3].visible = true;
            done = MenuKeys_get(manager, 0) == 5;
        }
        if (done) {
            sound_play(Name(D_006EFBE0));
            sound_play(Name(D_006EFC00));
            showOff(self);
            TextMessage_remove(&self->message);
            Layout_setTextureFrame(&self->panel[0], 2.0f);
            self->panel[3].visible = false;
            self->panel[1].playing = 1;
            self->panel[1].last = 85.0f;
            self->state = 5;
            self->panel[1].looping = false;
        }
        break;
    }
    case 5:
        if (NamedLayout_hasEnded(&self->panel[1])) {
            if ((u8)SHandle_isAlive(self->sound))
                SoundEffect_stop(SHandle_h2p(self->sound), 1);
            self->state = 6;
            self->timer = 0.5f;
        }
        break;
    case 6:
        self->timer -= game_pictureTime;
        if (self->timer < 0.0f) {
            self->panel[2].playing = 1;
            self->state = 7;
        }
        break;
    case 7:
        if (NamedLayout_hasEnded(&self->panel[2])) {
            if (playerStatus == 0)
                sound_play(Name(D_006EFC20));
            else
                sound_play(Name(D_006EFC40));
            sound_play(Name(D_006EFC60));
#ifdef VERSION_SCPS_15096
            const char *demo = D_006EFCF8;
#else
            const char *demo = D_00647930 ? D_006EFCF8 : D_006EFD10;
#endif
            TextMessage_showKey(&self->message, D_006EFCD0, demo);
            setCentred(self, false);
            setPosition(self, Pack(48.0f, 200.0f, 1.0f, 1.0f));
            setStays(self, false);
            showOn(self);
            self->state = 8;
        }
        break;
    case 8:
        if ((u8)TextLabel_hasEnded(SHandle_h2p(self->message.handle))) {
            sound_play(Name(D_006EFC80));
            NamedLayout_free(&self->panel[3]);
            NamedLayout_free(&self->panel[2]);
            NamedLayout_free(&self->panel[1]);
            NamedLayout_free(&self->panel[0]);
            self->state = 10;
        }
        break;
    case 9:
        if (NamedLayout_hasEnded(&self->panel[2])) {
            TextMessage_showKey(&self->message, D_006EFCD0, self->failed ? D_006EFD28 : D_006EFD38);
            setPosition(self, Pack(48.0f, 200.0f, 1.0f, 1.0f));
            setCentred(self, false);
            setStays(self, false);
            showOn(self);
            self->state = 8;
        }
        break;
    case 10:
        if (self->cleared && !self->failed) {
            Name file;
            snprintf(file.text(), sizeof(file), D_006EFCC0, stage_getAreaName());
            char *tail = strrchr(file.text(), '_');
            if (tail)
                *tail = 0;
            void *flags = getGameValues();
            enable(flags, Name(file.text()));
            enable(getGameValues(), Name(D_006EFCA0));
        }
        setStays(self, true);
        ConteScreen_close(self);
        self->active = false;
        break;
    }
    NamedLayout_advance(&self->panel[0]);
    NamedLayout_advance(&self->panel[1]);
    NamedLayout_advance(&self->panel[2]);
    NamedLayout_advance(&self->panel[3]);
}
