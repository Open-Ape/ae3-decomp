// Plays a list of scene records: a record with the high bit set in its type sets the scene up (when build is set),
// any other record is a timed key for a part of the scene (when play is set). A zero type ends the list.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: ppacw through asm for the two pairs, which fixes the packing order. */
static inline u128 Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 Scale(u128 v, f32 s)
{
    v4sf t;
    return (u128)__builtin_mips5900_vmulf(15, (v4sf)v, s, t);
}

struct Name { u128 a, b; };
struct Color { u8 r, g, b, a; };

/* Values handed to the scene. */
struct Pose {
    u128 pos, rot, scale;
    f32 time;
    bool flag;
    Pose() : flag(false) {}
};
struct ViewKey { f32 time; f32 value; u128 v[3]; };
struct CutKey { f32 time; s32 id; };
struct IdKey { s32 id; f32 time; };
struct VecKey { f32 time; u128 v; };
struct ColorKey {
    Color color;
    f32 time;
    ColorKey(u8 r, u8 g, u8 b, u8 a, f32 t) { color.r = r; color.g = g; color.b = b; color.a = a; time = t; }
    ColorKey(f32 t, u8 r, u8 g, u8 b, u8 a) { time = t; color.r = r; color.g = g; color.b = b; color.a = a; }
};

/* The records. Angles and scales are fixed point. */
struct Vec3 { f32 x, y, z; };
struct Fixed3 { s16 x, y, z; };
struct Fixed4 { s16 x, y, z, w; };

struct Record { u16 type; u16 size; };
struct NameTriple : Record { char a[0x20], b[0x20], c[0x20]; };
struct IdName : Record { s32 id; char name[0x20]; };
struct Blob { /* after a Record; its real length is not in Record::size */
    char name[0x20];
    s32 skip, size;
    u8 bytes[1];
    u8 *Data() { return bytes + skip; }
    u8 *Next() { return bytes + skip + size; }
};
struct NamePair { char a[0x20], b[0x20]; s32 id; };
struct NameIds { char name[0x20]; s32 id; s32 kind; };
struct TextRecord : Record { s32 pad; s32 id; char text[1]; };

struct ViewRecord : Record { f32 time; s32 id; Vec3 v[3]; f32 value; };
struct PoseRecord : Record { u16 id, part; f32 time; Vec3 pos; Fixed4 rot; Fixed3 scale; s16 flag; };
struct TurnRecord : Record { u16 id, part; f32 time; Fixed4 rot; };
struct KeyRecord : Record { f32 time; s32 id; Vec3 pos; Fixed4 rot; Fixed3 scale; s16 flag; };
struct FlagRecord : Record { f32 time; s32 id; Vec3 pos; Fixed4 rot; s32 flag; };
struct IdRecord : Record { f32 time; s32 id; s32 value; };
struct IdRecord2 : Record { s32 id; f32 time; s32 value; };
struct ColorRecord : Record { f32 time; s32 id; Color color; };
struct FadeRecord : Record { f32 time; u8 color[4]; };
struct Vec4Record : Record { f32 time; f32 x, y, z, w; };

static inline u128 Point(const Vec3 &p) { return Vec4(p.x, p.y, p.z, 1.0f); }
static inline u128 Vector(const Vec3 &p) { return Vec4(p.x, p.y, p.z, 0.0f); }
static inline u128 Rotation(const Fixed4 &r)
{
    return Vec4(r.x / 4096.0f, r.y / 4096.0f, r.z / 4096.0f, r.w / 4096.0f);
}

/* matching device: a plain u16 member keeps the type in a halfword register, as retail does. */
struct TypeBits { u16 v; };

/* matching device: one and instruction, because the compiler would shorten the mask to andi. */
static inline s32 HighBit(const u16 &type)
{
    s32 r;
    asm("and %0,%1,%2" : "=r"(r) : "r"(type), "r"(-0x8000));
    return r;
}

extern "C" {
Name Octaword_fromText(const char *text) throw();

s32 func_00265358(const Name &, const Name &, const Name &);
s32 func_00265434(s32 id, const Name &);
void *func_00253074(void);
s32 func_002530BC(void *self, const Name &, void *data, f32, f32);
void func_00253324(void *self, const Name &, void *data);
void *func_0028A31C(void);
void func_0028A3D0(void *self, const char *name, void *data, s32);
void func_0028A820(void *self, const char *name, void *data);
s32 func_002655F0(const Name &, const Name &, s32 id);
void func_00266734(const Name &, const Name &);
void func_002657C0(const Name &, s32 id, s32 kind);
void func_002668F4(const char *text, s32 id, s32);
void func_00266970(const Name &, s32 id);
void func_00266AAC(const Name &);
void func_00266C24(void);

void func_002654AC(const ViewKey &, s32 id);
void func_002666CC(const CutKey &);
void func_002655B4(u16 id, u16 part, Pose &);
void func_00265470(u16 id, u16 part, const Pose &);
void func_002656D0(s32 id, const Pose &);
void func_00265720(s32 id, const IdKey &);
void func_00265770(s32 id, const IdKey &);
void func_00266864(s32 id, const Pose &);
void func_0026681C(s32 id, const ColorKey &);
void func_002667D4(s32 id, const IdKey &);
void func_00266928(s32 id, const IdKey &);
void func_00266A2C(s32 id, const IdKey &);
void func_002668AC(s32 id, const VecKey &);
void func_00266B4C(s32 id, const Pose &);
void func_00266B94(s32 id, const ColorKey &);
void func_00266BDC(s32 id, const IdKey &);
void func_00266C84(const ColorKey &);
void func_00266CBC(const VecKey &);

void func_00265948(u8 *p, u8 build, u8 play)
{
    for (s32 word = ((Record *)p)->type; word; word = ((Record *)p)->type) {
        TypeBits bits;
        bits.v = word;
        const u16 &type = bits.v;
        u16 setup = HighBit(type);
        if (setup) {
            switch ((u16)type) {
            case 0x8001: {
                NameTriple *r = (NameTriple *)p;
                if (build)
                    func_00265358(Octaword_fromText(r->a), Octaword_fromText(r->b), Octaword_fromText(r->c));
                break;
            }
            case 0x8002: {
                IdName *r = (IdName *)p;
                if (build)
                    func_00265434(r->id, Octaword_fromText(r->name));
                break;
            }
            case 0x8003: {
                Blob *r = (Blob *)(p + sizeof(Record));
                u8 *data = r->Data();
                if (build)
                    func_002530BC(func_00253074(), Octaword_fromText(r->name), data, 0.0f, 10000.0f);
                else
                    func_00253324(func_00253074(), Octaword_fromText(r->name), data);
                p = r->Next();
                continue;
            }
            case 0x8004: {
                Blob *r = (Blob *)(p + sizeof(Record));
                u8 *data = r->Data();
                if (build)
                    func_0028A3D0(func_0028A31C(), r->name, data, 1);
                else
                    func_0028A820(func_0028A31C(), r->name, data);
                p = r->Next();
                continue;
            }
            case 0x8005: {
                NamePair *r = (NamePair *)(p + sizeof(Record));
                if (build)
                    func_002655F0(Octaword_fromText(r->a), Octaword_fromText(r->b), r->id);
                break;
            }
            case 0x8006: {
                NamePair *r = (NamePair *)(p + sizeof(Record));
                if (build)
                    func_00266734(Octaword_fromText(r->a), Octaword_fromText(r->b));
                break;
            }
            case 0x8007: {
                NameIds *r = (NameIds *)(p + sizeof(Record));
                if (build) {
                    s32 kind = -1;
                    switch (r->kind) {
                    case 1:
                        kind = 1;
                        break;
                    case 2:
                        kind = 2;
                        break;
                    }
                    func_002657C0(Octaword_fromText(r->name), r->id, kind);
                }
                break;
            }
            case 0x8008: {
                TextRecord *r = (TextRecord *)p;
                if (build)
                    func_002668F4(r->text, r->id, 0);
                break;
            }
            case 0x8009: {
                NameIds *r = (NameIds *)(p + sizeof(Record));
                if (build)
                    func_00266970(Octaword_fromText(r->name), r->id);
                break;
            }
            case 0x800A: {
                NameIds *r = (NameIds *)(p + sizeof(Record));
                if (build)
                    func_00266AAC(Octaword_fromText(r->name));
                break;
            }
            case 0x800B:
                if (build)
                    func_00266C24();
                break;
            }
        } else if (play) {
            if ((u8)type == 8) {
                ViewRecord *r = (ViewRecord *)p;
                ViewKey key;
                key.time = r->time;
                key.value = r->value;
                key.v[0] = Vector(r->v[0]);
                key.v[1] = Vector(r->v[1]);
                key.v[2] = Vector(r->v[2]);
                func_002654AC(key, r->id);
            } else if ((u8)type == 9) {
                IdRecord *r = (IdRecord *)p;
                CutKey key;
                key.time = r->time;
                key.id = r->id;
                func_002666CC(key);
            } else {
                Pose pose;
                switch ((u16)type) {
                case 7: {
                    PoseRecord *r = (PoseRecord *)p;
                    func_002655B4(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.pos = Point(r->pos);
                    pose.rot = Scale(Vec4(r->rot.x, r->rot.y, r->rot.z, r->rot.w), 1.0f / 4096.0f);
                    pose.scale = Scale(Vec4(r->scale.x, r->scale.y, r->scale.z, 1.0f), 1.0f / 4096.0f);
                    pose.flag = r->flag != 0;
                    func_00265470(r->id, r->part, pose);
                    break;
                }
                case 2: {
                    PoseRecord *r = (PoseRecord *)p;
                    func_002655B4(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.pos = Point(r->pos);
                    pose.flag = false;
                    func_00265470(r->id, r->part, pose);
                    break;
                }
                case 4: {
                    TurnRecord *r = (TurnRecord *)p;
                    func_002655B4(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.rot = Rotation(r->rot);
                    pose.flag = false;
                    func_00265470(r->id, r->part, pose);
                    break;
                }
                case 6: {
                    PoseRecord *r = (PoseRecord *)p;
                    func_002655B4(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.pos = Point(r->pos);
                    pose.rot = Rotation(r->rot);
                    pose.flag = false;
                    func_00265470(r->id, r->part, pose);
                    break;
                }
                case 10: {
                    KeyRecord *r = (KeyRecord *)p;
                    Pose key;
                    key.time = r->time;
                    u128 rot = Rotation(r->rot);
                    u128 pos = Point(r->pos);
                    u128 scale = Vec4(r->scale.x / 4096.0f, r->scale.y / 4096.0f, r->scale.z / 4096.0f, 1.0f);
                    key.rot = rot;
                    key.pos = pos;
                    key.scale = scale;
                    key.flag = false;
                    func_002656D0(r->id, key);
                    break;
                }
                case 11: {
                    IdRecord *r = (IdRecord *)p;
                    IdKey key;
                    key.time = r->time;
                    key.id = r->value;
                    func_00265720(r->id, key);
                    break;
                }
                case 12: {
                    IdRecord *r = (IdRecord *)p;
                    IdKey key;
                    key.time = r->time;
                    key.id = r->value;
                    func_00265770(r->id, key);
                    break;
                }
                case 13: {
                    FlagRecord *r = (FlagRecord *)p;
                    Pose key;
                    key.time = r->time;
                    u128 scale = Vec4(1.0f, 1.0f, 1.0f, 1.0f);
                    u128 pos = Point(r->pos);
                    u128 rot = Rotation(r->rot);
                    key.scale = scale;
                    key.pos = pos;
                    key.rot = rot;
                    key.flag = r->flag != 0;
                    func_00266864(r->id, key);
                    break;
                }
                case 14: {
                    ColorRecord *r = (ColorRecord *)p;
                    f32 time = r->time;
                    ColorKey key(r->color.r, r->color.g, r->color.b, r->color.a, time);
                    func_0026681C(r->id, key);
                    break;
                }
                case 15: {
                    IdRecord *r = (IdRecord *)p;
                    IdKey key;
                    key.time = r->time;
                    key.id = r->value;
                    func_002667D4(r->id, key);
                    break;
                }
                case 16: {
                    IdRecord2 *r = (IdRecord2 *)p;
                    IdKey key;
                    key.time = r->time;
                    key.id = r->value;
                    func_00266928(r->id, key);
                    break;
                }
                case 17: {
                    IdRecord *r = (IdRecord *)p;
                    IdKey key;
                    key.time = r->time;
                    key.id = r->value;
                    func_00266A2C(r->id, key);
                    break;
                }
                case 18: {
                    KeyRecord *r = (KeyRecord *)p;
                    VecKey key;
                    key.time = r->time;
                    key.v = Vector(r->pos);
                    func_002668AC(r->id, key);
                    break;
                }
                case 19: {
                    KeyRecord *r = (KeyRecord *)p;
                    Pose key;
                    key.time = r->time;
                    u128 scale = Vec4(r->scale.x / 128.0f, r->scale.y / 128.0f, r->scale.z / 128.0f, 0.0f);
                    u128 pos = Point(r->pos);
                    u128 rot = Rotation(r->rot);
                    key.scale = scale;
                    key.pos = pos;
                    key.rot = rot;
                    key.flag = r->flag != 0;
                    func_00266B4C(r->id, key);
                    break;
                }
                case 20: {
                    ColorRecord *r = (ColorRecord *)p;
                    f32 time = r->time;
                    ColorKey key(r->color.r, r->color.g, r->color.b, r->color.a, time);
                    func_00266B94(r->id, key);
                    break;
                }
                case 21: {
                    IdRecord *r = (IdRecord *)p;
                    IdKey key;
                    key.time = r->time;
                    key.id = r->value;
                    func_00266BDC(r->id, key);
                    break;
                }
                case 22: {
                    FadeRecord *r = (FadeRecord *)p;
                    ColorKey key(r->time, r->color[0], r->color[1], r->color[2], r->color[3]);
                    func_00266C84(key);
                    break;
                }
                case 23: {
                    Vec4Record *r = (Vec4Record *)p;
                    VecKey key;
                    f32 time = r->time;
                    key.v = Vec4(r->x, r->y, r->z, r->w);
                    key.time = time;
                    func_00266CBC(key);
                    break;
                }
                }
            }
        }
        p += ((Record *)p)->size;
    }
}
}
