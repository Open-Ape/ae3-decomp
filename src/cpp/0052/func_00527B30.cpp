#include "common.h"
#include "m2c_ee_packed.h"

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

struct Effect {
    u8 pad00[0x10];
    s128 color;
    char name[0x20];
    s32 handle;
    s32 unk44;
    bool unk48, unk49, unk4A, unk4B;
};

struct Screen {
    u8 pad000[0x10];
    s64 savedMode;
    bool a, b;
    s32 state;
    u8 pad020[8];
    Group groups[4];
    u8 pad1A8[8];
    Effect effect;
    Matrix matrix;
};

struct ModeOwner {
    u8 pad00[0x58];
    s64 mode;
};
struct Instance;
struct Reader;

extern "C" {
void func_001E4A64(Instance *, u32, f32, f32, f32, f32, f32);
void func_001E4BC4(Instance *, u32, f32, f32, f32, f32, f32);
void func_001E744C(Instance *, s32);
void func_001E7708(Instance *, s128);
void **func_00252E1C();
s32 func_00252C18(void **);
s32 func_00252B3C(void **, const char *, s32, s32);
void func_0026CC74(u8);
void func_0026DD4C(Reader *, s32) throw();
void func_0026DDC8(Reader *) throw();
void func_0026DF50(Reader *) throw();
void *func_00281870();
/* matching device: the definition returns this address as s32. */
ModeOwner *func_00281994(void *);
bool func_00288498(s32, s32, s32);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
void func_002B43A0(Group *, const char *, const char *, s32);
/* matching device: the definition takes both addresses as s32. */
void func_002B574C(Effect *, const char *);
s32 func_00362178(const Name &);
s32 func_003704E8(s32);
s32 func_0037052C(s32);
void func_0038F560(Group *, f32);
extern void *D_006A3318, *D_006A331C;
extern const Name D_006EFDA0;
extern const char D_006EFDC0[], D_006EFDD8[], D_006EFDE8[], D_006EFDF8[], D_006EFE10[], D_006EFE28[], D_006EFE38[];
}

struct Reader {
    s32 words[4];
    Reader(s32 data) { func_0026DD4C(this, data); }
    ~Reader() { func_0026DDC8(this); }
};

/* Set up the screen: dim the stage, load the four picture groups, choose the first state and start the effect. */
extern "C" void func_00527B30(Screen *self, bool a, bool b, const Matrix *matrix)
{
    bool on = true;
    self->a = a;
    self->b = b;
    self->matrix = *matrix;

    ModeOwner *owner = func_00281994(func_00281870());
    s64 mode = owner->mode;
    owner->mode = 2;
    self->savedMode = mode;
    func_002ABCA0(D_006A3318, 0.0f, 0.03f);
    func_002B8354(D_006A331C, 0.0f, 0.03f);
    func_0026CC74(0);
    {
        void **manager = func_00252E1C();
        Reader reader(func_00252B3C(manager, D_006EFDC0, func_00252C18(manager), 0));
        func_0026DF50(&reader);
    }

    func_00288498(29, 64, 64);
    func_00288498(30, 64, 64);
    func_002B43A0(&self->groups[0], D_006EFDD8, D_006EFDE8, 29);
    func_002B43A0(&self->groups[1], D_006EFDD8, D_006EFDF8, 29);
    func_002B43A0(&self->groups[2], D_006EFDD8, D_006EFE10, 29);
    func_002B43A0(&self->groups[3], D_006EFDD8, D_006EFE28, 29);
    self->groups[0].flags |= 4;
    func_0038F560(&self->groups[0], 2.0f);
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

    func_002B574C(&self->effect, D_006EFE38);
    s128 color = m2c_ee_vec4_bits(0.65f, 0.65f, 0.75f, 0.75f);
    self->effect.color = color;
    if ((u8)func_0037052C(self->effect.handle))
        func_001E7708((Instance *)func_003704E8(self->effect.handle), color);
    self->effect.unk48 = true;
    if ((u8)func_0037052C(self->effect.handle))
        func_001E744C((Instance *)func_003704E8(self->effect.handle), 1);
    self->effect.unk4B = false;
    if ((u8)func_0037052C(self->effect.handle)) {
        Instance *instance = (Instance *)func_003704E8(self->effect.handle);
        func_001E4BC4(instance, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        func_001E4A64(instance, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    Name name = D_006EFDA0;
    func_00362178(name);
}
