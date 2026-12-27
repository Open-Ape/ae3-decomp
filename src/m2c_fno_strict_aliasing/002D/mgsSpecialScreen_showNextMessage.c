#include "common.h"
#include "screen_layout.h"

/* matching device: -fno-strict-aliasing preserves the order of the name and key loads. */
/* The key is passed by value as two aligned quadwords. */
typedef struct { u128 a, b; } Key;

/* The table at +0xF4 is addressed relative to a subobject at +4. */
typedef struct {
    u8 pad0[0xF0];
    const char *names[3];
} Sub;

typedef struct {
    u8 pad0[0xE0];
    u16 counter, mode;
    u8 padE4[0x1C];
    s32 count;
    s32 handle;
} Self;

s32 SHandle_isAlive(s32);
s32 SHandle_h2p(s32);
void CTask_kill(void *);
void TextLabel_setShowsNextPage(void *, s32);
void TextLabel_ignoreButtons(void *);
void Octaword_fromText(Key *, const char *);
s32 text_create(const char *, const char *, Key);
void *MenuKeys_get(void *, s32);
s32 sound_play(const Key *);
void screenFade_toBlack(f32);
void mgsSpecialScreen_removeNumbers(Self *);
extern Key D_006FD050;
extern char menuKeys[];
extern char D_006FD070[];
extern char D_006FD078[];
extern char D_006FD088[];

/* When the player presses a key, shows the next message, one for each extra that was earned or a single one if there
 * is none; after the last it leaves the screen. */
void mgsSpecialScreen_showNextMessage(Self *self)
{
    Key key;
    if ((s32)MenuKeys_get(menuKeys, 0) == 5 || (s32)MenuKeys_get(menuKeys, 0) == 6) {
        if (SHandle_isAlive(self->handle) & 0xFF)
            CTask_kill((void *)SHandle_h2p(self->handle));
        Sub *sub = (Sub *)((u8 *)self + 4);
        if (sub->names[self->count]) {
            key = D_006FD050;
            self->handle = text_create(D_006FD070, sub->names[self->count], key);
            TextLabel_setShowsNextPage((void *)SHandle_h2p(self->handle), 0);
            PLACE_LABEL(SHandle_h2p(self->handle), m2c_ee_vec4_bits(64, 232, 1, 1));
            TextLabel_ignoreButtons((void *)SHandle_h2p(self->handle));
            self->count++;
            Octaword_fromText(&key, D_006FD078);
            sound_play(&key);
        } else {
            /* matching device: prepare the mode in t6 before loading the counter. */
            register s32 mode asm("t6") = 4;
            s32 next = self->counter;
            self->mode = mode;
            /* matching device: store the mode before advancing the counter. */
            asm("" : : "m"(self->mode));
            next += 1;
            /* matching device: release t6 for the floating-point constant address. */
            asm("" : "+r"(next) : : "t6");
            self->counter = next;

            screenFade_toBlack(0.3f);
            Octaword_fromText(&key, D_006FD088);
            sound_play(&key);
            mgsSpecialScreen_removeNumbers(self);
        }
    }
}
