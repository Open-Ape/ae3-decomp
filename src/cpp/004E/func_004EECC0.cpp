#include "common.h"

/* Layout inferred from the stage comparisons, texture name and sprite stores. */
union Name {
    char text[32];
    s128 halves[2];
};

struct Sprite {
    s32 id;
    u32 flags;
    u8 gap[0x44 - 8];
    f32 ox, oy, rx, ry, rz, pivotX, pivotY;
    u16 width, height;
    f32 u0, v0, u1, v1;
    u32 colors[4];
    u8 layer, mode;
};

struct Background {
    Sprite *sprite;
    s32 index;
    Name name;
    s32 file;
    char filename[32];
};

extern "C" {
int strcmp(const char *, const char *);
int sprintf(char *, const char *, ...);
void **func_00252E1C();
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
void *func_0028A31C();
s32 func_0028A3D0(void *, const char *, s32, s32);
s32 func_002885D8(s32, const char *);
s32 func_00288684(s32, const char *);
Sprite *func_002886C0(s32);
void func_00288AB0(Sprite *, s32, s32, s32);
void func_00288BD4(Sprite *, s32, u8);
void func_002889A8(Sprite *, f32, f32, f32, f32);

extern const Name D_006E6540, D_006E6560, D_006E6580, D_006E65A0;
extern const Name D_006E65C0, D_006E65E0, D_006E6600, D_006E6620;
extern const Name D_006E6640, D_006E6660, D_006E6680, D_006E66A0;
extern const Name D_006E66C0, D_006E66E0, D_006E6700, D_006E6720;
extern const Name D_006E6740, D_006E6760, D_006E6780, D_006E67A0;
extern const Name D_006E67C0, D_006E67E0, D_006E6800, D_006E6820;
extern const Name D_006E6840, D_006E6860, D_006E6880, D_006E68A0;
extern const Name D_006E68C0;

extern const char D_006E6218[], D_006E6220[], D_006E6228[], D_006E6230[];
extern const char D_006E6238[], D_006E6240[], D_006E6248[], D_006E68E0[];
extern const char D_006E68E8[], D_006E68F0[], D_006E6908[], D_006E6928[];
extern const char D_006E6930[], D_006E6948[], D_006E6960[], D_006E6970[];
extern const char D_006E6988[], D_006E6990[], D_006E69B0[], D_006E69C0[];
extern const char D_006E69D8[], D_006E69E0[], D_006E6A00[], D_006E6A08[];
extern const char D_006E6A20[], D_006E6A28[], D_006E6A40[], D_006E6A58[];
extern const char D_006E6A68[], D_006E6A80[], D_006E6A88[], D_006E6AA8[];
extern const char D_006E6AC0[], D_006E6AD0[], D_006E6AE8[], D_006E6AF0[];
extern const char D_006E6B10[], D_006E6B18[], D_006E6B30[], D_006E6B48[];
extern const char D_006E6B50[], D_006E6B68[], D_006E6B70[], D_006E6B88[];
extern const char D_006E6B90[], D_006E6BA8[], D_006E6BC0[], D_006E6BC8[];
extern const char D_006E6BE0[], D_006E6BE8[], D_006E6C00[], D_006E6C18[];
extern const char D_006E6C20[], D_006E6C38[], D_006E6C50[], D_006E6C70[];
extern const char D_006E6C88[];
}

extern "C" void func_004EECC0(Background *self, const Name &stage)
{
    Name local;
    /* matching device: keep the stage pointer in s0 for the second quadword. */
    register const Name *source asm("s0") = &stage;
    local.halves[0] = stage.halves[0];
    local.halves[1] = source->halves[1];
    /* matching device: chained assignment preserves the temporary name copy. */
    Name selected;
    char path[128];
    /* The last two entries both compare the same stage name. */
    if (strcmp(D_006E68E0, local.text) == 0) {
        sprintf(self->filename, D_006E68F0);
        self->name = selected = D_006E6540;
    } else if (strcmp(D_006E68E8, local.text) == 0) {
        sprintf(self->filename, D_006E6930);
        self->name = selected = D_006E6560;
    } else if (strcmp(D_006E6928, local.text) == 0) {
        sprintf(self->filename, D_006E6948);
        self->name = selected = D_006E6580;
    } else if (strcmp(D_006E6218, local.text) == 0) {
        sprintf(self->filename, D_006E6970);
        self->name = selected = D_006E65A0;
    } else if (strcmp(D_006E6960, local.text) == 0) {
        sprintf(self->filename, D_006E6990);
        self->name = selected = D_006E65C0;
    } else if (strcmp(D_006E6988, local.text) == 0) {
        sprintf(self->filename, D_006E69C0);
        self->name = selected = D_006E65E0;
    } else if (strcmp(D_006E69B0, local.text) == 0) {
        sprintf(self->filename, D_006E69E0);
        self->name = selected = D_006E6600;
    } else if (strcmp(D_006E69D8, local.text) == 0) {
        sprintf(self->filename, D_006E6A08);
        self->name = selected = D_006E6620;
    } else if (strcmp(D_006E6A00, local.text) == 0) {
        sprintf(self->filename, D_006E6A28);
        self->name = selected = D_006E6640;
    } else if (strcmp(D_006E6A20, local.text) == 0) {
        sprintf(self->filename, D_006E6A40);
        self->name = selected = D_006E6660;
    } else if (strcmp(D_006E6220, local.text) == 0) {
        sprintf(self->filename, D_006E6A68);
        self->name = selected = D_006E6680;
    } else if (strcmp(D_006E6A58, local.text) == 0) {
        sprintf(self->filename, D_006E6A88);
        self->name = selected = D_006E66A0;
    } else if (strcmp(D_006E6A80, local.text) == 0) {
        sprintf(self->filename, D_006E6AA8);
        self->name = selected = D_006E66C0;
    } else if (strcmp(D_006E6228, local.text) == 0) {
        sprintf(self->filename, D_006E6AD0);
        self->name = selected = D_006E66E0;
    } else if (strcmp(D_006E6AC0, local.text) == 0) {
        sprintf(self->filename, D_006E6AF0);
        self->name = selected = D_006E6700;
    } else if (strcmp(D_006E6AE8, local.text) == 0) {
        sprintf(self->filename, D_006E6B18);
        self->name = selected = D_006E6720;
    } else if (strcmp(D_006E6B10, local.text) == 0) {
        sprintf(self->filename, D_006E6B30);
        self->name = selected = D_006E6740;
    } else if (strcmp(D_006E6230, local.text) == 0) {
        sprintf(self->filename, D_006E6B50);
        self->name = selected = D_006E6760;
    } else if (strcmp(D_006E6B48, local.text) == 0) {
        sprintf(self->filename, D_006E6B70);
        self->name = selected = D_006E6780;
    } else if (strcmp(D_006E6B68, local.text) == 0) {
        sprintf(self->filename, D_006E6B90);
        self->name = selected = D_006E67A0;
    } else if (strcmp(D_006E6B88, local.text) == 0) {
        sprintf(self->filename, D_006E6BA8);
        self->name = selected = D_006E67C0;
    } else if (strcmp(D_006E6238, local.text) == 0) {
        sprintf(self->filename, D_006E6BC8);
        self->name = selected = D_006E67E0;
    } else if (strcmp(D_006E6BC0, local.text) == 0) {
        sprintf(self->filename, D_006E6BE8);
        self->name = selected = D_006E6800;
    } else if (strcmp(D_006E6BE0, local.text) == 0) {
        sprintf(self->filename, D_006E6C00);
        self->name = selected = D_006E6820;
    } else if (strcmp(D_006E6240, local.text) == 0) {
        sprintf(self->filename, D_006E6C20);
        self->name = selected = D_006E6840;
    } else if (strcmp(D_006E6C18, local.text) == 0) {
        sprintf(self->filename, D_006E6C38);
        self->name = selected = D_006E6860;
    } else if (strcmp(D_006E6248, local.text) == 0) {
        sprintf(self->filename, D_006E6C50);
        self->name = selected = D_006E6880;
    } else if (strcmp(D_006E6248, local.text) == 0) {
        sprintf(self->filename, D_006E6C88);
        self->name = selected = D_006E68A0;
    } else {
        sprintf(self->filename, D_006E6C70);
        /* matching device: keep s0 live through the final pair of comparisons. */
        asm("" : : "r"(source));
        self->name = selected = D_006E68C0;
    }

    void **table = func_00252E1C();
    sprintf(path, D_006E6908, self->filename);
    self->file = func_00252B3C(table, path, func_00252C18(table), 0);
    func_0028A3D0(func_0028A31C(), self->name.text, self->file, 0);
    func_002885D8(17, self->name.text);
    self->index = func_00288684(17, self->name.text);
    self->sprite = func_002886C0(17);
    func_00288AB0(self->sprite, self->index, -1, -1);
    Sprite *s = self->sprite;
    s->flags &= ~14;
    func_00288BD4(s, 3, 1);
    self->sprite->mode = 5;
    self->sprite->layer = 0;
    Sprite *center = self->sprite;
    center->ox = 0.5f;
    center->oy = 0.5f;
    center->pivotX = 0.5f;
    center->pivotY = 0.5f;
    f32 zero = 0.0f, one = 1.0f;
    func_002889A8(center, zero, zero, one, one);
    Sprite *uv = self->sprite;
    uv->u0 = zero;
    uv->v0 = zero;
    uv->u1 = one;
    uv->v1 = one;
}
