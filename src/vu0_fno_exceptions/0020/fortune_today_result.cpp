/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "m2c_ee_packed.h"
#include "screen_layout.h"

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
u32 Task_getStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_nextStep(Step *);
void Task_popStep(Step *);
/* matching device: the definition does not name the second argument. */
Step *TaskList_find(void *, const char *);
s32 screenFade_isBusy(void);
void screenFade_toBlack(f32);
void screenFade_fromBlack(f32);
bool spriteLayers_create(s32, s32, s32);
void spriteLayers_delete(s32);
/* matching device: the definition does not name the second argument. */
s32 spriteLayers_addTexture(s32, const char *);
Anim *spriteLayers_newSprite(s32);
void Sprite_setTexture(Anim *, s32, s32, s32);
void Sprite_setPriority(Anim *, s32, u8);
void FortuneToday_addTextFrame(void *, s32, s32, const char *, f32, f32, f32, f32, s32);
void FortuneToday_addDateSprites(void *, f32, f32);
void Octaword_fromText(Name *, const char *);
/* matching device: the unused s32 result is dropped. */
void sound_play(const Name &);
/* matching device: the flag is s32 here and bool in the definition. */
s32 bgm_load(const char *, s32);
void bgm_unload(s32);
void bgm_play(s32);
void bgm_stop(s32, u8);
/* matching device: the handle is s32 here and a pointer in the definition. */
void bgm_setVolume(s32, f32);
/* matching device: the result is compared as a number; the definition returns a pointer. */
s32 MenuKeys_get(void *, s32);
Anim *FocusSprite_create(s32);
void FocusSprite_setScales(Anim *, s128, s128);
void FocusSprite_setColors(Anim *, s128, s128);
void FocusSprite_setSwingSize(Anim *, s32, s128);
void FocusSprite_setSwingSpeed(Anim *, s32, s32, s128);
void FocusSprite_setSwingTime(Anim *, s32, s32, s128);
void FocusSprite_showFocus(Anim *, s32);
void FocusSprite_changeFocus(Anim *, s32, s32);
Person *MonkeyDB_findByBirthday(People *, s32, s32, s32 *);
s32 MonkeyPacks_request(void *, s32);
s32 MonkeyPacks_isLoaded(void *, s32, u8);
void MonkeyPacks_release(void *, s32);
Model *MonkeyPacks_createModel(void *, s32, const Name &);
Model *MonkeyPacks_getModel(void *, s32);
/* matching device: the unused result keeps the order of the two loads before the call. */
s32 Model_createSimulations(Model *);
void Model_replaceTexture(Model *, const Name &, const Name &);
void SceneCamera_lookAt(void *, s128, s128, s128, f32);
void Model_setMatrix(Model *, const Matrix *);
void MenuMusic_fadeTo(Voice *, f32, f32);
/* matching device: the validity flag is tested as a byte. */
s32 SHandle_isAlive(s32);
Item *SHandle_h2p(s32);
void CTask_kill(Item *);
s32 text_createUtf8(const char *, const char *);
void TextLabel_setStays(Item *, s32);
void TextLabel_setInstant(Item *, s32);
void TextLabel_setFadesIn(Item *, s32);
void TextLabel_setSettleFrame(Item *, s32);
void TextLabel_setScale(Item *, s128);
void FortuneDate_construct(Calendar *);
void FortuneDate_destruct(Calendar *);
void FortuneDate_setDate(Calendar *, s32, s32, s32);
s32 FortuneDate_getDaysUntil(const Calendar *, const Calendar *);
void FortuneDate_addDays(Calendar *, s32);
s32 sprintf(char *, const char *, ...);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 simd_Vector_with(s128, s32, f32);
f32 fastSin(f32); /* sine */
f32 fastCos(f32); /* cosine */
void Matrix_construct(Matrix *);
/* matching device: the unused result keeps the order of the stores after the call. */
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);

extern u8 menuKeys[];
extern Pad pads_states;
extern Place D_00647710[];
extern s32 D_006477D0[];
extern s32 D_00647538;
extern void *D_0064943C;
extern People *D_0064968C;
extern Album playerStatus;
extern s32 game_buildKind;
extern f32 game_pictureRate; /* frame rate */
extern s32 isWideScreen;
extern const char D_006DDB30[], D_006DDC88[], D_006DDCC0[], D_006DDCF8[], D_006DDD00[], D_006DDD40[], D_006DDD68[];
extern const char D_006DDD98[], D_006DDE60[], D_006DDE70[], D_006DDE78[], D_006DDE88[], D_006DDE90[], D_006DDE98[];
extern const char D_006DDEA8[], D_006DDEB0[], D_006DDEC0[], D_006DDED0[], D_006DDEE0[], D_006DDEF0[], D_006DDF00[];
extern const char D_006DDF10[], D_006DDF28[], D_006DDF38[];
}

struct Name {
    s128 a, b;
    Name(const Name &n) { a = n.a; b = n.b; }
    Name() {}
    Name &set(const char *text) { Octaword_fromText(this, text); return *this; }
    char *text() { return (char *)this; }
    Name(const char *text) { Octaword_fromText(this, text); }
};
extern "C" const Name D_006DDE20, D_006DDE40;
/* matching device: a separate type for the animation name keeps its stack slot apart from the other names. */
struct ClipName { s32 words[8]; } __attribute__((aligned(16)));
extern "C" ClipName MonkeyPacks_getMotionName(void *, s32, s32);
extern "C" void Animator_setMotionByName(void *, const ClipName &);
/* matching device: the name is a reference here and a value in the definition; both pass its address. */
extern "C" s32 text_create(const char *, const char *, const Name &);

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
    vector->q = simd_Vector_with(vector->q, index, value);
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
    Matrix() { Matrix_construct(this); }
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
    Matrix_multiply(&r, &a, &b);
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
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = vec(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, c, s, 0.0f), z = simd_Vector_make(0.0f, -s, c, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = x;
    m.r[1] = y;
    m.r[2] = z;
    m.r[3] = w;
    return Matrix(m);
}

static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = vec(c, 0.0f, -s, 0.0f), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), z = simd_Vector_make(s, 0.0f, c, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = x;
    m.r[1] = y;
    m.r[2] = z;
    m.r[3] = w;
    return Matrix(m);
}

static inline Matrix rotationZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = vec(c, s, 0.0f, 0.0f), y = simd_Vector_make(-s, c, 0.0f, 0.0f), z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f),
         w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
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
    Calendar() { FortuneDate_construct(this); }
    ~Calendar() { FortuneDate_destruct(this); }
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
        if ((u8)SHandle_isAlive(handle)) {
            bgm_stop(handle, 0);
            bgm_unload(handle);
            name = Name(D_006DDCF8);
        }
        playing = false;
    }
    void open(const char *text)
    {
        close();
        fading = false;
        name = Name(text);
        handle = bgm_load(text, 1);
        volume = 1.0f;
    }
    void play()
    {
        bgm_play(handle);
        bgm_setVolume(handle, volume);
        playing = true;
    }
};

static inline void lookAt(void *camera, s128 target, s128 up, s128 eye, f32 roll)
{
    SceneCamera_lookAt(camera, eye, target, up, roll);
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

/* The later versions have narrower letters, other places for the texts and a smaller part of the arrow picture. */
#ifdef VERSION_SCPS_15096
#define NARROW_LETTERS(text, width, height)
#define ARROW_BOTTOM 1.0f
#define NAME_COLUMN 168.0f
#define SPOT_LINE 162.0f
#define LOVE_LINE 234.0f
#define ITEM_LINE 306.0f
#define LUCK_LINE 364.0f
#else
#define NARROW_LETTERS(text, width, height) TextLabel_setScale(SHandle_h2p(text), vec(width, height, 1.0f, 1.0f))
#define ARROW_BOTTOM 0.965f
#define NAME_COLUMN 152.0f
#define SPOT_LINE 158.0f
#define LOVE_LINE 230.0f
#define ITEM_LINE 305.0f
#define LUCK_LINE 360.0f
#endif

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

static inline void playSound(const Name &name) { sound_play(name); }

#define RELEASE(text) \
    if ((u8)SHandle_isAlive(text)) \
        CTask_kill(SHandle_h2p(text))

enum { DAYS = 0x16E };

/* The fortune page. Layout shared with FortuneToday_run and FortuneToday_setBirthdayRow. */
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

    void TodayResult(Step *) __asm__("FortuneToday_runTodayResult");
};
extern "C" void FortuneToday_setBirthdayRow(Obj *, u32, Date *);

/* Finds the person born on the current day; one already in the album comes first. */
/* matching device: a macro, so that both searches use the same cursor variable. */
#define FIND_PERSON() \
    person = 0; \
    cursor = 0; \
    for (;;) { \
        Person *found = MonkeyDB_findByBirthday(D_0064968C, date.month, date.day, &cursor); \
        if (!found) \
            break; \
        if (!person || playerStatus.seen[found->index]) \
            person = found; \
    }

/* The result page of the daily fortune: texts, lucky hearts and a model that turns with the right stick. */
void Obj::TodayResult(Step *step)
{
    void *keys = menuKeys;
    s32 cursor;
    switch (Task_getStep(step)) {
    case 0: {
        s32 place = 1;
        s32 left = 1;
        spriteLayers_create(4, 0x10, 0x80);
        spriteLayers_addTexture(4, D_006DDE60);
        spriteLayers_addTexture(4, D_006DDE70);
        spriteLayers_addTexture(4, D_006DDE78);
        spriteLayers_addTexture(4, D_006DDD00);
        spriteLayers_addTexture(4, D_006DDE88);
        spriteLayers_addTexture(4, D_006DDE90);
        spriteLayers_addTexture(4, D_006DDE98);
        spriteLayers_addTexture(4, D_006DDD40);
        {
            Anim *title = spriteLayers_newSprite(4);
            setPosition(title, D_00647710[0].x, D_00647710[0].y);
            Sprite_setTexture(title, D_00647710[0].picture, -1, -1);
            fitHeight(title);
            title->flags &= ~2;
            Sprite_setPriority(title, 0, 1);
        }
        for (; left >= 0; --left) {
            spriteLayers_newSprite(4);
            FortuneToday_addTextFrame(this, 4, 0, D_006DDE70, D_00647710[place].x, D_00647710[place].y, 448.0f, 40.0f, 1);
            ++place;
        }
        for (s32 i = 0; i < 4; ++i) {
            Anim *s = spriteLayers_newSprite(4);
            Sprite_setTexture(s, D_00647710[place].picture, 0xA4, 0x14);
            fitHeight(s);
            s->flags &= ~2;
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            Sprite_setPriority(s, 0, 1);
#ifdef VERSION_SCPS_15096
            setUv(s, 0.0f, i * 0.25f + 0.01f, 1.0f, (i + 1.0f) * 0.25f);
#else
            setUv(s, 0.0f, i * 0.25f + 0.02f, 1.0f, (i + 1.0f) * 0.25f - 0.01f);
#endif
            if (i < 3)
                FortuneToday_addTextFrame(this, 4, 0, D_006DDE70, D_00647710[place].x, D_00647710[place].y + 0.04687499627f, 224.0f,
                              40.0f, 1);
            ++place;
            /* matching device: a barrier keeps the number of rows unknown to the loop optimizer. */
            asm("" : "+r"(i));
        }
        for (s32 i = 0; i < 5; ++i, ++place) {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            Sprite_setTexture(s, D_00647710[place].picture, 0x10, 0x10);
            fitHeight(s);
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            hearts[i] = s;
        }
        {
            Anim *s = spriteLayers_newSprite(4);
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            Sprite_setTexture(s, D_00647710[place].picture, 0x96, 0x1B);
            fitHeight(s);
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            details[0] = s;
            ++place;
        }
        for (s32 i = 0;;) {
            Anim *s = FocusSprite_create(4);
            setPosition(s, D_00647710[place].x, D_00647710[place].y);
            Sprite_setTexture(s, D_00647710[place].picture, 0x18, 0x18);
            fitHeight(s);
            setPivot(s, 0.5f, 0.5f);
            if (i == 0)
                setUv(s, 0.5f, 0.0f, 0.75f, ARROW_BOTTOM);
            else
                setUv(s, 0.75f, 0.0f, 1.0f, ARROW_BOTTOM);
            s->flags &= ~2;
            Sprite_setPriority(s, 0, 1);
            FocusSprite_setScales(s, vec(1.0f, 1.0f, 1.0f, 0.0f), vec(1.0f, 1.0f, 1.0f, 0.0f));
            FocusSprite_setColors(s, vec(128.0f, 128.0f, 128.0f, 128.0f), vec(128.0f, 128.0f, 128.0f, 128.0f));
            FocusSprite_setSwingSize(s, 0, vec(0.4f, 0.4f, 0.0f, 0.0f));
            FocusSprite_setSwingTime(s, 0, 0, vec(0.5f, 0.5f, 0.0f, 0.0f));
            FocusSprite_setSwingSpeed(s, 0, 0, vec(3.0f, 3.0f, 0.0f, 0.0f));
            FocusSprite_showFocus(s, 0);
            arrows[i] = s;
            ++place;
            /* matching device: the test in the body keeps this loop out of the loop optimizer. */
            if (++i >= 2)
                break;
        }
        FortuneToday_addDateSprites(this, 0.515625f, 0.07142856717f);
        date = selected;
        shownModel = shownPerson = -1;
        FIND_PERSON();
        if (!person)
            person = &D_0064968C->list[100];
        nextPerson = person->index;
        nextModel = MonkeyPacks_request(models, nextPerson);
        Task_setStep(TaskList_find(this, D_006DDB30), 0);
        voice->open(D_006DDEA8);
        voice->play();
        Task_nextStep(step);
        break;
    }
    case 1:
        if (MonkeyPacks_isLoaded(models, nextModel, 0)) {
            /* matching device: an unused local keeps the retail stack layout. */
            ClipName unused;
            if (shownModel != -1)
                MonkeyPacks_release(models, shownModel);
            Model *model = MonkeyPacks_createModel(models, nextModel, Name(D_006DDCC0));
            /* matching device: this register order needs the motion in s3. */
            register void *motion asm("$19") = model->motion;
            Animator_setMotionByName(motion, MonkeyPacks_getMotionName(models, nextModel, 1));
            Model_createSimulations(model);
            rotation = Vec4(vec(0.0f, 0.0f, 0.0f, 0.0f));
            Model_replaceTexture(model, Name(D_006DDE40), Name(D_006DDE20));
            shownPerson = nextPerson;
            shownModel = nextModel;
            nextModel = nextPerson = -1;
            lookAt(D_0064943C, vec(0.0f, 5.0f, 0.0f, 1.0f), vec(0.0f, -1.0f, 0.0f, 1.0f),
                   vec(0.0f, 5.0f, 30.0f, 1.0f), 0.0f);
            FortuneToday_setBirthdayRow(this, 0, &date);
            PLACE_TEXT(SHandle_h2p(labels[0]), 40.0f, 70.0f);
            PLACE_TEXT(SHandle_h2p(texts[0]), NAME_COLUMN, 70.0f);
            NARROW_LETTERS(texts[0], 0.5f, 0.7f);

            Name key;
            Calendar newYear;
            FortuneDate_setDate(&newYear, date.year, 1, 1);
            s32 day = FortuneDate_getDaysUntil(&newYear, (Calendar *)&date);
#define SHOW_TEXT(slot, format, group, positionX, positionY) \
            RELEASE(texts[slot + 1]); \
            sprintf(key.text(), format, fortunes[slot][day]); \
            texts[slot + 1] = text_create(group, key.text(), Name(D_006DDCC0)); \
            PLACE_TEXT(SHandle_h2p(texts[slot + 1]), positionX, positionY); \
            NARROW_LETTERS(texts[slot + 1], 0.5f, 0.82f); \
            TextLabel_setStays(SHandle_h2p(texts[slot + 1]), 1); \
            TextLabel_setFadesIn(SHandle_h2p(texts[slot + 1]), 0); \
            TextLabel_setInstant(SHandle_h2p(texts[slot + 1]), 1)

            SHOW_TEXT(0, D_006DDEB0, D_006DDEC0, 272.0f, SPOT_LINE);
            SHOW_TEXT(1, D_006DDED0, D_006DDEE0, 272.0f, LOVE_LINE);
            SHOW_TEXT(2, D_006DDEF0, D_006DDF00, 272.0f, ITEM_LINE);
            SHOW_TEXT(3, D_006DDF10, D_006DDF28, 48.0f, LUCK_LINE);
#undef SHOW_TEXT
            for (s32 i = 0; i < 5; ++i) {
                if (fortunes[1][day] < D_006477D0[i])
                    hearts[i]->tile = 0;
                else
                    hearts[i]->tile = 1;
            }
            Task_nextStep(step);
        }
        break;
    case 2:
        Task_nextStep(step);
        Task_pushStep(step, 4, 0);
        break;
    case 3: {
        s32 direction = 0;
        s32 changed = 0;
#ifndef VERSION_SCPS_15096
        if (game_buildKind != 2) {
            /* Debug view: step through all texts. */
            s32 moved = 0;
            if (MenuKeys_get(menuKeys, 4) == 1) {
                if (D_00647538 < 0 || ++D_00647538 >= DAYS)
                    D_00647538 = 0;
                moved = 1;
            } else if (MenuKeys_get(menuKeys, 4) == 2) {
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
                labels[0] = text_createUtf8(D_006DDC88, key.text());
                TextLabel_setScale(SHandle_h2p(labels[0]), vec(0.6f, 0.7f, 1.0f, 1.0f));
                TextLabel_setStays(SHandle_h2p(labels[0]), 1);
                TextLabel_setFadesIn(SHandle_h2p(labels[0]), 0);
                TextLabel_setSettleFrame(SHandle_h2p(labels[0]), 0);
                PLACE_TEXT(SHandle_h2p(labels[0]), 40.0f, 70.0f);
#define SHOW_TEXT(slot, format, group, font, positionX, positionY) \
                RELEASE(texts[slot + 1]); \
                sprintf(key.text(), format, D_00647538); \
                texts[slot + 1] = text_create(group, key.text(), font); \
                PLACE_TEXT(SHandle_h2p(texts[slot + 1]), positionX, positionY); \
                NARROW_LETTERS(texts[slot + 1], 0.5f, 0.82f); \
                TextLabel_setStays(SHandle_h2p(texts[slot + 1]), 1); \
                TextLabel_setFadesIn(SHandle_h2p(texts[slot + 1]), 0); \
                TextLabel_setInstant(SHandle_h2p(texts[slot + 1]), 1)

                SHOW_TEXT(0, D_006DDEB0, D_006DDEC0, Name(D_006DDCC0), 272.0f, SPOT_LINE);
                SHOW_TEXT(1, D_006DDED0, D_006DDEE0, font.set(D_006DDCC0), 272.0f, LOVE_LINE);
                SHOW_TEXT(2, D_006DDEF0, D_006DDF00, font.set(D_006DDCC0), 272.0f, ITEM_LINE);
                SHOW_TEXT(3, D_006DDF10, D_006DDF28, font.set(D_006DDCC0), 48.0f, LUCK_LINE);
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
        if (MenuKeys_get(keys, 2) == 3 || MenuKeys_get(keys, 2) == 7) {
            direction = -1;
            FocusSprite_changeFocus(arrows[0], 1, 1);
            changed = 1;
        }
        if (MenuKeys_get(keys, 2) == 4 || MenuKeys_get(keys, 0) == 5 || MenuKeys_get(keys, 2) == 8) {
            direction = 1;
            FocusSprite_changeFocus(arrows[1], 1, 1);
            changed = 1;
        }
        if (MenuKeys_get(keys, 0) == 6) {
            playSound(Name(D_006DDD68));
            MenuMusic_fadeTo(voice, 0.0f, 0.25f);
            Task_setStep(step, 7);
            Task_pushStep(step, 5, 0);
        } else if (changed) {
            playSound(Name(D_006DDD98));
            do {
                FortuneDate_addDays((Calendar *)&date, direction);
                date.year = 2004;
                FIND_PERSON();
            } while (!person || !playerStatus.seen[person->index]);
            nextPerson = person->index;
            nextModel = MonkeyPacks_request(models, nextPerson);
            Task_setStep(step, 1);
            Task_pushStep(step, 5, 0);
        }
        break;
    }
    case 4:
        screenFade_fromBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 5:
        screenFade_toBlack(0.25f);
        Task_setStep(step, 6);
        break;
    case 6:
        if (!screenFade_isBusy())
            Task_popStep(step);
        break;
    case 7:
        MonkeyPacks_release(models, shownModel);
        shownModel = shownPerson = -1;
        spriteLayers_delete(4);
        delete step;
        return;
    }

    if (shownModel >= 0) {
        Pad *pad = &pads_states;
        /* matching device: a variable index keeps the shift count in a register. */
        s32 axis = 0;
        if (0.5f < absolute(pad->rightY)) {
            rotation[axis].set(rotation[axis] + 3.1415927f / (game_pictureRate * 2.0f) * -pad->rightY);
            rotation[axis] = minimum(rotation[axis], 0.785398f);
            rotation[axis] = maximum(rotation[axis], -0.52359873f);
        }
        if (0.5f < absolute(pad->rightX)) {
            rotation[1] = rotation[1] + 3.1415927f / (game_pictureRate * 2.0f) * -pad->rightX;
            if (rotation[1] >= 3.1415927f)
                rotation[1] = rotation[1] - 6.2831855f;
            if (rotation[1] <= -3.1415927f)
                rotation[1] = rotation[1] + 6.2831855f;
        }
        if (pads_states.held & 0x8000)
            rotation = Vec4(vec(0.0f, 0.0f, 0.0f, 0.0f));
        Model *model = MonkeyPacks_getModel(models, shownModel);
        /* matching device: the index of the pitch is set before the calls that build the matrices. */
        s32 pitch = 0;
        f32 aspect = 1.0f;
        if (isWideScreen == 1)
            aspect = 1.35f;
        Matrix m;
        m = scaling(vec(0.85f, 0.85f, 0.85f, 0.0f));
        m = rotationZ(rollOf(&rotation, 2)) * m;
        m = rotationY(rotation[1] + aspect * 0.52359873f) * m;
        m = rotationX(rotation[pitch]) * m;
        m = translation(vec(aspect * -8.5f, 0.0f, 0.0f, 0.0f)) * m;
        Model_setMatrix(model, &m);
    }
    for (s32 i = 0; i < 2; ++i)
        arrows[i]->update();
}
