/* One step of the name entry screen: runs the current state (opening, key input, checking, closing), then highlights the
   selected mode and key, places the cursor behind the entered text and draws the layouts.
   matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations, -mno-check-zero-division leaves out the trap
   after the column division, and -fforce-addr keeps the text addresses in registers. */
#include "common.h"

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

extern "C" u128 func_0044BD80(u128, s32, f32) throw();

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
inline void Lane::operator=(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
/* The lane write expanded in place; func_0044BD80 is the out-of-line copy of the same helper. */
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
extern "C" void func_0035AB88(void *, const char *) throw();
/* matching device: the text member of the union keeps the name copy in order with the loads after it. */
struct Name {
    union {
        char text[32];
        u128 q[2];
    };
    Name(const char *s) { func_0035AB88(this, s); }
    Name(const NameWords &o)
    {
        q[0] = o.q[0];
        q[1] = o.q[1];
    }
};
struct Cell { s32 x, y; };
/* The key pressed last; -1 and -1 stand for none. */
#ifdef VERSION_SCPS_15096
union CellBits { Cell c; };
#define IS_SET(cell) ((cell).c.x != -1 || (cell).c.y != -1)
#else
union CellBits { Cell c; s64 both; };
#define IS_SET(cell) ((cell).both != -1)
#endif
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
struct Grid { u8 pad[0x1C]; };
/* The number of characters the panel has room for. */
#ifdef VERSION_SCPS_15096
enum { NAME_SLOTS = 32 };
#else
enum { NAME_SLOTS = 48 };
#endif
struct Panel {
    u8 pad0[0x238];
    s32 side;
#ifndef VERSION_SCPS_15096
    /* These four members are not in the Japanese version. */
    s32 lineLength; /* characters in a line */
    f32 offset;
    u8 pad244[0xC];
    u128 letterSize;
    f32 pitch;
#endif
    s32 banks[2], loaded[2];
    s32 dirty[5];
    Layout *layouts[5];
    Layout *fade;
    f32 fadeTime, fadeEnd;
    s32 markPart;
    s32 modeParts[6], keyParts[12];
    s32 digitParts[9];
    s32 m318;
    bool blink;
    s32 leftParts[3], rightParts[3];
    f32 left, right;
    f32 m340, m344, m348, m34C;
    s32 result;
    f32 time, end;
    s32 mode, cursor;
#ifndef VERSION_SCPS_15096
    u8 pad364[0xC];
    Vec4 markPlace; /* not in the Japanese version */
#endif
    Grid keys;
    s32 tap;
    CellBits last;
    f32 hold, m3AC;
    char joined[NAME_SLOTS][8]; /* the whole text in one piece, from func_0028E500 */
    char text[NAME_SLOTS][8];
    s32 label, sprite;
    bool active;
    Grid choice __attribute__((aligned(16))); /* the start of a menu object, which holds vectors */
    u8 pad6DC[0x74];
    f32 slide;
    u8 pad754[8];
    Icon *icon;
};
struct State;
struct Controls;

extern "C" {
void _ZdlPv(void *) throw();
s32 strcmp(const char *, const char *) throw();
char *strcpy(char *, const char *) throw();
char *strncpy(char *, const char *, u32) throw();
void func_001E3F70(s32) throw();
s128 func_001E3FD4(s32, u32) throw();
void func_001E744C(s32, s32) throw();
void func_001E7484(s32, s32) throw();
void func_001E7510(s32, v4si) throw();
/* matching device: text buffers and a size are passed here; the definition names other pointer types. */
void func_001E8728(const char *, const char *, char *, s32) throw();
s32 func_001E8BE8(const char *, const char *, const Name &) throw();
/* matching device: the name is passed as a pointer; the definition takes a word. */
s32 func_001E8D68(const char *, const char *) throw();
/* matching device: the object is passed as a word; the definition takes a pointer. */
void func_001F0268(s32) throw();
const Cell *func_00256F00(Grid *) throw();
s32 func_002570A0(Grid *, s32, s32, u8) throw();
s32 func_00257DA0(Grid *, s32, s32, u8, s32) throw();
void func_00257FD8(Grid *, s32, u8, v4si) throw();
void func_002580AC(Grid *) throw();
s32 func_0025B1E0(State *) throw();
void func_0025B208(State *, s32, s32) throw();
void func_0025B284(State *, s32) throw();
void func_0025B2AC(State *) throw();
void func_0025B2E0(State *) throw();
void func_0025B844(Panel *) throw();
s32 func_0026CC60(void) throw();
void func_0026CCF0(f32) throw();
void func_0026CD6C(f32) throw();
void func_00288530(s32) throw();
void func_0028B2E4(Panel *) throw();
void func_0028B4B8(Panel *, f32) throw();
void func_0028B4CC(Panel *, f32) throw();
/* matching device: the result is unused and declared void here; the definition returns f32. */
void func_0028B4F8(Panel *) throw();
void func_0028E3EC(Panel *, const char *) throw();
const char *func_0028E500(Panel *) throw();
s32 func_0028E5E4(Panel *) throw();
/* matching device: the result is unused and declared void here; the definition returns s32. */
void func_00362178(const Name &) throw();
s32 func_003704E8(s32) throw();
s32 func_0037052C(s32) throw();
/* matching device: the result is a button number here; the definition returns a pointer. */
s32 func_0038AA78(Controls *, s32) throw();
void func_0038D4FC(Layout *) throw();
void func_0038D9CC(Layout *, s32) throw();
void func_0038DBF8(Layout *, f32, u8) throw();
void func_0038DC78(Layout *, s32, u8, f32) throw();
f32 func_0038DDF0(Layout *, s32) throw();
void func_0038DE20(Layout *, f32, f32, f32) throw();
void func_0038DEB0(Layout *, s32, u8, f32, f32, f32) throw();
Part *func_0038EBA0(Layout *, s32) throw();
void func_0038EBB8(Layout *, f32, f32) throw();
void func_0038EFC8(Layout *, f32) throw();
void func_0038F10C(Layout *, f32) throw();
void func_0038F560(Layout *, f32) throw();
void func_0038F5D4(Layout *, s32, f32) throw();
extern u8 D_006354D0;
extern Input D_006496F8;
/* The keys of each mode. The later versions choose between two lists by the language. */
#ifdef VERSION_SCPS_15096
extern Key *D_JP_00670AE0[];
#else
extern Key *D_00691FA0[], *D_00691FB0[];
#endif
extern const char D_00691FC0[]; /* an empty place: a space, in the Japanese version a full-width one */
extern Controls D_00699D38;
extern const char D_006EEA18[];
extern const NameWords D_006EF1D0, D_006EF240, D_006EF260;
extern const KeyPairs D_006EF1F0;
extern const char D_006EF280[], D_006EF2A0[], D_006EF2C0[], D_006EF2D0[], D_006EF2E8[], D_006EF300[];
}

static inline void SetOpacity(Layout *layout, f32 value) { func_0038DBF8(layout, value, 0); }
static inline void Sound(const char *name) { func_00362178(Name(name)); }
static inline bool Alive(s32 sprite) { return func_0037052C(sprite) & 0xFF; }
static inline void Release(const s32 &sprite)
{
    if (func_0037052C(sprite) & 0xFF)
        func_001F0268(func_003704E8(sprite));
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
    Part *part = func_0038EBA0(self->layouts[2], self->digitParts[0]);
    s128 at = bits(Add(MakePoint(part->x, part->y), MakeOffset(0.03125f, 0.0513392799f)));
    func_001E7510(func_003704E8(self->sprite), (v4si)at);
}
static inline void ShowIcon(Panel *self, s32 i, const NameWords &font)
{
    Release(self->sprite);
    if (self->icon[i].texture) {
        self->sprite = func_001E8BE8(self->icon[i].texture, self->icon[i].name, Name(font));
        func_001E3F70(func_003704E8(self->sprite));
    } else {
        self->sprite = func_001E8D68(D_006EEA18, self->icon[i].name);
    }
    PlaceIcon(self);
    func_001E744C(func_003704E8(self->sprite), 1);
    func_001E7484(func_003704E8(self->sprite), 1);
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
    func_0028B4F8(self);
    f32 size = self->slide * 0.5f + 0.5f;
    func_0038DE20(self->layouts[0], size, size, size);
    func_0038DE20(self->layouts[2], size, size, size);
    func_0038DE20(self->layouts[3], size, size, size);
    SetOpacity(self->layouts[4], self->slide);
    for (s32 i = 0; i < 9; i++)
        func_0038DEB0(self->layouts[2], self->digitParts[i], 1, 1.0f, 1.0f, 1.0f);
    func_0038DEB0(self->layouts[3], self->m318, 1, 1.0f, 1.0f, 1.0f);
}
static inline void ShowFull(Panel *self)
{
    self->active = true;
    func_0038DE20(self->layouts[0], 1.0f, 1.0f, 1.0f);
    func_0038DE20(self->layouts[2], 1.0f, 1.0f, 1.0f);
    func_0038DE20(self->layouts[3], 1.0f, 1.0f, 1.0f);
    func_0038DBF8(self->layouts[4], 1.0f, 0);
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
extern "C" void func_0028C16C(Panel *self, State *state)
{
#ifdef VERSION_SCPS_15096
    Key *(&tables)[] = D_JP_00670AE0;
#else
    Key **tables = D_006354D0 ? D_00691FB0 : D_00691FA0;
#endif
    Input input;
    input = D_006496F8;
    Controls *controls = &D_00699D38;
    s32 column;
    switch (func_0025B1E0(state)) {
    case 0: {
        self->hold = 0.0f;
        self->active = true;
        self->result = 1;
        self->blink = true;
        self->m3AC = 0.0f;
        self->left = 0.0f;
        self->right = 0.0f;
        f32 closed = self->hold;
        func_0038DBF8(self->layouts[0], closed, 0);
        func_0038DBF8(self->layouts[1], closed, 0);
        func_0038DBF8(self->layouts[3], closed, 0);
        func_0038DBF8(self->layouts[4], closed, 0);
        func_0025B2AC(state);
        break;
    }
    case 1:
        self->end = self->layouts[0]->header[2] - 1.0f;
        self->time = 0.0f;
        for (s32 i = 0; i < 5; i++)
            self->dirty[i] = 1;
        func_0028B4B8(self, 0.25f);
        func_0025B2AC(state);
        break;
    case 2:
        func_0028B4F8(self);
        SetOpacity(self->layouts[0], self->slide);
        SetOpacity(self->layouts[1], self->slide);
        SetOpacity(self->layouts[3], self->slide);
        SetOpacity(self->layouts[4], self->slide);
        if (self->slide > 0.1f)
            func_0028B2E4(self);
        for (s32 i = 0; i < 5; i++)
            func_0038F10C(self->layouts[i], self->time);
        if (Alive(self->sprite))
            PlaceIcon(self);
        if (self->end <= self->time) {
            self->time = 0.0f;
            self->end = self->layouts[4]->header[2];
            func_0028B2E4(self);
            func_0025B2AC(state);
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
                if (D_006354D0)
                    self->mode = 1;
                else
                    self->mode = 2;
#endif
            }
            self->tap = 0;
            if (self->last.c.x != -1)
                self->last.c.y = self->last.c.x = -2;
        }
        if ((self->mode == 4 && (func_0038AA78(controls, 0) == 5 || input.hit(0x1000))) || input.hit(2)) {
            s32 found = 0;
            s32 accepted = 1;
            if (self->icon) {
                const char *entered = func_0028E500(self);
                char code[256];
                for (;; found++) {
                    if (self->icon[found].code) {
                        if (self->icon[found].key)
                            func_001E8728(self->icon[found].key, self->icon[found].code, code, 256);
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
                func_0025B2AC(state);
                if (self->icon && self->icon[found].name) {
                    if (!self->icon[found].code && found > 0) {
                        func_0025B208(state, 8, 0);
                    } else {
                        self->active = false;
                        func_0028B4CC(self, 0.1f);
                        func_0025B208(state, 7, 0);
                    }
                }
            } else {
                Sound(D_006EF2D0);
                if (self->icon && self->icon[found].name) {
                    self->active = false;
                    func_0028B4CC(self, 0.1f);
                    func_0025B208(state, 6, 0);
                }
            }
        } else if (self->mode == 5 && (func_0038AA78(controls, 0) == 5 || input.hit(0x1000))) {
            Sound(D_006EF2C0);
            self->result = 0;
            func_0025B2AC(state);
        } else if (self->mode != 4 && self->mode != 5) {
            if (func_002570A0(&self->keys, 0, 4, 0)) {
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
            if (func_0038AA78(controls, 0) == 6) {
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
                        func_0025B2AC(state);
                    }
                    for (column = self->cursor; column < NAME_SLOTS - 1; column++)
                        strcpy(self->text[column], self->text[column + 1]);
                    strcpy(self->text[column], D_00691FC0);
                }
                func_0028B2E4(self);
                Forget(self, -1);
            } else if (func_0038AA78(controls, 0) == 5 || input.hit(0x1000)) {
                if (self->mode < 4) {
                    Cell at = *func_00256F00(&self->keys);
                    if (tables[self->mode][at.y * 3 + at.x].count > 0) {
                        bool fits = true;
                        if (self->last.c.x != at.x || self->last.c.y != at.y) {
                            if (func_0028E5E4(self) < Capacity(self)) {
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
                            func_0028B2E4(self);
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
                            func_0028B2E4(self);
                        } else {
                            Sound(D_006EF2D0);
                        }
                    } else if (tables[self->mode][at.y * 3 + at.x].count == -2) {
                        if (func_0028E5E4(self) < Capacity(self)) {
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
                            func_0028B2E4(self);
                        } else {
                            Sound(D_006EF2D0);
                        }
                    }
                }
                self->hold = 8.0f;
            }
            self->hold = self->hold - 1.0f;
            func_0038F560(self->layouts[4], self->time);
            if (self->end <= self->time)
                self->time = 0.0f;
            else
                self->time = self->time + 1.0f;
        }
        break;
    case 4:
        self->blink = false;
        self->time = self->layouts[0]->header[2] - 1.0f;
        self->end = 0.0f;
        func_0028B4CC(self, 0.25f);
        func_0025B2AC(state);
        break;
    case 5:
        FadeOut(self);
        func_0028B4F8(self);
        SetOpacity(self->layouts[0], self->slide);
        SetOpacity(self->layouts[1], self->slide);
        SetOpacity(self->layouts[3], self->slide);
        if (func_0038DDF0(self->layouts[4], self->markPart) > 0.0f)
            SetOpacity(self->layouts[4], self->slide);
        if (self->slide < 0.1f)
            Release(self->label);
        for (s32 i = 0; i < 5; i++)
            func_0038F10C(self->layouts[i], self->time);
        if (Alive(self->sprite))
            PlaceIcon(self);
        if (self->end >= self->time) {
            for (s32 i = 0; i < 5; i++)
                self->dirty[i] = 0;
            func_0025B284(state, 13);
        } else {
            self->time = self->time - 1.0f;
        }
        break;
    case 6:
        Grow(self);
        if (func_0038AA78(controls, 0) == 5 || func_0038AA78(controls, 0) == 6) {
            Sound(D_006EF2C0);
            ShowFull(self);
            Forget(self, -1);
            func_0028E3EC(self, D_006EEA18);
            func_0028B2E4(self);
            if (self->icon && !self->icon->code && self->icon->name)
                ShowIcon(self, 0, D_006EF240);
            func_0025B2E0(state);
        }
        break;
    case 7:
        Grow(self);
        if (func_0038AA78(controls, 0) == 5 || func_0038AA78(controls, 0) == 6) {
            Sound(D_006EF2C0);
            func_0025B284(state, 4);
        }
        break;
    case 8:
        self->tap = 0;
        self->active = false;
        self->last.c.y = self->last.c.x = -2;
        func_0028B4CC(self, 0.1f);
        self->fadeTime = 0.0f;
        func_00257FD8(&self->choice, self->banks[0], 1, MakeVec4(self->fadeTime, 0.0267857127f, self->fadeTime, self->fadeTime));
        func_0025B2AC(state);
        break;
    case 9:
        self->fadeTime = self->fadeTime + 1.0f;
        if (self->fadeTime > self->fadeEnd)
            self->fadeTime = self->fadeEnd;
        Grow(self);
        if (func_00257DA0(&self->choice, 0, 0, 1, 0))
            Sound(D_006EF2E8);
        {
            Cell at = *func_00256F00(&self->choice);
            if ((func_0038AA78(controls, 0) == 5 && at.x == 1) || func_0038AA78(controls, 0) == 6) {
                if (func_0038AA78(controls, 0) == 5)
                    Sound(D_006EF2C0);
                else
                    Sound(D_006EF300);
                func_002580AC(&self->choice);
                if (self->icon && !self->icon->code && self->icon->name) {
                    ShowFull(self);
                    ShowIcon(self, 0, D_006EF260);
                }
                func_0025B284(state, 3);
            } else if (func_0038AA78(controls, 0) == 5) {
                Sound(D_006EF2C0);
                func_002580AC(&self->choice);
                func_0025B284(state, 4);
            }
        }
        break;
    case 10:
        func_0026CD6C(0.25f);
        func_0025B284(state, 12);
        break;
    case 11:
        func_0026CCF0(0.25f);
        func_0025B284(state, 12);
        break;
    case 12:
        if (!func_0026CC60())
            func_0025B2E0(state);
        break;
    case 13:
        Release(self->label);
        Release(self->sprite);
        func_002580AC(&self->choice);
        for (s32 i = 0; i < 5; i++) {
            Layout *layout = self->layouts[i];
            if (layout) {
                func_0038D4FC(layout);
                _ZdlPv(layout);
                self->layouts[i] = 0;
            }
        }
        for (s32 i = 0; i < 2; i++) {
            if (self->loaded[i] != 34) {
                func_00288530(self->loaded[i]);
                self->loaded[i] = 34;
            }
        }
        func_0025B844(self);
        return;
    }

    for (s32 i = 0; i < 6; i++) {
        if (i == self->mode && self->active)
            func_0038F5D4(self->layouts[0], self->modeParts[i], 1.0f);
        else
            func_0038F5D4(self->layouts[0], self->modeParts[i], 0.0f);
    }
    for (s32 y = 0; y < 4; y++) {
        for (s32 x = 0; x < 3; x++) {
            Cell at = *func_00256F00(&self->keys);
            f32 time = self->mode < 4 ? (f32)(self->mode * 3) : 9.0f;
            if (((x ^ at.x) | (y ^ at.y)) == 0 && self->mode < 4 && self->active) {
                time = time + 1.0f;
                if (self->hold > 0.0f)
                    time = time + 1.0f;
                func_0038F5D4(self->layouts[0], self->keyParts[y * 3 + x], time);
            } else {
                func_0038F5D4(self->layouts[0], self->keyParts[y * 3 + x], time);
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
        func_0038EBB8(self->layouts[4], x, row);
    }
#else
    if (Alive(self->label)) {
        s32 count = func_0028E5E4(self);
        bool moved = false;
        f32 x = -34.0f;
        f32 y = -22.0f;
        if (D_006354D0)
            y = -20.0f;
        if (self->cursor < count) {
            s128 glyph = func_001E3FD4(func_003704E8(self->label), self->cursor);
            if (X(glyph) > 0.0f) {
                x = X(glyph) + x - 128.0f + 41.0f;
                if (D_006354D0)
                    y = y + Y(glyph) - 64.0f - 4.5f;
                else
                    y = y + Y(glyph) - 64.0f + 10.0f;
                moved = true;
            }
        } else if (count == 0) {
            x = self->offset + x + (f32)(self->cursor % self->lineLength) * (self->pitch * X(self->letterSize));
            if (D_006354D0)
                y = y + (1.0f - (f32)self->side) * 16.0f;
            else
                y = y + (1.0f - (f32)self->side) * 20.0f;
            if (self->cursor >= self->lineLength)
                y = y + 40.0f;
            moved = true;
        } else {
            s128 glyph = func_001E3FD4(func_003704E8(self->label), count - 1);
            if (X(glyph) > 0.0f) {
                if (self->cursor >= self->lineLength && self->lineLength >= count) {
                    x = self->offset + x + (f32)(self->cursor - self->lineLength) * (self->pitch * X(self->letterSize));
                    if (D_006354D0)
                        y = y + Y(glyph) + W(glyph) - 64.0f + 6.5f;
                    else
                        y = y + Y(glyph) + W(glyph) - 64.0f + 21.0f;
                } else {
                    x = x + (f32)(self->cursor - count) * (self->pitch * X(self->letterSize));
                    x = x + X(glyph) + Z(glyph) - 128.0f + 41.0f;
                    if (D_006354D0)
                        y = y + Y(glyph) - 64.0f - 4.5f;
                    else
                        y = y + Y(glyph) - 64.0f + 10.0f;
                }
                moved = true;
            }
        }
        if (!moved) {
            if (self->cursor) {
                x = self->markPlace[0];
                y = self->markPlace[1];
            } else {
                x = x + self->offset;
                if (D_006354D0)
                    y = y + (1.0f - (f32)self->side) * 16.0f;
                else
                    y = y + (1.0f - (f32)self->side) * 20.0f;
            }
        } else {
            self->markPlace[0].set(x);
            self->markPlace[1] = y;
        }
        func_0038EBB8(self->layouts[4], x * 0.001953125f, y * 0.002232142724f);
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
    func_0038DC78(self->layouts[3], self->leftParts[0], 0, self->left);
    func_0038DC78(self->layouts[3], self->leftParts[1], 0, self->left);
    func_0038DC78(self->layouts[3], self->leftParts[2], 0, self->left);
    if (self->cursor == Capacity(self) - 1 || !self->blink) {
        self->right = self->right - 0.2f;
        if (self->right < 0.0f)
            self->right = 0.0f;
    } else {
        self->right = self->right + 0.2f;
        if (self->right > 1.0f)
            self->right = 1.0f;
    }
    func_0038DC78(self->layouts[3], self->rightParts[0], 0, self->right);
    func_0038DC78(self->layouts[3], self->rightParts[1], 0, self->right);
    func_0038DC78(self->layouts[3], self->rightParts[2], 0, self->right);
    for (s32 i = 0; i < 5; i++) {
        if (self->dirty[i])
            func_0038D9CC(self->layouts[i], 8);
    }
    func_0038EFC8(self->fade, self->fadeTime);
    func_0038D9CC(self->fade, 8);
}
