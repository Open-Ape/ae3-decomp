#include "common.h"

/* Inferred from the two image buffers, four stat rows and scroll bar. */
struct Image {
    u8 pad[4];
    s32 texture;
    u8 gap[0x0C];
    bool ready;
};
struct Preview {
    u8 pad[0x28];
    void *data;
    s32 texture;
    u8 gap[8];
    s32 x, y, width, height;
    bool active;
    u32 color;
};
struct Info {
    u8 pad[0x44];
    s32 alert, speed, attack, temper, pants;
    u8 pad58[8];
    bool special;
};
struct Panel {
    u8 pad[0x60];
    Preview *preview;
    Image images[2];
    s32 current, next;
    u8 gap[8];
    s32 labels[3];
    bool visible, large, hideAttack;
    s32 id;
    void *source;
    Info *info;
    f32 film, arrow;
    s32 count, index;
};
struct Point { f32 x, y; };

extern "C" {
extern s32 D_00635480, D_00635470;
extern u32 D_006496FC;
extern s32 D_0072B998[];
extern Point D_0072B9B8[];
s32 func_0037052C(s32);
s32 func_003704E8(s32);
f32 func_001E74AC(s32, f32);
void func_00319B50(Image *);
/* matching device: the last value is a word here; the definition takes a byte. */
void func_0031A7D8(s32, s32, s32, u32, s32, s32, s32);
void func_0031A600(s32, s32, s32, s32, s32, u32, s32, s32, s32);
void func_002B49C8(Panel *, const char *, f32);
void func_002B4FB8(Panel *, const char *, f32, f32);
s32 func_0025BA90(Info *);
/* matching device: the name is passed here; the definition takes only the panel. */
void func_002B44C4(Panel *, const char *);
/* matching device: the name is passed here; the definition takes only the panel. */
void func_002B450C(Panel *, const char *);
void func_002B5158(Panel *, const char *, f32, f32, f32, f32);
s32 snprintf(char *, u32, const char *, ...);
void func_002B4904(Panel *, const char *, f32);
void func_002B5248(Panel *);
void func_002B4B68(Panel *, const char *, f32);
void func_002B4C38(Panel *, const char *, f32, f32);
void func_002B4D0C(Panel *, const char *, f32, f32);
s32 sprintf(char *, const char *, ...);
/* matching device: the path is a pointer here; the definition takes a word. */
void func_002852C0(const char *);
}

static inline void label(Panel *s, s32 i)
{
    if (func_0037052C(s->labels[i]) & 0xFF) {
        s32 item = func_003704E8(s->labels[i]);
        func_001E74AC(item, s->visible ? 1.0f : 0.0f);
    }
}

static inline void hide(Panel *s, s32 i)
{
    if (func_0037052C(s->labels[i]) & 0xFF)
        func_001E74AC(func_003704E8(s->labels[i]), 0.0f);
}

static inline Image &image(Panel *s, s32 idx)
{
    return s->images[idx];
}

/* matching device: a counter with a constructor puts its reset before the low half of the row name's address. */
struct Counter {
    s32 value;
    Counter() : value(0) {}
};

/* Shows the first `rating` of the five marks of a row. The name buffer belongs to the caller. */
#define DRAW_ROW(panel, key, rating) do {     const char *prefix = (key);     s32 value = (rating);     Counter mark;     do {         snprintf(name, sizeof(name), "%s%d", prefix, mark.value);         func_002B4904(panel, name, mark.value < value ? 1.0f : 0.0f);         ++mark.value;     } while (mark.value < 5); } while (0)

extern "C" void func_005331A0(Panel *s)
{
    char name[32];
    char path[256];
    label(s, 0);
    label(s, 1);
    label(s, 2);
    func_00319B50(&s->images[0]);
    func_00319B50(&s->images[1]);
    if (s->current != s->next && image(s, s->next).ready) {
        s->current = s->next;
        s->preview->active = true;
    }
    if (!s->visible)
        return;
    if (image(s, s->current).ready) {
#ifndef VERSION_SCPS_15096
        bool standard = D_00635480 == 0;
#endif
        if (s->large) {
#ifdef VERSION_SCPS_15096
            Preview *p = s->preview;
            p->x = 0x7000;
            p->y = 0x7200;
            p->width = 0x2000;
            p->height = 0x1C00;
#else
            u32 height = standard ? 448 : 512;
            Preview *p = s->preview;
            p->x = 0x7000;
            p->y = (2048 - height / 2) << 4;
            p->width = 0x2000;
            p->height = height << 4;
#endif
            hide(s, 0);
            hide(s, 1);
            hide(s, 2);
        } else {
#ifdef VERSION_SCPS_15096
            Preview *p = s->preview;
            p->x = 0x7A00;
            p->y = 0x78C0;
            p->width = 0xC00;
            p->height = 0xA80;
#else
            u32 height = standard ? 168 : 192;
            Preview *p = s->preview;
            p->y = (2048 - height / 2 - (standard ? 32 : 36)) << 4;
            p->x = 0x7A00;
            p->width = 0xC00;
            p->height = height << 4;
#endif
        }
        func_0031A7D8(image(s, s->current).texture, 0x7000, 0x7200, 0x80808080, 0, 1, 0);
        Preview *p = s->preview;
        if (p->data)
            func_0031A600(p->texture, p->x, p->y, p->width, p->height, p->color, -1, 14, 0);
    }
    if (s->info) {
        func_002B49C8(s, "pants", D_0072B998[s->info->pants]);
        func_002B4FB8(s, "pants", -0.06f, 0.0f);
        func_002B4FB8(s, "kougeki_spec", -0.05f, 0.0f);
        s32 attack = func_0025BA90(s->info);
        if (s->hideAttack) {
            func_002B44C4(s, "kougeki_spec");
        } else {
            func_002B450C(s, "kougeki_spec");
            f32 x = D_0072B9B8[attack].x;
            f32 y = D_0072B9B8[attack].y;
            func_002B5158(s, "kougeki_spec", x, y, x + 0.25f, y + 0.166667f);
        }
        if (s->info->special)
            func_002B450C(s, "sayaka");
        else
            func_002B44C4(s, "sayaka");
        func_002B44C4(s, "saru");
        DRAW_ROW(s, "s_keikai_", s->info->alert);
        DRAW_ROW(s, "s_subayasa_", s->info->speed);
        DRAW_ROW(s, "s_kougeki_", s->info->attack);
        DRAW_ROW(s, "s_tanki_", s->info->temper);
    }

    func_002B5248(s);
    func_002B49C8(s, "film", s->film);
    func_002B4B68(s, "arrow", s->arrow);
    func_002B4C38(s, "scroll_anim", 0.5f, 0.0f);
    f32 size = 1.0f;
    f32 pos = 0.0f;
    if (s->count) {
        size = 1.0f / s->count;
        pos = (f32)s->index / s->count;
    }
    func_002B4D0C(s, "scroll_anim", 1.0f, size);
    func_002B4FB8(s, "scroll_anim", -0.001f, pos * 0.3125f);
    if (!D_00635470 && (D_006496FC & 0x8000)) {
        sprintf(path, "capture/bookshot/%03d%c", s->id, s->large ? 'z' : 'i');
        func_002852C0(path);
    }
}
