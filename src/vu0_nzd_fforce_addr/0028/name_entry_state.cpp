/* One step of the name entry screen: runs the current state (opening, key input, checking, closing), then highlights the
   selected mode and key, places the cursor behind the entered text and draws the layouts.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations, -mno-check-zero-division leaves out the trap
   after the column division, and -fforce-addr keeps the text addresses in registers. */
#include "common.h"
#include "name_entry_panel.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack pairs of floating lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}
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
static inline v4sf Add(v4si a, v4si b)
{
    /* matching device: the first operand is moved to the vector unit from t5. */
    register v4sf from asm("$13");
    from = (v4sf)a;
    v4sf sum; /* every lane is written */
    sum = __builtin_mips5900_vadd(15, from, (v4sf)b, sum);
    return sum;
}
static inline s128 bits(v4sf v) { return (s128)v; }
static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline s128 rotate(s128 v) { return (s128)__builtin_mips5900_prot3w((v4si)v); }
static inline s128 upper(s128 v) { return (s128)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0); }
static inline f32 X(s128 v) { return low(v); }
static inline f32 Y(s128 v) { return low(rotate(v)); }
static inline f32 Z(s128 v) { return low(upper(v)); }
static inline f32 W(s128 v) { return low(rotate(upper(v))); }

extern "C" u128 simd_Vector_with(u128, s32, f32) throw();

struct Vec4;
/* A reference to one float lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 value);
    void set(f32 value);
    operator f32() const;
};
struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};
inline void Lane::operator=(f32 value) { vector->q = simd_Vector_with(vector->q, index, value); }
/* The lane write expanded in place; simd_Vector_with is the out-of-line copy of the same helper. */
inline void Lane::set(f32 value)
{
    /* matching device: the shifted word stays in t5. */
    register v2di word asm("$13");
    v2di mask;
    u128 old;
    s32 shift;
    mask = (v2di)(u128)0xFFFFFFFF;
    shift = 16 - index * 4;
    old = vector->q;
    __asm__("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and the mask with one shift amount; the second statement reads the word only to
       keep the order. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,%0,%0" : "+r"(word) : "r"(shift));
    __asm__("qfsrv %0,%0,%0" : "+r"(mask), "+r"(word) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    old = (u128)__builtin_mips5900_pand((v2di)old, mask);
    old = (u128)__builtin_mips5900_por((v2di)old, word);
    vector->q = old;
}
inline Lane::operator f32() const
{
    u128 t;
    f32 f;
    /* matching device: wait for the shift register and rotate the lane down. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    /* matching device: move the low word to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* Partial layouts inferred from the calls and the member offsets; the panel is the one that 0028B560 sets up. */
struct Part {
    u8 pad[0x10];
    f32 x, y;
};
struct Layout {
    f32 *header;
    s32 f4, f8, fC, f10, f14, f18;
};
struct NameWords { u128 q[2]; };
extern "C" void Octaword_fromText(void *, const char *) throw();
/* matching device: the text member of the union keeps the name copy in order with the loads after it. */
struct Name {
    union {
        char text[32];
        u128 q[2];
    };
    Name(const char *s) { Octaword_fromText(this, s); }
    Name(const NameWords &o)
    {
        q[0] = o.q[0];
        q[1] = o.q[1];
    }
};
struct Input {
    s32 held, pressed, m8, mC, m10, m14;
    s32 hit(s32 mask) const { return pressed & mask; }
};
/* The characters one key cycles through; count -1 marks the mark key and -2 the space key. */
struct Key {
    s32 count;
    const char *s[10];
};
/* One name that is recognised, or the entry for any other name when it has no code. */
struct Icon {
    const char *key;
    const char *code;
    u8 accepted;
    const char *texture;
    const char *name;
};
struct KeyPair { s32 from, to; };
struct KeyPairs { KeyPair p[10]; };
#ifndef VERSION_SCPS_15096
static inline Vec4 &markPlace(Panel *self) { return (Vec4 &)self->markPlace; }
static inline f32 letterWidth(Panel *self) { return self->pitch * X((s128)self->letterSize); }
#endif
struct State;
struct Controls;

extern "C" {
void _ZdlPv(void *) throw();
s32 strcmp(const char *, const char *) throw();
char *strcpy(char *, const char *) throw();
char *strncpy(char *, const char *, u32) throw();
void TextLabel_allowMoving(s32) throw();
s128 TextLabel_getLetterBox(s32, u32) throw();
void TextLabel_setStays(s32, s32) throw();
void TextLabel_setInstant(s32, s32) throw();
void TextLabel_setScreenPlace(s32, v4si) throw();
/* matching device: text buffers and a size are passed here; the definition names other pointer types. */
void text_copy(const char *, const char *, char *, s32) throw();
s32 text_create(const char *, const char *, const Name &) throw();
/* matching device: the name is passed as a pointer; the definition takes a word. */
s32 text_createUtf8(const char *, const char *) throw();
/* matching device: the object is passed as a word; the definition takes a pointer. */
void CTask_kill(s32) throw();
const Cell *CursorGrid_getPlace(Grid *) throw();
s32 CursorGrid_update(Grid *, s32, s32, u8) throw();
s32 YesNoMenu_update(Grid *, s32, s32, u8, s32) throw();
void YesNoMenu_open(Grid *, s32, u8, v4si) throw();
void YesNoMenu_close(Grid *) throw();
s32 Task_getStep(State *) throw();
void Task_pushStep(State *, s32, s32) throw();
void Task_setStep(State *, s32) throw();
void Task_nextStep(State *) throw();
void Task_popStep(State *) throw();
void TaskList_deleteAll(Panel *) throw();
s32 screenFade_isBusy(void) throw();
void screenFade_toBlack(f32) throw();
void screenFade_fromBlack(f32) throw();
void spriteLayers_delete(s32) throw();
void TextEditor_updateLabel(Panel *) throw();
void TextEditor_fadeIn(Panel *, f32) throw();
void TextEditor_fadeOut(Panel *, f32) throw();
/* matching device: the result is unused and declared void here; the definition returns f32. */
f32 TextEditor_stepFade(Panel *) throw();
void TextEditor_setText(Panel *, const char *) throw();
const char *TextEditor_getText(Panel *) throw();
s32 TextEditor_getLength(Panel *) throw();
/* matching device: the result is unused and declared void here; the definition returns s32. */
void sound_play(const Name &) throw();
s32 SHandle_h2p(s32) throw();
s32 SHandle_isAlive(s32) throw();
/* matching device: the result is a button number here; the definition returns a pointer. */
s32 MenuKeys_get(Controls *, s32) throw();
void Layout_clear(Layout *) throw();
void Layout_setFlags(Layout *, s32) throw();
void Layout_setOpacity(Layout *, f32, u8) throw();
void Layout_setPictureOpacity(Layout *, s32, u8, f32) throw();
f32 Layout_getPictureOpacity(Layout *, s32) throw();
void Layout_setColor(Layout *, f32, f32, f32) throw();
void Layout_setPictureColor(Layout *, s32, u8, f32, f32, f32) throw();
Part *Layout_getSprite(Layout *, s32) throw();
void Layout_setOffset(Layout *, f32, f32) throw();
void Layout_setFrame(Layout *, f32) throw();
void Layout_setPlaceFrame(Layout *, f32) throw();
void Layout_setTextureFrame(Layout *, f32) throw();
void Layout_setPictureTextureFrame(Layout *, s32, f32) throw();
extern u8 language_isEuropean;
extern Input pads_states;
/* The keys of each mode. The later versions choose between two lists by the language. */
#ifdef VERSION_SCPS_15096
extern Key *D_JP_00670AE0[];
#else
extern Key *D_00691FA0[], *D_00691FB0[];
#endif
extern const char D_00691FC0[]; /* an empty place: a space, in the Japanese version a full-width one */
extern Controls menuKeys;
extern const char D_006EEA18[];
extern const NameWords D_006EF1D0, D_006EF240, D_006EF260;
extern const KeyPairs D_006EF1F0;
extern const char D_006EF280[], D_006EF2A0[], D_006EF2C0[], D_006EF2D0[], D_006EF2E8[], D_006EF300[];
}

static inline void SetOpacity(Layout *layout, f32 value) { Layout_setOpacity(layout, value, 0); }
static inline void Sound(const char *name) { sound_play(Name(name)); }
static inline bool Alive(s32 sprite) { return SHandle_isAlive(sprite) & 0xFF; }
static inline void Release(const s32 &sprite)
{
    if (SHandle_isAlive(sprite) & 0xFF)
        CTask_kill(SHandle_h2p(sprite));
}
/* How long the text may get: the lines of the panel times the length of a line, which is always 10 in the Japanese
   version. */
#ifdef VERSION_SCPS_15096
static inline s32 Capacity(Panel *self) { return self->side * 10 + 10; }
#else
static inline s32 Capacity(Panel *self) { return self->lineLength * (self->side + 1); }
#endif

static inline void PlaceIcon(Panel *self)
{
    Part *part = Layout_getSprite(self->layouts[DIGITS_LAYOUT], self->digitParts[0]);
    s128 at = bits(Add(MakePoint(part->x, part->y), MakeOffset(0.03125f, 0.0513392799f)));
    TextLabel_setScreenPlace(SHandle_h2p(self->sprite), (v4si)at);
}
static inline void ShowIcon(Panel *self, s32 i, const NameWords &font)
{
    Release(self->sprite);
    if (self->icon[i].texture) {
        self->sprite = text_create(self->icon[i].texture, self->icon[i].name, Name(font));
        TextLabel_allowMoving(SHandle_h2p(self->sprite));
    } else {
        self->sprite = text_createUtf8(D_006EEA18, self->icon[i].name);
    }
    PlaceIcon(self);
    TextLabel_setStays(SHandle_h2p(self->sprite), 1);
    TextLabel_setInstant(SHandle_h2p(self->sprite), 1);
}
static inline void FadeOut(Panel *self)
{
    self->fadeTime = self->fadeTime - 1.0f;
    if (self->fadeTime < 0.0f)
        self->fadeTime = 0.0f;
}
/* Grows the panel from half size while it opens. */
static inline void Grow(Panel *self)
{
    TextEditor_stepFade(self);
    f32 size = self->opacity * 0.5f + 0.5f;
    Layout_setColor(self->layouts[BASE_LAYOUT], size, size, size);
    Layout_setColor(self->layouts[DIGITS_LAYOUT], size, size, size);
    Layout_setColor(self->layouts[GAUGE_LAYOUT], size, size, size);
    SetOpacity(self->layouts[MARK_LAYOUT], self->opacity);
    for (s32 i = 0; i < 9; i++)
        Layout_setPictureColor(self->layouts[DIGITS_LAYOUT], self->digitParts[i], 1, 1.0f, 1.0f, 1.0f);
    Layout_setPictureColor(self->layouts[GAUGE_LAYOUT], self->m318, 1, 1.0f, 1.0f, 1.0f);
}
static inline void ShowFull(Panel *self)
{
    self->active = true;
    Layout_setColor(self->layouts[BASE_LAYOUT], 1.0f, 1.0f, 1.0f);
    Layout_setColor(self->layouts[DIGITS_LAYOUT], 1.0f, 1.0f, 1.0f);
    Layout_setColor(self->layouts[GAUGE_LAYOUT], 1.0f, 1.0f, 1.0f);
    Layout_setOpacity(self->layouts[MARK_LAYOUT], 1.0f, 0);
}
static inline void Forget(Panel *self, s32 value)
{
    self->tap = 0;
    self->last.c.y = self->last.c.x = value;
}
static inline void Advance(Panel *self)
{
    self->cursor = self->cursor + 1;
    if (self->cursor > Capacity(self) - 1)
        self->cursor = Capacity(self) - 1;
}
extern "C" void TextEditor_step(Panel *self, State *state)
{
#ifdef VERSION_SCPS_15096
    Key *(&tables)[] = D_JP_00670AE0;
#else
    Key **tables = language_isEuropean ? D_00691FB0 : D_00691FA0;
#endif
    Input input;
    input = pads_states;
    Controls *controls = &menuKeys;
    s32 column;
    switch (Task_getStep(state)) {
    case 0: {
        self->hold = 0.0f;
        self->active = true;
        self->result = 1;
        self->blink = true;
        self->m3AC = 0.0f;
        self->left = 0.0f;
        self->right = 0.0f;
        f32 closed = self->hold;
        Layout_setOpacity(self->layouts[BASE_LAYOUT], closed, 0);
        Layout_setOpacity(self->layouts[BAR_LAYOUT], closed, 0);
        Layout_setOpacity(self->layouts[GAUGE_LAYOUT], closed, 0);
        Layout_setOpacity(self->layouts[MARK_LAYOUT], closed, 0);
        Task_nextStep(state);
        break;
    }
    case 1:
        self->end = self->layouts[BASE_LAYOUT]->header[2] - 1.0f;
        self->time = 0.0f;
        for (s32 i = 0; i < 5; i++)
            self->dirty[i] = 1;
        TextEditor_fadeIn(self, 0.25f);
        Task_nextStep(state);
        break;
    case 2:
        TextEditor_stepFade(self);
        SetOpacity(self->layouts[BASE_LAYOUT], self->opacity);
        SetOpacity(self->layouts[BAR_LAYOUT], self->opacity);
        SetOpacity(self->layouts[GAUGE_LAYOUT], self->opacity);
        SetOpacity(self->layouts[MARK_LAYOUT], self->opacity);
        if (self->opacity > 0.1f)
            TextEditor_updateLabel(self);
        for (s32 i = 0; i < 5; i++)
            Layout_setPlaceFrame(self->layouts[i], self->time);
        if (Alive(self->sprite))
            PlaceIcon(self);
        if (self->end <= self->time) {
            self->time = 0.0f;
            self->end = self->layouts[MARK_LAYOUT]->header[2];
            TextEditor_updateLabel(self);
            Task_nextStep(state);
        } else {
            self->time = self->time + 1.0f;
        }
        break;
    case 3:
        FadeOut(self);
        if (input.hit(1)) {
            Sound(D_006EF280);
            self->mode = self->mode + 1;
            if (self->mode >= 6) {
#ifdef VERSION_SCPS_15096
                self->mode = 0;
#else
                if (language_isEuropean)
                    self->mode = 1;
                else
                    self->mode = 2;
#endif
            }
            self->tap = 0;
            if (self->last.c.x != -1)
                self->last.c.y = self->last.c.x = -2;
        }
        if ((self->mode == 4 && (MenuKeys_get(controls, 0) == 5 || input.hit(0x1000))) || input.hit(2)) {
            s32 found = 0;
            s32 accepted = 1;
            if (self->icon) {
                const char *entered = TextEditor_getText(self);
                char code[256];
                for (;; found++) {
                    if (self->icon[found].code) {
                        if (self->icon[found].key)
                            text_copy(self->icon[found].key, self->icon[found].code, code, 256);
                        else
                            strncpy(code, self->icon[found].code, 256);
                    }
                    if (self->icon[found].code && !strcmp(code, entered)) {
                        if (code[0])
                            Sound(D_006EF2A0);
                        accepted = self->icon[found].accepted;
                        break;
                    }
                    if (!self->icon[found].code && found > 0) {
                        accepted = self->icon[found].accepted;
                        break;
                    }
                }
            }
            if (self->icon && self->icon[found].name)
                ShowIcon(self, found, D_006EF1D0);
            if (accepted) {
                Sound(D_006EF2C0);
                if (self->icon)
                    self->result = found;
                else
                    self->result = 1;
                Task_nextStep(state);
                if (self->icon && self->icon[found].name) {
                    if (!self->icon[found].code && found > 0) {
                        Task_pushStep(state, 8, 0);
                    } else {
                        self->active = false;
                        TextEditor_fadeOut(self, 0.1f);
                        Task_pushStep(state, 7, 0);
                    }
                }
            } else {
                Sound(D_006EF2D0);
                if (self->icon && self->icon[found].name) {
                    self->active = false;
                    TextEditor_fadeOut(self, 0.1f);
                    Task_pushStep(state, 6, 0);
                }
            }
        } else if (self->mode == 5 && (MenuKeys_get(controls, 0) == 5 || input.hit(0x1000))) {
            Sound(D_006EF2C0);
            self->result = 0;
            Task_nextStep(state);
        } else if (self->mode != 4 && self->mode != 5) {
            if (CursorGrid_update(&self->keys, 0, 4, 0)) {
                Sound(D_006EF2E8);
                self->tap = 0;
            }
            if (input.hit(0x400) || input.hit(0x800)) {
                self->cursor = self->cursor - 1;
                if (self->cursor < 0) {
                    self->cursor = 0;
                } else {
                    self->m340 = 0.0f;
                    Sound(D_006EF2E8);
                }
                Forget(self, -1);
            } else if (input.hit(0x2000) || input.hit(0x4000)) {
                self->cursor = self->cursor + 1;
                if (self->cursor > Capacity(self) - 1) {
                    self->cursor = Capacity(self) - 1;
                } else {
                    self->m348 = 0.0f;
                    Sound(D_006EF2E8);
                }
                Forget(self, -1);
            }
            if (MenuKeys_get(controls, 0) == 6) {
                Sound(D_006EF300);
                for (column = self->cursor; column < NAME_SLOTS - 1; column++)
                    if (strcmp(self->text[column], D_00691FC0))
                        break;
                if (column < NAME_SLOTS - 1) {
                    for (column = self->cursor; column < NAME_SLOTS - 1; column++)
                        strcpy(self->text[column], self->text[column + 1]);
                    strcpy(self->text[column], D_00691FC0);
                } else {
                    self->cursor = self->cursor - 1;
                    if (self->cursor < 0) {
                        self->cursor = 0;
                        self->result = 0;
                        Task_nextStep(state);
                    }
                    for (column = self->cursor; column < NAME_SLOTS - 1; column++)
                        strcpy(self->text[column], self->text[column + 1]);
                    strcpy(self->text[column], D_00691FC0);
                }
                TextEditor_updateLabel(self);
                Forget(self, -1);
            } else if (MenuKeys_get(controls, 0) == 5 || input.hit(0x1000)) {
                if (self->mode < 4) {
                    Cell at = *CursorGrid_getPlace(&self->keys);
                    if (tables[self->mode][at.y * 3 + at.x].count > 0) {
                        bool fits = true;
                        if (self->last.c.x != at.x || self->last.c.y != at.y) {
                            if (TextEditor_getLength(self) < Capacity(self)) {
                                if (IS_SET(self->last))
                                    Advance(self);
                                if (self->cursor < Capacity(self) - 1) {
                                    for (column = self->cursor; column < NAME_SLOTS - 1; column++) {
                                        if (strcmp(self->text[column], D_00691FC0)) {
                                            for (column = NAME_SLOTS - 2; column >= 0; column--) {
                                                strcpy(self->text[column + 1], self->text[column]);
                                                if (column == self->cursor)
                                                    break;
                                            }
                                            strcpy(self->text[self->cursor], D_00691FC0);
                                            break;
                                        }
                                    }
                                }
                                self->last.c = at;
                                self->tap = 0;
                            } else {
                                fits = false;
                            }
                        }
                        if (fits) {
                            Sound(D_006EF2C0);
                            strcpy(self->text[self->cursor], tables[self->mode][at.y * 3 + at.x].s[self->tap]);
                            self->tap = self->tap + 1;
                            if (self->tap >= tables[self->mode][at.y * 3 + at.x].count) {
                                if (self->mode == 3)
                                    self->last.c.y = self->last.c.x = -2;
                                self->tap = 0;
                            }
                            TextEditor_updateLabel(self);
                        } else {
                            Sound(D_006EF2D0);
                        }
                    } else if (tables[self->mode][at.y * 3 + at.x].count == -1) {
                        KeyPairs pairs = D_006EF1F0;
                        bool changed = false;
                        for (s32 t = 0; t < 2; t++) {
                            for (s32 k = 0; pairs.p[k].from != -1 && !changed; k++) {
                                s32 n = tables[t][pairs.p[k].from].count;
                                if (pairs.p[k].from == 3)
                                    n = n - 1;
                                for (s32 j = 0; j < n; j++) {
                                    if (!strcmp(self->text[self->cursor], tables[t][pairs.p[k].from].s[j])) {
                                        strcpy(self->text[self->cursor], tables[t][pairs.p[k].to].s[j]);
                                        changed = true;
                                        break;
                                    }
                                }
                            }
                        }
                        if (changed) {
                            Sound(D_006EF2C0);
                            TextEditor_updateLabel(self);
                        } else {
                            Sound(D_006EF2D0);
                        }
                    } else if (tables[self->mode][at.y * 3 + at.x].count == -2) {
                        if (TextEditor_getLength(self) < Capacity(self)) {
                            Sound(D_006EF2C0);
                            if ((self->last.c.x != at.x || self->last.c.y != at.y) && IS_SET(self->last))
                                Advance(self);
                            for (column = self->cursor; column < NAME_SLOTS - 1; column++) {
                                if (strcmp(self->text[column], D_00691FC0)) {
                                    for (column = NAME_SLOTS - 2; column >= 0; column--) {
                                        strcpy(self->text[column + 1], self->text[column]);
                                        if (column == self->cursor)
                                            break;
                                    }
                                    strcpy(self->text[self->cursor], D_00691FC0);
                                    break;
                                }
                            }
                            strcpy(self->text[self->cursor], D_00691FC0);
                            Advance(self);
                            Forget(self, -1);
                            TextEditor_updateLabel(self);
                        } else {
                            Sound(D_006EF2D0);
                        }
                    }
                }
                self->hold = 8.0f;
            }
            self->hold = self->hold - 1.0f;
            Layout_setTextureFrame(self->layouts[MARK_LAYOUT], self->time);
            if (self->end <= self->time)
                self->time = 0.0f;
            else
                self->time = self->time + 1.0f;
        }
        break;
    case 4:
        self->blink = false;
        self->time = self->layouts[BASE_LAYOUT]->header[2] - 1.0f;
        self->end = 0.0f;
        TextEditor_fadeOut(self, 0.25f);
        Task_nextStep(state);
        break;
    case 5:
        FadeOut(self);
        TextEditor_stepFade(self);
        SetOpacity(self->layouts[BASE_LAYOUT], self->opacity);
        SetOpacity(self->layouts[BAR_LAYOUT], self->opacity);
        SetOpacity(self->layouts[GAUGE_LAYOUT], self->opacity);
        if (Layout_getPictureOpacity(self->layouts[MARK_LAYOUT], self->markPart) > 0.0f)
            SetOpacity(self->layouts[MARK_LAYOUT], self->opacity);
        if (self->opacity < 0.1f)
            Release(self->label);
        for (s32 i = 0; i < 5; i++)
            Layout_setPlaceFrame(self->layouts[i], self->time);
        if (Alive(self->sprite))
            PlaceIcon(self);
        if (self->end >= self->time) {
            for (s32 i = 0; i < 5; i++)
                self->dirty[i] = 0;
            Task_setStep(state, 13);
        } else {
            self->time = self->time - 1.0f;
        }
        break;
    case 6:
        Grow(self);
        if (MenuKeys_get(controls, 0) == 5 || MenuKeys_get(controls, 0) == 6) {
            Sound(D_006EF2C0);
            ShowFull(self);
            Forget(self, -1);
            TextEditor_setText(self, D_006EEA18);
            TextEditor_updateLabel(self);
            if (self->icon && !self->icon->code && self->icon->name)
                ShowIcon(self, 0, D_006EF240);
            Task_popStep(state);
        }
        break;
    case 7:
        Grow(self);
        if (MenuKeys_get(controls, 0) == 5 || MenuKeys_get(controls, 0) == 6) {
            Sound(D_006EF2C0);
            Task_setStep(state, 4);
        }
        break;
    case 8:
        self->tap = 0;
        self->active = false;
        self->last.c.y = self->last.c.x = -2;
        TextEditor_fadeOut(self, 0.1f);
        self->fadeTime = 0.0f;
        YesNoMenu_open(&self->choice, self->banks[0], 1, MakeVec4(self->fadeTime, 0.0267857127f, self->fadeTime, self->fadeTime));
        Task_nextStep(state);
        break;
    case 9:
        self->fadeTime = self->fadeTime + 1.0f;
        if (self->fadeTime > self->fadeEnd)
            self->fadeTime = self->fadeEnd;
        Grow(self);
        if (YesNoMenu_update(&self->choice, 0, 0, 1, 0))
            Sound(D_006EF2E8);
        {
            Cell at = *CursorGrid_getPlace(&self->choice);
            if ((MenuKeys_get(controls, 0) == 5 && at.x == 1) || MenuKeys_get(controls, 0) == 6) {
                if (MenuKeys_get(controls, 0) == 5)
                    Sound(D_006EF2C0);
                else
                    Sound(D_006EF300);
                YesNoMenu_close(&self->choice);
                if (self->icon && !self->icon->code && self->icon->name) {
                    ShowFull(self);
                    ShowIcon(self, 0, D_006EF260);
                }
                Task_setStep(state, 3);
            } else if (MenuKeys_get(controls, 0) == 5) {
                Sound(D_006EF2C0);
                YesNoMenu_close(&self->choice);
                Task_setStep(state, 4);
            }
        }
        break;
    case 10:
        screenFade_fromBlack(0.25f);
        Task_setStep(state, 12);
        break;
    case 11:
        screenFade_toBlack(0.25f);
        Task_setStep(state, 12);
        break;
    case 12:
        if (!screenFade_isBusy())
            Task_popStep(state);
        break;
    case 13:
        Release(self->label);
        Release(self->sprite);
        YesNoMenu_close(&self->choice);
        for (s32 i = 0; i < 5; i++) {
            Layout *layout = self->layouts[i];
            if (layout) {
                Layout_clear(layout);
                _ZdlPv(layout);
                self->layouts[i] = 0;
            }
        }
        for (s32 i = 0; i < 2; i++) {
            if (self->loaded[i] != 34) {
                spriteLayers_delete(self->loaded[i]);
                self->loaded[i] = 34;
            }
        }
        TaskList_deleteAll(self);
        return;
    }

    for (s32 i = 0; i < 6; i++) {
        if (i == self->mode && self->active)
            Layout_setPictureTextureFrame(self->layouts[BASE_LAYOUT], self->modeParts[i], 1.0f);
        else
            Layout_setPictureTextureFrame(self->layouts[BASE_LAYOUT], self->modeParts[i], 0.0f);
    }
    for (s32 y = 0; y < 4; y++) {
        for (s32 x = 0; x < 3; x++) {
            Cell at = *CursorGrid_getPlace(&self->keys);
            f32 time = self->mode < 4 ? (f32)(self->mode * 3) : 9.0f;
            if (((x ^ at.x) | (y ^ at.y)) == 0 && self->mode < 4 && self->active) {
                time = time + 1.0f;
                if (self->hold > 0.0f)
                    time = time + 1.0f;
                Layout_setPictureTextureFrame(self->layouts[BASE_LAYOUT], self->keyParts[y * 3 + x], time);
            } else {
                Layout_setPictureTextureFrame(self->layouts[BASE_LAYOUT], self->keyParts[y * 3 + x], time);
            }
        }
    }
#ifdef VERSION_SCPS_15096
    {
        f32 row = 0.089285709f;
        if (self->cursor < 10)
            row = 0.0f;
        f32 x = (f32)(self->cursor % 10) * 0.06640625f + (-0.033203125f);
        row = (row + (-0.0446428545f)) + (1.0f - (f32)self->side) * 0.0446428545f;
        Layout_setOffset(self->layouts[MARK_LAYOUT], x, row);
    }
#else
    if (Alive(self->label)) {
        s32 count = TextEditor_getLength(self);
        bool moved = false;
        f32 x = -34.0f;
        f32 y = -22.0f;
        if (language_isEuropean)
            y = -20.0f;
        if (self->cursor < count) {
            s128 glyph = TextLabel_getLetterBox(SHandle_h2p(self->label), self->cursor);
            if (X(glyph) > 0.0f) {
                x = X(glyph) + x - 128.0f + 41.0f;
                if (language_isEuropean)
                    y = y + Y(glyph) - 64.0f - 4.5f;
                else
                    y = y + Y(glyph) - 64.0f + 10.0f;
                moved = true;
            }
        } else if (count == 0) {
            x = self->offset + x + (f32)(self->cursor % self->lineLength) * letterWidth(self);
            if (language_isEuropean)
                y = y + (1.0f - (f32)self->side) * 16.0f;
            else
                y = y + (1.0f - (f32)self->side) * 20.0f;
            if (self->cursor >= self->lineLength)
                y = y + 40.0f;
            moved = true;
        } else {
            s128 glyph = TextLabel_getLetterBox(SHandle_h2p(self->label), count - 1);
            if (X(glyph) > 0.0f) {
                if (self->cursor >= self->lineLength && self->lineLength >= count) {
                    x = self->offset + x + (f32)(self->cursor - self->lineLength) * letterWidth(self);
                    if (language_isEuropean)
                        y = y + Y(glyph) + W(glyph) - 64.0f + 6.5f;
                    else
                        y = y + Y(glyph) + W(glyph) - 64.0f + 21.0f;
                } else {
                    x = x + (f32)(self->cursor - count) * letterWidth(self);
                    x = x + X(glyph) + Z(glyph) - 128.0f + 41.0f;
                    if (language_isEuropean)
                        y = y + Y(glyph) - 64.0f - 4.5f;
                    else
                        y = y + Y(glyph) - 64.0f + 10.0f;
                }
                moved = true;
            }
        }
        if (!moved) {
            if (self->cursor) {
                x = markPlace(self)[0];
                y = markPlace(self)[1];
            } else {
                x = x + self->offset;
                if (language_isEuropean)
                    y = y + (1.0f - (f32)self->side) * 16.0f;
                else
                    y = y + (1.0f - (f32)self->side) * 20.0f;
            }
        } else {
            markPlace(self)[0].set(x);
            markPlace(self)[1] = y;
        }
        Layout_setOffset(self->layouts[MARK_LAYOUT], x * 0.001953125f, y * 0.002232142724f);
    }
#endif
    if (!self->cursor || !self->blink) {
        self->left = self->left - 0.2f;
        if (self->left < 0.0f)
            self->left = 0.0f;
    } else {
#ifdef VERSION_SCPS_15096
        f32 left = self->left + 0.2f;
        /* matching device: clamp with the scalar minimum before the store. */
        asm("min.s %0,%1,%2" : "=f"(left) : "f"(1.0f), "f"(left));
        self->left = left;
#else
        self->left = self->left + 0.2f;
        if (self->left > 1.0f)
            self->left = 1.0f;
#endif
    }
    Layout_setPictureOpacity(self->layouts[GAUGE_LAYOUT], self->leftParts[0], 0, self->left);
    Layout_setPictureOpacity(self->layouts[GAUGE_LAYOUT], self->leftParts[1], 0, self->left);
    Layout_setPictureOpacity(self->layouts[GAUGE_LAYOUT], self->leftParts[2], 0, self->left);
    if (self->cursor == Capacity(self) - 1 || !self->blink) {
        self->right = self->right - 0.2f;
        if (self->right < 0.0f)
            self->right = 0.0f;
    } else {
        self->right = self->right + 0.2f;
        if (self->right > 1.0f)
            self->right = 1.0f;
    }
    Layout_setPictureOpacity(self->layouts[GAUGE_LAYOUT], self->rightParts[0], 0, self->right);
    Layout_setPictureOpacity(self->layouts[GAUGE_LAYOUT], self->rightParts[1], 0, self->right);
    Layout_setPictureOpacity(self->layouts[GAUGE_LAYOUT], self->rightParts[2], 0, self->right);
    for (s32 i = 0; i < 5; i++) {
        if (self->dirty[i])
            Layout_setFlags(self->layouts[i], 8);
    }
    Layout_setFrame(self->fade, self->fadeTime);
    Layout_setFlags(self->fade, 8);
}
