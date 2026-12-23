// boss_Pink_construct: constructor of an actor. Sets up the base, the interface tables and the members, copies the
// voice settings, builds the child model at +0xE0 and starts the recorder at +0x4D0. Field names are inferred from
// their use.
#include "game/entity/boss_bossBase.h"
#include "m2c_ee_packed.h"

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

struct Name { s128 lo, hi; };

/* A child model. Only the field set here is named. */
struct Model { u8 pad[0x1F0]; };
struct Skeleton { u8 pad[0x118]; s32 mode; };
struct Brain { u8 pad[0x250]; };
struct Settings { u8 pad00[0x2C]; f32 a, b, c, d; u8 pad3C[0x10]; f32 e; };

struct Sample32 { s128 lo, hi; };
struct Sample16 { s128 q; };
struct Alloc32 { u8 pad[16]; };
struct Alloc16 { u8 pad[16]; };

extern "C" {
extern u8 D_006305E8[], D_006A31C0[], D_006A3348[], D_006A3390[], D_006A44F0[], boss_Pink_vtable[];
extern s32 D_00649D60;
extern s64 D_006A2F28;
extern s128 D_0072DDD0;
extern const char D_006BCD20[], D_006BD2E0[], D_006BD300[], D_006BD310[], D_006BD318[], D_006BD320[], D_006BD338[],
    D_006BD348[], D_006BD358[];
Name Octaword_fromText(const char *);
void boss_bossBase_construct_base(void *, const Name &, s128, s32);
s32 func_001043E8(void *, s32, s32);
void func_00105300(void *);
void func_001081A8(void *, void *, void *);
void func_0010A24C(void *, const char *, bool, f32);
void func_0010A6C8(void *);
void func_0010A6E8(void *);
void func_0010AA48(void *);
void func_0010AA90(void *, void *, void *);
s32 func_0010B1AC();
void func_0010B234(void *);
void func_0010D3DC(void *);
void func_0010D530(void *);
void func_0010E4CC(void *, void *, const Name &, void *, s32);
void func_0010EFE0(void *, const char *);
Skeleton *func_0010F894(void *);
Settings *func_001C1A78(s32, s32);
s32 func_001C1AE0();
s32 func_00208F2C(const Name &);
s32 func_00246F88(const char *, s32);
void func_0027242C(s32, void *);
void func_00275DD8(void *, const Name &);
void func_00275E64(void *, const Name &);
void func_002773BC(void *);
void func_004432CC(void *);
void func_00443490(void *);
void func_00462108(void *);
void func_00462110(void *);
void func_00462118(void *, void *) throw();
void func_00462128(void *, Sample16 *, Sample16 *);
void func_004621BC(void *, void *) throw();
void func_004621CC(Sample32 *, Sample32 *, s32);
Sample32 *func_00462200(Sample32 *, Sample32 *, Sample32 *, s32);
void func_00462C7C(void *, s32);
void boss_GimmickManager_construct(void *);
void func_00463734(void *);
char *strcpy(char *, const char *);
}

static inline s64 nextSerial() { return D_006A2F28++; }

/* The placement at +0x480. */
struct Motion {
    s128 direction, position;
    f32 speed;
    s128 turn;
    s64 serial;
    Motion() : direction(0), position(0), speed(0), turn(0), serial(nextSerial()) {}
    Motion(s128 d, s128 p, f32 s, s128 t) : direction(d), position(p), speed(s), turn(t), serial(nextSerial()) {}
};

inline void *operator new(unsigned int, void *p) { return p; }

struct Samples32 {
    Sample32 *start, *finish, *capacity;
    Samples32()
    {
        Alloc32 alloc;
        func_004621BC(this, &alloc);
        func_00462108(&alloc);
    }
    void clear()
    {
        Sample32 *last = finish, *first = start;
        Sample32 *tail = func_00462200(last, last, first, 0);
        s32 count = last - first;
        func_004621CC(tail, finish, 0);
        finish -= count;
    }
};
struct Samples16 {
    Sample16 *start, *finish, *capacity;
    Samples16()
    {
        Alloc16 alloc;
        /* matching device: the fixed register and empty asm lengthen the life of the second allocator's address, which
         * decides the saved register each allocator gets */
        register Samples16 *me asm("a0") = this;
        asm("" : "=r"(me) : "0"(me));
        func_00462118(me, &alloc);
        func_00462110(&alloc);
    }
    void clear(Sample32 *&previous)
    {
        Sample16 *begin = start, *end = finish;
        /* matching device: the fixed register and empty asm keep the load of this after the store to the other vector's
         * finish */
        register void *me asm("a0") = this;
        asm("" : "=r"(me) : "0"(me), "m"(previous));
        func_00462128(me, begin, end);
    }
};
struct RecorderBase {
    void *table;
    RecorderBase() : table(D_006A44F0) {}
};
struct Recorder : RecorderBase {
    char label[16];
    Samples32 first;
    Samples16 second;
    s16 idA, idB;
    Recorder()
    {
        strcpy(label, D_006BD2E0);
        idB = idA = -1;
    }
    void start(const char *name)
    {
        strcpy(label, name);
        first.clear();
        second.clear(first.finish);
        func_0027242C(D_00649D60, this);
    }
};
struct Progress {
    void *table;
    f32 a, b, c;
    s32 d;
    bool e;
    Progress() : table(D_006A3348)
    {
        a = 0.0f;
        c = 0.0f;
        b = 0.0f;
        e = false;
        d = 0;
    }
};
struct Fade {
    void *table;
    f32 a, b, c, d;
    Fade() : table(D_006A3390), a(0), b(0), c(0), d(0) {}
    void set(f32 x, f32 y) { a = x; b = y; }
};
struct MoverBase {
    u8 pad[0x50];
    MoverBase() { func_00443490(this); }
};
struct Mover : MoverBase {
    void *table;
    s128 position;
    s32 a, b;
    f32 c, d;
    s32 e, f;
    Skeleton *skeleton;
    Mover() : table(D_006A31C0), position(0), a(0), b(1), c(1.0f), d(1.0f), e(0), f(0), skeleton(0) {}
};
struct Part { u8 pad[0xE0]; Part() { func_0010D3DC(this); } };
struct Effect { u8 pad[0x80]; };
struct Body150 { u8 pad[0x2B0]; Body150() { func_0010AA48(this); } };
struct Body410 { u8 pad[0x70]; Body410() { func_00105300(this); } };
struct Body2AD0 { u8 pad[0x290]; Body2AD0() { func_004432CC(this); } };
struct Body2D64 { u8 pad[0x20]; Body2D64() { func_0010A6C8(this); } };
struct Body2D84 { u8 pad[0x20]; Body2D84() { func_0010B234(this); } };

struct boss_Pink : boss_bossBase {
    void *table124, *table128, *table12C;
    s128 velocity;
    f32 radius;
    bool flag144, flag145;
    u8 pad146[2];
    f32 field148;
    u8 pad14C;
    bool flag14D;
    u8 pad14E[2];
    u8 body150[0x2B0];
    s32 field400;
    Brain *brain;
    u8 pad408[8];
    u8 body410[0x70];
    Motion motion;
    Recorder recorder;
    Part effectsA[10];
    Effect effectsB[56];
    Progress progress;
    u8 pad29D8[8];
    Mover mover;
    Fade fadeA, fadeB;
    s32 field2A98;
    f32 field2A9C;
    s32 field2AA0;
    f32 field2AA4, settingA, settingB, settingC, settingD, settingE;
    u8 pad2ABC[0x14];
    u8 body2AD0[0x290];
    s32 voice;
    u8 body2D64[0x20];
    u8 body2D84[0x20];

    boss_Pink();

    void append(void *part)
    {
        void **items = parts;
        s32 n = partCount;
        items[n] = part;
        partCount = n + 1;
    }
};

/* matching device: empty scopes that emit no code. The compiler clears its table of known values after about 1000 internal
 * instructions, and the scopes put that point just before the last fadeB stores, so those keep using the fadeB pointer. */
#define SCOPE_1 { s32 a = 1; s32 b = a; (void)b; }
#define SCOPE_4 SCOPE_1 SCOPE_1 SCOPE_1 SCOPE_1
#define SCOPE_20 SCOPE_4 SCOPE_4 SCOPE_4 SCOPE_4 SCOPE_4

extern "C" void boss_Pink_construct(boss_Pink *self)
{
    SCOPE_20 SCOPE_20 SCOPE_20 SCOPE_1
    boss_bossBase_construct_base(self, Octaword_fromText(D_006BD310), MakeVec4(0.0f, 0.0f, 0.0f, 0.0f), 6);
    *(void **)self = boss_Pink_vtable;
    self->table124 = boss_Pink_vtable + 0x88;
    self->table128 = boss_Pink_vtable + 0xB4;
    self->table12C = boss_Pink_vtable + 0xD8;
    new (self->body150) Body150;
    new (self->body410) Body410;
    new (&self->motion) Motion;
    new (&self->recorder) Recorder;
    new (&self->effectsA[0]) Part;
    new (&self->effectsA[1]) Part;
    new (&self->effectsA[2]) Part;
    new (&self->effectsA[3]) Part;
    new (&self->effectsA[4]) Part;
    new (&self->effectsA[5]) Part;
    new (&self->effectsA[6]) Part;
    new (&self->effectsA[7]) Part;
    new (&self->effectsA[8]) Part;
    new (&self->effectsA[9]) Part;
    func_0010D530(&self->effectsB[0]);
    func_0010D530(&self->effectsB[1]);
    func_0010D530(&self->effectsB[2]);
    func_0010D530(&self->effectsB[3]);
    func_0010D530(&self->effectsB[4]);
    func_0010D530(&self->effectsB[5]);
    func_0010D530(&self->effectsB[6]);
    func_0010D530(&self->effectsB[7]);
    func_0010D530(&self->effectsB[8]);
    func_0010D530(&self->effectsB[9]);
    func_0010D530(&self->effectsB[10]);
    func_0010D530(&self->effectsB[11]);
    func_0010D530(&self->effectsB[12]);
    func_0010D530(&self->effectsB[13]);
    func_0010D530(&self->effectsB[14]);
    func_0010D530(&self->effectsB[15]);
    func_0010D530(&self->effectsB[16]);
    func_0010D530(&self->effectsB[17]);
    func_0010D530(&self->effectsB[18]);
    func_0010D530(&self->effectsB[19]);
    func_0010D530(&self->effectsB[20]);
    func_0010D530(&self->effectsB[21]);
    func_0010D530(&self->effectsB[22]);
    func_0010D530(&self->effectsB[23]);
    func_0010D530(&self->effectsB[24]);
    func_0010D530(&self->effectsB[25]);
    func_0010D530(&self->effectsB[26]);
    func_0010D530(&self->effectsB[27]);
    func_0010D530(&self->effectsB[28]);
    func_0010D530(&self->effectsB[29]);
    func_0010D530(&self->effectsB[30]);
    func_0010D530(&self->effectsB[31]);
    func_0010D530(&self->effectsB[32]);
    func_0010D530(&self->effectsB[33]);
    func_0010D530(&self->effectsB[34]);
    func_0010D530(&self->effectsB[35]);
    func_0010D530(&self->effectsB[36]);
    func_0010D530(&self->effectsB[37]);
    func_0010D530(&self->effectsB[38]);
    func_0010D530(&self->effectsB[39]);
    func_0010D530(&self->effectsB[40]);
    func_0010D530(&self->effectsB[41]);
    func_0010D530(&self->effectsB[42]);
    func_0010D530(&self->effectsB[43]);
    func_0010D530(&self->effectsB[44]);
    func_0010D530(&self->effectsB[45]);
    func_0010D530(&self->effectsB[46]);
    func_0010D530(&self->effectsB[47]);
    func_0010D530(&self->effectsB[48]);
    func_0010D530(&self->effectsB[49]);
    func_0010D530(&self->effectsB[50]);
    func_0010D530(&self->effectsB[51]);
    func_0010D530(&self->effectsB[52]);
    func_0010D530(&self->effectsB[53]);
    func_0010D530(&self->effectsB[54]);
    func_0010D530(&self->effectsB[55]);
    new (&self->progress) Progress;
    new (&self->mover) Mover;
    new (&self->fadeA) Fade;
    new (&self->fadeB) Fade;
    new (self->body2AD0) Body2AD0;
    self->voice = func_00208F2C(Octaword_fromText(D_006BD318));
    new (self->body2D64) Body2D64;
    new (self->body2D84) Body2D84;

    s32 owner = func_00246F88(D_006BD320, func_001C1AE0());
    Settings *settings = func_001C1A78(owner, func_0010B1AC());
    self->settingA = settings->a;
    self->settingB = settings->b;
    self->settingC = settings->c;
    self->settingD = settings->d;
    self->settingE = settings->e;
    self->append(&self->mover);
    self->append(&self->progress);
    self->append(&self->fadeA);
    self->append(&self->fadeB);

    Model *child = (Model *)::operator new(sizeof(Model));
    func_0010E4CC(child, self, Octaword_fromText(D_006BD338), D_006305E8, 0x2D);
    self->model = child;
    func_0010EFE0(child, D_006BCD20);
    func_002773BC(((Model *)self->model));
    func_00275DD8(((Model *)self->model), Octaword_fromText(D_006BD348));
    func_00275E64(((Model *)self->model), Octaword_fromText(D_006BD348));
    func_0010F894(((Model *)self->model))->mode = 16;
    self->mover.skeleton = func_0010F894(((Model *)self->model));
    *(s128 *)&self->origin = D_0072DDD0;
    *(s128 *)&self->direction = MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    self->velocity = MakeVec4(0.0f, 0.0f, 0.0f, 0.0f);
    *(s128 *)&self->scale = MakeVec4(1.2f, 1.2f, 1.2f, 0.0f);
    self->field2A98 = 2;
    self->fadeA.a = 1.0f;
    self->fadeA.b = 0.0f;
    self->field2A9C = 2.0f;
    self->field2AA4 = 2.0f;
    self->radius = 60.0f;
    self->field2AA0 = 3;
    self->field400 = 0;
    self->flag144 = false;
    self->flag145 = false;
    Brain *brain = (Brain *)::operator new(sizeof(Brain));
    boss_GimmickManager_construct(brain);
    self->brain = brain;
    func_001043E8(self, 14, 1);
    func_0010A24C(&self->progress, D_006BD358, false, self->settingC);
    func_001081A8(&self->progress, self, (u8 *)&self->f94);
    func_00463734(self);
    self->motion = Motion(MakeVec4(0.0f, 1.0f, 0.0f, 0.0f), *(s128 *)&self->origin, 20.0f, 0);
    self->recorder.start(D_006BD300);
    self->field148 = 0.0f;
    func_0010AA90(self->body150, self, ((Model *)self->model));
    func_00462C7C(self, 0);
    func_0010A6E8(self->body2D64);
    self->fadeB.set(5.0f, 0.0f);
    self->flag14D = true;
}
