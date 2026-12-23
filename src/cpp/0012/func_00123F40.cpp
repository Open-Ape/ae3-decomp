#include "m2c_ee_packed.h"

/* x, y, z, w from the low lane up. */
static inline s128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

struct Pair { s128 lo, hi; };

/* 32-byte text key, copied as one block. */
struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &o) { *(Pair *)this = *(const Pair *)&o; }
};

/* One studio film, 0x100 bytes. Field names are inferred from the texts they select. */
struct Film {
    s32 id;
    char title[0x40];
    char comment[0x20];
    s16 apes[4];
    u8 pad6C[3];
    s8 kind;
    u8 pad70[10];
    s8 stage;
    u8 pad7B[11];
    s8 score;
};

struct FilmList;
struct Display;

/* Display slots of the film menu; -1 marks a free slot. The draw loops use "array + i" because "array[i]" makes the
   compiler fold the array offset into the loop pointer. */
struct FilmMenu {
    u8 pad[0x24];
    s16 titles[7];
    s16 stages[7];
    s32 mode;
    s32 layer;
    s32 cursor;
    s32 top;
    s16 comment;
    s16 apes[4];
    s16 place;
};

extern "C" {
void *_Znwj(u32);
void func_0038ADB4(Display *);
s32 func_0038AE10(Display *, s32, s32);
void func_0038B048(Display *, s32);
void func_0038B320(Display *, s32, const char *, const char *);
void func_0038B5C0(Display *, s32, const char *, const char *, Name);
void func_0038B9C4(Display *, s32, s32);
void func_0038BC28(Display *, s32, s128);
void func_0038BC98(Display *, s32, s128);
Name Octaword_fromText(const char *);
s32 func_0012FAB8(FilmList *);
Film *func_0012FAC8(FilmList *, s32);
Film *func_0012FB3C(FilmList *);
int sprintf(char *, const char *, ...);

extern Display *D_006A5B08;
extern FilmList *D_006A5AAC;
extern const Name D_006C5DE0, D_006C5E00, D_006C5E20, D_006C5E40, D_006C5E60, D_006C5E80, D_006C5EA0;
}

static inline Display *display()
{
    if (!D_006A5B08) {
        Display *made = (Display *)_Znwj(0x1000);
        func_0038ADB4(made);
        D_006A5B08 = made;
    }
    return D_006A5B08;
}

static inline void Release(Display *panel, s16 &slot)
{
    if (slot != -1) {
        func_0038B048(panel, slot);
        slot = -1;
    }
}

/* Redraws the film list when asked, then the selected film: comment, up to four ape names and where it was made. */
extern "C" void func_00123F40(FilmMenu *self, u8 redraw)
{
    Display *panel = display();
    Film *film;
    if (redraw) {
        for (s32 i = 0; i < 7; i++) {
            Release(panel, self->titles[i]);
            Release(panel, self->stages[i]);
        }
        s32 count = func_0012FAB8(D_006A5AAC) - self->top;
        if (self->mode == 3)
            count = 1;
        if (count >= 7)
            count = 7;
        for (s32 i = 0; i < count; i++) {
            film = func_0012FAC8(D_006A5AAC, self->top + i);
            if (self->mode == 3)
                film = func_0012FB3C(D_006A5AAC);
            if ((film->stage != -1) & (film->kind != 0)) {
                char text[16];
                sprintf(text, "%02d", film->stage + 1);
                *(self->stages + i) = func_0038AE10(panel, 5, self->layer);
                func_0038B320(panel, *(self->stages + i), "monitor", text);
                func_0038BC28(panel, *(self->stages + i), Vec4(0.4f, 0.4f, 0.4f, 0.0f));
                func_0038BC98(panel, *(self->stages + i), Vec4(0.086f, i * 0.08f + 0.25f, 0.0f, 0.0f));
            }
            *(self->titles + i) = func_0038AE10(panel, 5, self->layer);
#ifdef VERSION_SCPS_15096
            if (film->kind >= 10)
                func_0038B320(panel, *(self->titles + i), "monitor", film->title);
            else if (film->kind == 0)
                func_0038B320(panel, *(self->titles + i), "monitor", film->title);
            else if (film->kind == 1)
                func_0038B320(panel, *(self->titles + i), "monitor", film->title);
            else if (film->kind == 2)
                func_0038B320(panel, *(self->titles + i), "monitor", film->title);
            else
                /* "Hason deeta" (damaged data). */
                func_0038B320(panel, *(self->titles + i), "monitor", "\xe7\xa0\xb4\xe6\x90\x8d\xe3\x83\x87\xe3\x83\xbc\xe3\x82\xbf");
#else
            if (film->kind >= 10)
                func_0038B320(panel, *(self->titles + i), "cinema_text", film->title);
            else if (film->kind == 0)
                func_0038B320(panel, *(self->titles + i), "cinema_text", film->title);
            else if (film->kind == 1)
                func_0038B320(panel, *(self->titles + i), "cinema_text", film->title);
            else if (film->kind == 2)
                func_0038B320(panel, *(self->titles + i), "cinema_text", film->title);
            else
                func_0038B5C0(panel, *(self->titles + i), "cinema_text", "cinema_add_002", Octaword_fromText("default"));
#endif
            func_0038BC28(panel, *(self->titles + i), Vec4(0.6f, 0.6f, 0.6f, 0.0f));
            func_0038BC98(panel, *(self->titles + i), Vec4(0.14999999f, i * 0.08f + 0.234f, 0.0f, 0.0f));
        }
    }

    Release(panel, self->comment);
    Release(panel, self->apes[0]);
    Release(panel, self->apes[1]);
    Release(panel, self->apes[2]);
    Release(panel, self->apes[3]);
    Release(panel, self->place);

    s32 index = self->top + self->cursor;
    if (self->mode == 3)
        film = func_0012FB3C(D_006A5AAC);
    else
        film = func_0012FAC8(D_006A5AAC, index);
    self->comment = func_0038AE10(panel, 5, self->layer);
#ifdef VERSION_SCPS_15096
    if (film->kind >= 10)
        func_0038B320(panel, self->comment, "monitor", film->comment);
    else if (film->kind == 0)
        func_0038B320(panel, self->comment, "monitor", film->comment);
    else if (film->kind == 1)
        func_0038B320(panel, self->comment, "monitor", film->comment);
    else if (film->kind == 2)
        func_0038B320(panel, self->comment, "monitor", film->comment);
    else
        func_0038B320(panel, self->comment, "monitor", "\xef\xbc\x8d");
    func_0038BC28(panel, self->comment, Vec4(0.4f, 0.5f, 1.0f, 0.0f));
#else
    if (film->kind >= 10)
        func_0038B320(panel, self->comment, "cinema_text", film->comment);
    else if (film->kind == 0)
        func_0038B5C0(panel, self->comment, "cinema_text", film->comment, Octaword_fromText("default"));
    else if (film->kind == 1)
        func_0038B320(panel, self->comment, "cinema_text", film->comment);
    else if (film->kind == 2)
        func_0038B320(panel, self->comment, "cinema_text", film->comment);
    else
        func_0038B320(panel, self->comment, "cinema_text", "\xef\xbc\x8d");
    func_0038BC28(panel, self->comment, Vec4(0.3f, 0.5f, 1.0f, 0.0f));
#endif
    func_0038BC98(panel, self->comment, Vec4(0.8f, 0.4f, 1.0f, 0.0f));
    func_0038B9C4(panel, self->comment, 1);
    if (self->mode != 3) {
        s32 line = 0;
        for (s32 i = 0; i < 4; i++) {
            if (*(film->apes + i) != -1) {
                *(self->apes + line) = func_0038AE10(panel, 5, self->layer);
                Name text;
                sprintf((char *)&text, "ape_name%d", *(film->apes + i));
                func_0038B5C0(panel, *(self->apes + line), "monkeytext", (const char *)&text, Octaword_fromText("default"));
                func_0038BC28(panel, *(self->apes + line), Vec4(0.5f, 0.5f, 1.0f, 0.0f));
                func_0038BC98(panel, *(self->apes + line), Vec4(0.8f, line * 0.05f + 0.546f, 1.0f, 0.0f));
                func_0038B9C4(panel, *(self->apes + line), 1);
                line++;
            }
        }
    }
    if (self->mode != 3) {
        self->place = func_0038AE10(panel, 5, self->layer);
        if (film->kind >= 10) {
            if (self->mode == 2)
                func_0038B5C0(panel, self->place, "cinema_text", "cinema_save_043", D_006C5DE0);
            else
                func_0038B5C0(panel, self->place, "cinema_text", "cinema_studio_004", D_006C5E00);
        } else if (film->kind == 0) {
            if (film->score >= 20)
                func_0038B5C0(panel, self->place, "cinema_text", "cinema_save_014", D_006C5E20);
            else
                func_0038B5C0(panel, self->place, "cinema_text", "cinema_studio_001", D_006C5E40);
        } else if (film->kind == 1) {
            func_0038B5C0(panel, self->place, "cinema_text", "cinema_studio_002", D_006C5E60);
        } else if (film->kind == 2) {
            func_0038B5C0(panel, self->place, "cinema_text", "cinema_studio_003", D_006C5E80);
        } else {
            func_0038B5C0(panel, self->place, "cinema_text", "cinema_studio_009", D_006C5EA0);
        }
        func_0038BC98(panel, self->place, Vec4(0.14f, 0.818f, 1.0f, 0.0f));
    }
}
