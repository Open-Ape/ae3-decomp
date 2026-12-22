/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 is the VU constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name;
struct Calendar;
struct Matrix;

struct Step {
    virtual ~Step();
};

/* An animated picture; the names of its fields follow the calls that fill them in. */
struct Anim {
    virtual ~Anim();
    virtual void update();
    s32 flags;
    u8 pad08[8];
    f32 x, y;
    u8 pad18[0xC];
    f32 width;
    u8 pad28[4];
    f32 height;
    u8 pad30[0x14];
    f32 pivotX, pivotY;
    u8 pad4C[0x18];
    f32 left, top, right, bottom;
    u8 pad74[0x14];
    s32 tile;
};

struct Place { s32 picture; f32 x, y; };
struct Pad { s32 state, held; u8 pad08[8]; f32 rightX, rightY; };
struct Person { u8 pad[0x40]; s32 index; u8 pad44[0x2C]; };
struct People { s32 unk0; Person *list; };
struct Album { u8 pad[0xCC]; u8 seen[1]; };
struct Model { u8 pad[0xFC]; void *motion; };
struct Voice;
struct Item;

extern "C" {
u32 func_0025B1E0(Step *);
void func_0025B208(Step *, s32, s32);
void func_0025B284(Step *, s32);
void func_0025B2AC(Step *);
void func_0025B2E0(Step *);
/* matching device: the definition does not name the second argument. */
Step *func_0025B758(void *, const char *);
s32 func_0026CC60(void);
void func_0026CCF0(f32);
void func_0026CD6C(f32);
bool func_00288498(s32, s32, s32);
void func_00288530(s32);
/* matching device: the definition does not name the second argument. */
s32 func_002885D8(s32, const char *);
Anim *func_002886C0(s32);
void func_00288AB0(Anim *, s32, s32, s32);
void func_00288BD4(Anim *, s32, u8);
void func_0020050C(void *, s32, s32, const char *, f32, f32, f32, f32, s32);
void func_00202488(void *, f32, f32);
void func_0035AB88(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void func_00362178(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 func_00362A4C(const char *, s32);
void func_00362C1C(s32);
/* matching device: the unused s32 result is dropped. */
void func_00362C94(s32);
/* matching device: the unused s32 result is dropped. */
void func_00362D14(s32, u8);
/* matching device: the handle is s32 here and a pointer in the definition. */
void func_00362DA4(s32, f32);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 func_0038AA78(void *, s32);
Anim *func_004D105C(s32);
void func_002586B8(Anim *, s128, s128);
void func_002586C4(Anim *, s128, s128);
void func_00258700(Anim *, s32, s128);
void func_00258710(Anim *, s32, s32, s128);
void func_0025872C(Anim *, s32, s32, s128);
void func_00258758(Anim *, s32);
void func_00258994(Anim *, s32, s32);
Person *func_0025C2FC(People *, s32, s32, s32 *);
s32 func_0025D6A4(void *, s32);
s32 func_0025D878(void *, s32, u8);
void func_0025D738(void *, s32);
Model *func_0025DA0C(void *, s32, const Name &);
Model *func_0025DBB4(void *, s32);
/* matching device: the unused result keeps the order of the two loads before the call. */
s32 func_0026B4A0(Model *);
void func_0026AFD8(Model *, const Name &, const Name &);
void func_002540E4(void *, s128, s128, s128, f32);
void func_00267F8C(Model *, const Matrix *);
void func_0025AB24(Voice *, f32, f32);
/* matching device: the validity flag is tested as a byte. */
s32 func_0037052C(s32);
Item *func_003704E8(s32);
void func_001F0268(Item *);
s32 func_001E8D68(const char *, const char *);
void func_001E744C(Item *, s32);
void func_001E7484(Item *, s32);
void func_001E7490(Item *, s32);
void func_001E3F58(Item *, s32);
#ifdef VERSION_SCPS_15096
void func_001E7614(Item *, s128);
#else
void func_001E7510(Item *, s128);
#endif
void func_001E7708(Item *, s128);
void func_001F792C(Calendar *);
void func_001F7964(Calendar *);
void func_001F7A90(Calendar *, s32, s32, s32);
s32 func_001F7C88(const Calendar *, const Calendar *);
void func_001F7CCC(Calendar *, s32);
s32 sprintf(char *, const char *, ...);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044BD80(s128, s32, f32);
f32 func_0036DA14(f32); /* sine */
f32 func_0036DBF4(f32); /* cosine */
void func_00441F40(Matrix *);
/* matching device: the unused result keeps the order of the stores after the call. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);

extern u8 D_00699D38[];
extern Pad D_006496F8;
extern Place D_00647710[];
extern s32 D_006477D0[];
extern s32 D_00647538;
extern void *D_0064943C;
extern People *D_0064968C;
extern Album D_00649910;
extern s32 D_00635470;
extern f32 D_00635484; /* frame rate */
extern s32 D_00649DC4; /* screen height */
extern s32 D_00649DC8;
extern const char D_006DDB30[], D_006DDC88[], D_006DDCC0[], D_006DDCF8[], D_006DDD00[], D_006DDD40[], D_006DDD68[];
extern const char D_006DDD98[], D_006DDE60[], D_006DDE70[], D_006DDE78[], D_006DDE88[], D_006DDE90[], D_006DDE98[];
extern const char D_006DDEA8[], D_006DDEB0[], D_006DDEC0[], D_006DDED0[], D_006DDEE0[], D_006DDEF0[], D_006DDF00[];
extern const char D_006DDF10[], D_006DDF28[], D_006DDF38[];
}

struct Name {
    s128 a, b;
    Name(const Name &n) { a = n.a; b = n.b; }
    Name() {}
    Name &set(const char *text) { func_0035AB88(this, text); return *this; }
    char *text() { return (char *)this; }
    Name(const char *text) { func_0035AB88(this, text); }
};
extern "C" const Name D_006DDE20, D_006DDE40;
/* matching device: a separate type for the animation name keeps its stack slot apart from the other names. */
struct ClipName { s32 words[8]; } __attribute__((aligned(16)));
extern "C" ClipName func_0025D910(void *, s32, s32);
extern "C" void func_0023C3D8(void *, const ClipName &);
/* matching device: the name is a reference here and a value in the definition; both pass its address. */
extern "C" s32 func_001E8BE8(const char *, const char *, const Name &);

static inline s128 vec(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* A component of a vector: read by shifting it down, written through the setter. */
struct Vec4;
struct Component {
    Vec4 *const vector;
    const s32 index;
    Component(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32) const;
    void set(f32) const;
};
struct Vec4 {
    s128 q;
    Vec4() {}
    Vec4(s128 v) { q = v; }
    Component operator[](s32 i) { return Component(this, i); }
};

inline Component::operator f32() const
{
    s128 shifted;
    f32 value;
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->q));
    /* matching device: move the low word to a float register. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

inline void Component::operator=(f32 value) const
{
    vector->q = func_0044BD80(vector->q, index, value);
}

/* Replaces one word of a vector without a call. */
static inline s128 setWord(s128 v, s32 index, f32 value)
{
    s128 mask = 0xFFFFFFFF, word;
    /* matching device: only the low 32 bits of the value are defined. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the value and the mask to the selected word. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - index * 4));
    mask = (s128)__builtin_mips5900_pnor((m2c_ee_v2di)mask, (m2c_ee_v2di)(s128)0);
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((m2c_ee_v2di)v, (m2c_ee_v2di)mask), (m2c_ee_v2di)word);
}

inline void Component::set(f32 value) const
{
    vector->q = setWord(vector->q, index, value);
}

/* The same read as the operator above, for the roll angle. */
static inline f32 rollOf(Vec4 *vector, s32 index)
{
    Component component(vector, index);
    s128 shifted;
    f32 value;
    s32 bytes = index * 4;
    /* matching device: a barrier keeps the byte count in its own register. */
    asm("" : "+r"(bytes));
    /* matching device: keep the three delay nops before mtsab and extract the selected word with qfsrv. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(bytes), "r"(vector->q));
    /* matching device: move the low word to a float register. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

struct Matrix {
    s128 r[4];
    Matrix() { func_00441F40(this); }
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
    Matrix &operator=(const Matrix &m)
    {
        r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3];
        return *this;
    }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix scaling(s128 v)
{
    Matrix m;
    Vec s = (Vec)v;
    m.r[0] = (s128)__builtin_mips5900_vsub(14, s, s, s);
    m.r[1] = (s128)__builtin_mips5900_vsub(13, s, s, s);
    m.r[2] = (s128)__builtin_mips5900_vsub(11, s, s, s);
    m.r[3] = (s128)unit;
    return Matrix(m);
}

static inline Matrix rotationX(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = vec(1.0f, 0.0f, 0.0f, 0.0f), y = func_0044BD3C(0.0f, c, s, 0.0f), z = func_0044BD3C(0.0f, -s, c, 0.0f),
         w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = x;
    m.r[1] = y;
    m.r[2] = z;
    m.r[3] = w;
    return Matrix(m);
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = vec(c, 0.0f, -s, 0.0f), y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f), z = func_0044BD3C(s, 0.0f, c, 0.0f),
         w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = x;
    m.r[1] = y;
    m.r[2] = z;
    m.r[3] = w;
    return Matrix(m);
}

static inline Matrix rotationZ(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = vec(c, s, 0.0f, 0.0f), y = func_0044BD3C(-s, c, 0.0f, 0.0f), z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f),
         w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = x;
    m.r[1] = y;
    m.r[2] = z;
    m.r[3] = w;
    return Matrix(m);
}

static inline Matrix translation(s128 offset)
{
    Matrix m;
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 z = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(z, 0);
    s128 x = m2c_ee_prot3w(y);
    z = m2c_ee_prot3w(x);
    m.r[3] = (s128)w;
    m.r[1] = y;
    m.r[0] = x;
    m.r[2] = z;
    return Matrix(m);
}

struct Date { s32 year, month, day, hour, minute, second, weekday; };
struct Calendar : Date {
    Calendar() { func_001F792C(this); }
    ~Calendar() { func_001F7964(this); }
};

/* A streamed voice line. */
struct Voice {
    u8 pad00[0x10];
    Name name;
    s32 handle;
    bool playing;
    f32 volume;
    u8 pad3C[8];
    bool fading;

    void close()
    {
        if ((u8)func_0037052C(handle)) {
            func_00362D14(handle, 0);
            func_00362C1C(handle);
            name = Name(D_006DDCF8);
        }
        playing = false;
    }
    void open(const char *text)
    {
        close();
        fading = false;
        name = Name(text);
        handle = func_00362A4C(text, 1);
        volume = 1.0f;
    }
    void play()
    {
        func_00362C94(handle);
        func_00362DA4(handle, volume);
        playing = true;
    }
};

static inline void lookAt(void *camera, s128 target, s128 up, s128 eye, f32 roll)
{
    func_002540E4(camera, eye, target, up, roll);
}

/* matching device: the EE minimum, maximum and absolute value instructions, one each. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 absolute(f32 a)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(a));
    return r;
}

/* Pictures are drawn for a screen of 448 lines. */
static inline void fitHeight(Anim *s)
{
#ifndef VERSION_SCPS_15096
    f32 height = D_00649DC4;
    s->width = s->width * height * (1.0f / 448.0f);
    s->height = s->height * height * (1.0f / 448.0f);
#endif
}

static inline void setUv(Anim *s, f32 left, f32 top, f32 right, f32 bottom)
{
    s->left = left;
    s->top = top;
    s->right = right;
    s->bottom = bottom;
}

static inline void setPosition(Anim *s, f32 x, f32 y)
{
    s->x = x;
    s->y = y;
}

static inline void setPivot(Anim *s, f32 x, f32 y)
{
    s->pivotX = x;
    s->pivotY = y;
}

static inline void playSound(const Name &name) { func_00362178(name); }

#define RELEASE(text) \
    if ((u8)func_0037052C(text)) \
        func_001F0268(func_003704E8(text))

enum { DAYS = 0x16E };

/* The fortune page. Layout shared with func_001FE970 and func_001FEE18. */
struct Obj {
    u8 pad0[0x238];
    s16 fortunes[4][DAYS]; /* spot, love, item and luck text of each day */
    u8 padDA8[0x12B8 - 0xDA8];
    void *models;
    s32 f12BC;
    Date selected;
    s32 f12DC;
    Voice *voice;
    u8 pad12E4[0x131C - 0x12E4];
    s32 labels[31], texts[31];
    Anim *details[31];
    u8 pad1490[0x14F0 - 0x1490];
    Anim *arrows[2];
    u8 pad14F8[0x1520 - 0x14F8];
    s32 shownPerson, shownModel, nextPerson, nextModel;
    Date date;
    Anim *hearts[5];
    Vec4 rotation;
    Person *person;

    void TodayResult(Step *) __asm__("func_002006C4");
};
extern "C" void func_001FEE18(Obj *, u32, Date *);

/* Finds the person born on the current day; one already in the album comes first. */
/* matching device: a macro, so that both searches use the same cursor variable. */
#define FIND_PERSON() \
    person = 0; \
    cursor = 0; \
    for (;;) { \
        Person *found = func_0025C2FC(D_0064968C, date.month, date.day, &cursor); \
        if (!found) \
            break; \
        if (!person || D_00649910.seen[found->index]) \
            person = found; \
    }

/* The result page of the daily fortune: texts, lucky hearts and a model that turns with the right stick. */
void Obj::TodayResult(Step *step)
{
    void *keys = D_00699D38;
    s32 cursor;
    switch (func_0025B1E0(step)) {
    case 0: {
        s32 place = 1;
        s32 left = 1;
        func_00288498(4, 0x10, 0x80);
        func_002885D8(4, D_006DDE60);
        func_002885D8(4, D_006DDE70);
        func_002885D8(4, D_006DDE78);
        func_002885D8(4, D_006DDD00);
        func_002885D8(4, D_006DDE88);
        func_002885D8(4, D_006DDE90);
        func_002885D8(4, D_006DDE98);
        func_002885D8(4, D_006DDD40);
        {
            Anim *title = func_002886C0(4);
            setPosition(title, D_00647710[0].x, D_00647710[0].y);
            func_00288AB0(title, D_00647710[0].picture, -1, -1);
            fitHeight(title);
            title->flags &= ~2;
            func_00288BD4(title, 0, 1);
        }
        for (; left >= 0; --left) {
            func_002886C0(4);
            func_0020050C(this, 4, 0, D_006DDE70, D_00647710[place].x, D_00647710[place].y, 448.0f, 40.0f, 1);
            ++place;
        }
        for (s32 i = 0; i < 4; ++i) {
            Anim *s = func_002886C0(4);
            func_00288AB0(s, D_00647710[place].picture, 0xA4, 0x14);
            fitHeight(s);
            s->flags &= ~2;
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            func_00288BD4(s, 0, 1);
#ifdef VERSION_SCPS_15096
            setUv(s, 0.0f, i * 0.25f + 0.01f, 1.0f, (i + 1.0f) * 0.25f);
#else
            setUv(s, 0.0f, i * 0.25f + 0.02f, 1.0f, (i + 1.0f) * 0.25f - 0.01f);
#endif
            if (i < 3)
                func_0020050C(this, 4, 0, D_006DDE70, D_00647710[place].x, D_00647710[place].y + 0.04687499627f, 224.0f,
                              40.0f, 1);
            ++place;
            /* matching device: a barrier keeps the number of rows unknown to the loop optimizer. */
            asm("" : "+r"(i));
        }
        for (s32 i = 0; i < 5; ++i, ++place) {
            Anim *s = func_002886C0(4);
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            func_00288AB0(s, D_00647710[place].picture, 0x10, 0x10);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            hearts[i] = s;
        }
        {
            Anim *s = func_002886C0(4);
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            func_00288AB0(s, D_00647710[place].picture, 0x96, 0x1B);
            fitHeight(s);
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            details[0] = s;
            ++place;
        }
        for (s32 i = 0;;) {
            Anim *s = func_004D105C(4);
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            func_00288AB0(s, D_00647710[place].picture, 0x18, 0x18);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            if (i == 0)
#ifdef VERSION_SCPS_15096
                setUv(s, 0.5f, 0.0f, 0.75f, 1.0f);
            else
                setUv(s, 0.75f, 0.0f, 1.0f, 1.0f);
#else
                setUv(s, 0.5f, 0.0f, 0.75f, 0.965f);
            else
                setUv(s, 0.75f, 0.0f, 1.0f, 0.965f);
#endif
            s->flags &= ~2;
            func_00288BD4(s, 0, 1);
            func_002586B8(s, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
            func_002586C4(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 128.0f));
            func_00258700(s, 0, vec(0.4f, 0.4f, 0.0f, 0.0f));
            func_0025872C(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            func_00258710(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            func_00258758(s, 0);
            arrows[i] = s;
            ++place;
            /* matching device: the test in the body keeps this loop out of the loop optimizer. */
            if (++i >= 2)
                break;
        }
        func_00202488(this, 0.515625f, 0.07142856717f);
        date = selected;
        shownModel = shownPerson = -1;
        FIND_PERSON();
        if (!person)
            person = &D_0064968C->list[100];
        nextPerson = person->index;
        nextModel = func_0025D6A4(models, nextPerson);
        func_0025B284(func_0025B758(this, D_006DDB30), 0);
        voice->open(D_006DDEA8);
        voice->play();
        func_0025B2AC(step);
        break;
    }
    case 1:
        if (func_0025D878(models, nextModel, 0)) {
            /* matching device: an unused local keeps the retail stack layout. */
            ClipName unused;
            if (shownModel != -1)
                func_0025D738(models, shownModel);
            Model *model = func_0025DA0C(models, nextModel, Name(D_006DDCC0));
            /* matching device: this register order needs the motion in s3. */
            register void *motion asm("$19") = model->motion;
            func_0023C3D8(motion, func_0025D910(models, nextModel, 1));
            func_0026B4A0(model);
            rotation = Vec4(vec(0.0f, 0.0f, 0.0f, 0.0f));
            func_0026AFD8(model, Name(D_006DDE40), Name(D_006DDE20));
            shownPerson = nextPerson;
            shownModel = nextModel;
            nextModel = nextPerson = -1;
            lookAt(D_0064943C, vec(0.0f, 5.0f, 0.0f, 1.0f), vec(0.0f, -1.0f, 0.0f, 1.0f),
                   vec(0.0f, 5.0f, 30.0f, 1.0f), 0.0f);
            func_001FEE18(this, 0, &date);
#ifdef VERSION_SCPS_15096
            func_001E7614(func_003704E8(labels[0]), vec(40.0f, 70.0f, 1.0f, 1.0f));
            func_001E7614(func_003704E8(texts[0]), vec(168.0f, 70.0f, 1.0f, 1.0f));
#else
            func_001E7510(func_003704E8(labels[0]), vec(0.078125f, 0.15624999f, 1.0f, 1.0f));
            func_001E7510(func_003704E8(texts[0]), vec(0.296875f, 0.15624999f, 1.0f, 1.0f));
            func_001E7708(func_003704E8(texts[0]), vec(0.5f, 0.7f, 1.0f, 1.0f));
#endif

            Name key;
            Calendar newYear;
            func_001F7A90(&newYear, date.year, 1, 1);
            s32 day = func_001F7C88(&newYear, (Calendar *)&date);
            Item *item;
#ifdef VERSION_SCPS_15096
#define SHOW_TEXT(slot, format, group, positionX, positionY) \
            RELEASE(texts[slot + 1]); \
            sprintf(key.text(), format, fortunes[slot][day]); \
            texts[slot + 1] = func_001E8BE8(group, key.text(), Name(D_006DDCC0)); \
            item = func_003704E8(texts[slot + 1]); \
            func_001E7614(item, vec(positionX, positionY, 1.0f, 1.0f)); \
            func_001E744C(func_003704E8(texts[slot + 1]), 1); \
            func_001E7490(func_003704E8(texts[slot + 1]), 0); \
            func_001E7484(func_003704E8(texts[slot + 1]), 1)

            SHOW_TEXT(0, D_006DDEB0, D_006DDEC0, 272.0f, 162.0f);
            SHOW_TEXT(1, D_006DDED0, D_006DDEE0, 272.0f, 234.0f);
            SHOW_TEXT(2, D_006DDEF0, D_006DDF00, 272.0f, 306.0f);
            SHOW_TEXT(3, D_006DDF10, D_006DDF28, 48.0f, 364.0f);
#else
#define SHOW_TEXT(slot, format, group, positionX, positionY) \
            RELEASE(texts[slot + 1]); \
            sprintf(key.text(), format, fortunes[slot][day]); \
            texts[slot + 1] = func_001E8BE8(group, key.text(), Name(D_006DDCC0)); \
            item = func_003704E8(texts[slot + 1]); \
            func_001E7510(item, vec(positionX, positionY, 1.0f, 1.0f)); \
            item = func_003704E8(texts[slot + 1]); \
            func_001E7708(item, vec(0.5f, 0.82f, 1.0f, 1.0f)); \
            func_001E744C(func_003704E8(texts[slot + 1]), 1); \
            func_001E7490(func_003704E8(texts[slot + 1]), 0); \
            func_001E7484(func_003704E8(texts[slot + 1]), 1)

            SHOW_TEXT(0, D_006DDEB0, D_006DDEC0, 0.53125f, 0.35267854f);
            SHOW_TEXT(1, D_006DDED0, D_006DDEE0, 0.53125f, 0.51339281f);
            SHOW_TEXT(2, D_006DDEF0, D_006DDF00, 0.53125f, 0.68080348f);
            SHOW_TEXT(3, D_006DDF10, D_006DDF28, 0.09375f, 0.80357134f);
#endif
#undef SHOW_TEXT
            for (s32 i = 0; i < 5; ++i) {
                if (fortunes[1][day] < D_006477D0[i])
                    hearts[i]->tile = 0;
                else
                    hearts[i]->tile = 1;
            }
            func_0025B2AC(step);
        }
        break;
    case 2:
        func_0025B2AC(step);
        func_0025B208(step, 4, 0);
        break;
    case 3: {
        s32 direction = 0;
        s32 changed = 0;
#ifndef VERSION_SCPS_15096
        if (D_00635470 != 2) {
            /* Debug view: step through all texts. */
            s32 moved = 0;
            if (func_0038AA78(D_00699D38, 4) == 1) {
                if (D_00647538 < 0 || ++D_00647538 >= DAYS)
                    D_00647538 = 0;
                moved = 1;
            } else if (func_0038AA78(D_00699D38, 4) == 2) {
                if (D_00647538 < 0)
                    D_00647538 = 0;
                else if (--D_00647538 < 0)
                    D_00647538 = DAYS - 1;
                moved = 1;
            }
            if (moved) {
                Name key;
                Name font;
                RELEASE(labels[0]);
                sprintf(key.text(), D_006DDF38, D_00647538);
                labels[0] = func_001E8D68(D_006DDC88, key.text());
                func_001E7708(func_003704E8(labels[0]), vec(0.6f, 0.7f, 1.0f, 1.0f));
                func_001E744C(func_003704E8(labels[0]), 1);
                func_001E7490(func_003704E8(labels[0]), 0);
                func_001E3F58(func_003704E8(labels[0]), 0);
                func_001E7510(func_003704E8(labels[0]), vec(0.078125f, 0.15624999f, 1.0f, 1.0f));
#define SHOW_TEXT(slot, format, group, font, positionX, positionY) \
                RELEASE(texts[slot + 1]); \
                sprintf(key.text(), format, D_00647538); \
                texts[slot + 1] = func_001E8BE8(group, key.text(), font); \
                func_001E7510(func_003704E8(texts[slot + 1]), vec(positionX, positionY, 1.0f, 1.0f)); \
                func_001E7708(func_003704E8(texts[slot + 1]), vec(0.5f, 0.82f, 1.0f, 1.0f)); \
                func_001E744C(func_003704E8(texts[slot + 1]), 1); \
                func_001E7490(func_003704E8(texts[slot + 1]), 0); \
                func_001E7484(func_003704E8(texts[slot + 1]), 1)

                SHOW_TEXT(0, D_006DDEB0, D_006DDEC0, Name(D_006DDCC0), 0.53125f, 0.35267854f);
                SHOW_TEXT(1, D_006DDED0, D_006DDEE0, font.set(D_006DDCC0), 0.53125f, 0.51339281f);
                SHOW_TEXT(2, D_006DDEF0, D_006DDF00, font.set(D_006DDCC0), 0.53125f, 0.68080348f);
                SHOW_TEXT(3, D_006DDF10, D_006DDF28, font.set(D_006DDCC0), 0.09375f, 0.80357134f);
#undef SHOW_TEXT
                for (s32 i = 0; i < 5; ++i) {
                    if (D_00647538 < D_006477D0[i])
                        hearts[i]->tile = 0;
                    else
                        hearts[i]->tile = 1;
                }
            }
        }
#endif
        if (func_0038AA78(keys, 2) == 3 || func_0038AA78(keys, 2) == 7) {
            direction = -1;
            func_00258994(arrows[0], 1, 1);
            changed = 1;
        }
        if (func_0038AA78(keys, 2) == 4 || func_0038AA78(keys, 0) == 5 || func_0038AA78(keys, 2) == 8) {
            direction = 1;
            func_00258994(arrows[1], 1, 1);
            changed = 1;
        }
        if (func_0038AA78(keys, 0) == 6) {
            playSound(Name(D_006DDD68));
            func_0025AB24(voice, 0.0f, 0.25f);
            func_0025B284(step, 7);
            func_0025B208(step, 5, 0);
        } else if (changed) {
            playSound(Name(D_006DDD98));
            do {
                func_001F7CCC((Calendar *)&date, direction);
                date.year = 2004;
                FIND_PERSON();
            } while (!person || !D_00649910.seen[person->index]);
            nextPerson = person->index;
            nextModel = func_0025D6A4(models, nextPerson);
            func_0025B284(step, 1);
            func_0025B208(step, 5, 0);
        }
        break;
    }
    case 4:
        func_0026CD6C(0.25f);
        func_0025B284(step, 6);
        break;
    case 5:
        func_0026CCF0(0.25f);
        func_0025B284(step, 6);
        break;
    case 6:
        if (!func_0026CC60())
            func_0025B2E0(step);
        break;
    case 7:
        func_0025D738(models, shownModel);
        shownModel = shownPerson = -1;
        func_00288530(4);
        delete step;
        return;
    }

    if (shownModel >= 0) {
        Pad *pad = &D_006496F8;
        /* matching device: a variable index keeps the shift count in a register. */
        s32 axis = 0;
        if (0.5f < absolute(pad->rightY)) {
            rotation[axis].set(rotation[axis] + 3.1415927f / (D_00635484 * 2.0f) * -pad->rightY);
            rotation[axis] = minimum(rotation[axis], 0.785398f);
            rotation[axis] = maximum(rotation[axis], -0.52359873f);
        }
        if (0.5f < absolute(pad->rightX)) {
            rotation[1] = rotation[1] + 3.1415927f / (D_00635484 * 2.0f) * -pad->rightX;
            if (rotation[1] >= 3.1415927f)
                rotation[1] = rotation[1] - 6.2831855f;
            if (rotation[1] <= -3.1415927f)
                rotation[1] = rotation[1] + 6.2831855f;
        }
        if (D_006496F8.held & 0x8000)
            rotation = Vec4(vec(0.0f, 0.0f, 0.0f, 0.0f));
        Model *model = func_0025DBB4(models, shownModel);
        /* matching device: the index of the pitch is set before the calls that build the matrices. */
        s32 pitch = 0;
        f32 aspect = 1.0f;
        if (D_00649DC8 == 1)
            aspect = 1.35f;
        Matrix m;
        m = scaling(vec(0.85f, 0.85f, 0.85f, 0.0f));
        m = rotationZ(rollOf(&rotation, 2)) * m;
        m = rotationY(rotation[1] + aspect * 0.52359873f) * m;
        m = rotationX(rotation[pitch]) * m;
        m = translation(vec(aspect * -8.5f, 0.0f, 0.0f, 0.0f)) * m;
        func_00267F8C(model, &m);
    }
    for (s32 i = 0; i < 2; ++i)
        arrows[i]->update();
}
