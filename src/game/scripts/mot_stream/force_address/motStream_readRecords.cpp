/*
 * The reader of the records of a demo.
 * matching device: built with the addresses of fields in registers.
 */
#include "game/scripts/mot_stream.h"
#include "game/scripts/mot_stream_records.h"

using simd::Octaword;

typedef float Floats __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: ppacw through asm for the two pairs, which fixes the packing order. */
static inline u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline u128 scale(u128 v, f32 s)
{
    Floats t;
    return (u128)__builtin_mips5900_vmulf(15, (Floats)v, s, t);
}

static inline u128 point(const RecordVector &p) { return makeVector(p.x, p.y, p.z, 1.0f); }
static inline u128 vector(const RecordVector &p) { return makeVector(p.x, p.y, p.z, 0.0f); }
static inline u128 rotation(const Fixed4 &r)
{
    return makeVector(r.x / 4096.0f, r.y / 4096.0f, r.z / 4096.0f, r.w / 4096.0f);
}

/* matching device: a plain u16 member keeps the type in a halfword register, as retail does. */
struct TypeBits { u16 v; };

/* matching device: one and instruction, because the compiler would shorten the mask to andi. */
static inline s32 highBit(const u16 &type)
{
    s32 r;
    asm("and %0,%1,%2" : "=r"(r) : "r"(type), "r"(-0x8000));
    return r;
}

/* The two orders in which retail fills a color. */
static inline void setColorAndTime(ColorKey &key, u8 red, u8 green, u8 blue, u8 alpha, f32 time)
{
    key.channel[0] = red;
    key.channel[1] = green;
    key.channel[2] = blue;
    key.channel[3] = alpha;
    key.time = time;
}
static inline void setTimeAndColor(ColorKey &key, f32 time, u8 red, u8 green, u8 blue, u8 alpha)
{
    key.time = time;
    key.channel[0] = red;
    key.channel[1] = green;
    key.channel[2] = blue;
    key.channel[3] = alpha;
}

extern "C" {

Octaword Octaword_fromText(const char *text) throw();

/* the models and textures that come with a demo */
void *i3rTable();                                                      /* the table of the models */
s32 I3rTable_add(void *table, const Octaword &name, void *data, f32 from, f32 to);
void I3rTable_remove(void *table, const Octaword &name, void *data);          /* takes a model out */
void *getTexDb();                                                      /* the table of the textures */
void TexDb_add(void *table, const char *name, void *data, s32);
void TexDb_remove(void *table, const char *name, void *data);              /* takes textures out */

/* The functions of mot_stream.cpp; there the structures come as pointers. */
s32 motStream_addActor(const Octaword &name, const Octaword &modelName, const Octaword &placeName);
s32 motStream_addActorNode(s32 actor, const Octaword &name);
s32 motStream_addEffect(const Octaword &name, const Octaword &effectName, s32 repeats);
void motStream_addFace(const Octaword &name, const Octaword &texture);
void motStream_addLight(const Octaword &name, s32 kind, s32 mask);
void motStream_runScript(const char *text, s32 size, const char *name);
void motStream_addValue(const Octaword &name, s32 unused);
void motStream_addPlane(const Octaword &name);
void motStream_addFog();
void motStream_addCamKey(const CamKey &key, s32 camera);
void motStream_addCamSwitchKey(const CamSwitchKey &key);
void motStream_getLastActorKey(u16 actor, u16 node, PoseKey &out);
void motStream_addActorKey(u16 actor, u16 node, const PoseKey &key);
void motStream_addEffectKey(s32 effect, const PoseKey &key);
void motStream_addEffectState(s32 effect, const IntKey &key);
void motStream_addFaceKey(s32 face, const IntKey &key);
void motStream_addLightKey(s32 light, const PoseKey &key);
void motStream_addLightColor(s32 light, const ColorKey &key);
void motStream_addLightState(s32 light, const IntKey &key);
void motStream_addActorVisibility(s32 actor, const IntKey &key);
void motStream_addValueKey(s32 value, const IntKey &key);
void motStream_addLightParameters(s32 light, const Float4Key &key);
void motStream_addPlaneKey(s32 plane, const PoseKey &key);
void motStream_addPlaneColor(s32 plane, const ColorKey &key);
void motStream_addPlaneVisibility(s32 plane, const IntKey &key);
void motStream_addFogColor(const ColorKey &key);
void motStream_addFogParameters(const Float4Key &key);

/*
 * Reads a list of records. create: the records with the high bit make their parts of the demo; without it the models and
 * textures among them are given back. addKeys: the keys are added.
 */
void motStream_readRecords(u8 *record, u8 create, u8 addKeys)
{
    for (s32 word = ((Record *)record)->type; word; word = ((Record *)record)->type) {
        TypeBits bits;
        bits.v = word;
        const u16 &type = bits.v;
        u16 makesPart = highBit(type);
        if (makesPart) {
            switch ((u16)type) {
            case RECORD_ACTOR: {
                ActorRecord *r = (ActorRecord *)record;
                if (create)
                    motStream_addActor(Octaword_fromText(r->name), Octaword_fromText(r->model), Octaword_fromText(r->place));
                break;
            }
            case RECORD_NODE: {
                NodeRecord *r = (NodeRecord *)record;
                if (create)
                    motStream_addActorNode(r->actor, Octaword_fromText(r->name));
                break;
            }
            case RECORD_MODEL_DATA: {
                Blob *r = (Blob *)(record + sizeof(Record));
                u8 *data = r->data();
                if (create)
                    I3rTable_add(i3rTable(), Octaword_fromText(r->name), data, 0.0f, 10000.0f);
                else
                    I3rTable_remove(i3rTable(), Octaword_fromText(r->name), data);
                record = r->next();
                continue;
            }
            case RECORD_TEXTURE_DATA: {
                Blob *r = (Blob *)(record + sizeof(Record));
                u8 *data = r->data();
                if (create)
                    TexDb_add(getTexDb(), r->name, data, 1);
                else
                    TexDb_remove(getTexDb(), r->name, data);
                record = r->next();
                continue;
            }
            case RECORD_EFFECT: {
                EffectMaker *r = (EffectMaker *)(record + sizeof(Record));
                if (create)
                    motStream_addEffect(Octaword_fromText(r->name), Octaword_fromText(r->effect), r->repeats);
                break;
            }
            case RECORD_FACE: {
                FaceMaker *r = (FaceMaker *)(record + sizeof(Record));
                if (create)
                    motStream_addFace(Octaword_fromText(r->name), Octaword_fromText(r->texture));
                break;
            }
            case RECORD_LIGHT: {
                LightMaker *r = (LightMaker *)(record + sizeof(Record));
                if (create) {
                    s32 mask = -1;
                    switch (r->mask) {
                    case 1:
                        mask = 1;
                        break;
                    case 2:
                        mask = 2;
                        break;
                    }
                    motStream_addLight(Octaword_fromText(r->name), r->kind, mask);
                }
                break;
            }
            case RECORD_SCRIPT: {
                ScriptRecord *r = (ScriptRecord *)record;
                if (create)
                    motStream_runScript(r->text, r->textSize, 0);
                break;
            }
            case RECORD_VALUE: {
                ValueMaker *r = (ValueMaker *)(record + sizeof(Record));
                if (create)
                    motStream_addValue(Octaword_fromText(r->name), r->unknown_20);
                break;
            }
            case RECORD_PLANE: {
                PlaneMaker *r = (PlaneMaker *)(record + sizeof(Record));
                if (create)
                    motStream_addPlane(Octaword_fromText(r->name));
                break;
            }
            case RECORD_FOG:
                if (create)
                    motStream_addFog();
                break;
            }
        } else if (addKeys) {
            if ((u8)type == KEY_CAMERA) {
                CameraRecord *r = (CameraRecord *)record;
                CamKey key;
                key.time = r->time;
                key.fieldOfView = r->fieldOfView;
                key.eye = vector(r->eye);
                key.direction = vector(r->direction);
                key.down = vector(r->down);
                motStream_addCamKey(key, r->id);
            } else if ((u8)type == KEY_CAMERA_SWITCH) {
                IdRecord *r = (IdRecord *)record;
                CamSwitchKey key;
                key.time = r->time;
                key.camera = r->id;
                motStream_addCamSwitchKey(key);
            } else {
                PoseKey pose;
                switch ((u16)type) {
                case KEY_NODE_ALL: {
                    PoseRecord *r = (PoseRecord *)record;
                    motStream_getLastActorKey(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.position = point(r->pos);
                    pose.rotation = scale(makeVector(r->rot.x, r->rot.y, r->rot.z, r->rot.w), 1.0f / 4096.0f);
                    pose.scale = scale(makeVector(r->scale.x, r->scale.y, r->scale.z, 1.0f), 1.0f / 4096.0f);
                    pose.jumps = r->flag != 0;
                    motStream_addActorKey(r->id, r->part, pose);
                    break;
                }
                case KEY_NODE_POSITION: {
                    PoseRecord *r = (PoseRecord *)record;
                    motStream_getLastActorKey(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.position = point(r->pos);
                    pose.jumps = false;
                    motStream_addActorKey(r->id, r->part, pose);
                    break;
                }
                case KEY_NODE_ROTATION: {
                    TurnRecord *r = (TurnRecord *)record;
                    motStream_getLastActorKey(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.rotation = rotation(r->rot);
                    pose.jumps = false;
                    motStream_addActorKey(r->id, r->part, pose);
                    break;
                }
                case KEY_NODE_POSITION_ROTATION: {
                    PoseRecord *r = (PoseRecord *)record;
                    motStream_getLastActorKey(r->id, r->part, pose);
                    pose.time = r->time;
                    pose.position = point(r->pos);
                    pose.rotation = rotation(r->rot);
                    pose.jumps = false;
                    motStream_addActorKey(r->id, r->part, pose);
                    break;
                }
                case KEY_EFFECT: {
                    KeyRecord *r = (KeyRecord *)record;
                    PoseKey key;
                    key.time = r->time;
                    u128 turn = rotation(r->rot);
                    u128 place = point(r->pos);
                    u128 size = makeVector(r->scale.x / 4096.0f, r->scale.y / 4096.0f, r->scale.z / 4096.0f, 1.0f);
                    key.rotation = turn;
                    key.position = place;
                    key.scale = size;
                    key.jumps = false;
                    motStream_addEffectKey(r->id, key);
                    break;
                }
                case KEY_EFFECT_STATE: {
                    IdRecord *r = (IdRecord *)record;
                    IntKey key;
                    key.time = r->time;
                    key.value = r->value;
                    motStream_addEffectState(r->id, key);
                    break;
                }
                case KEY_FACE: {
                    IdRecord *r = (IdRecord *)record;
                    IntKey key;
                    key.time = r->time;
                    key.value = r->value;
                    motStream_addFaceKey(r->id, key);
                    break;
                }
                case KEY_LIGHT: {
                    FlagRecord *r = (FlagRecord *)record;
                    PoseKey key;
                    key.time = r->time;
                    u128 size = makeVector(1.0f, 1.0f, 1.0f, 1.0f);
                    u128 place = point(r->pos);
                    u128 turn = rotation(r->rot);
                    key.scale = size;
                    key.position = place;
                    key.rotation = turn;
                    key.jumps = r->flag != 0;
                    motStream_addLightKey(r->id, key);
                    break;
                }
                case KEY_LIGHT_COLOR: {
                    ColorRecord *r = (ColorRecord *)record;
                    f32 time = r->time;
                    ColorKey key;
                    setColorAndTime(key, r->color.r, r->color.g, r->color.b, r->color.a, time);
                    motStream_addLightColor(r->id, key);
                    break;
                }
                case KEY_LIGHT_STATE: {
                    IdRecord *r = (IdRecord *)record;
                    IntKey key;
                    key.time = r->time;
                    key.value = r->value;
                    motStream_addLightState(r->id, key);
                    break;
                }
                case KEY_ACTOR_VISIBILITY: {
                    VisibilityRecord *r = (VisibilityRecord *)record;
                    IntKey key;
                    key.time = r->time;
                    key.value = r->value;
                    motStream_addActorVisibility(r->id, key);
                    break;
                }
                case KEY_VALUE: {
                    IdRecord *r = (IdRecord *)record;
                    IntKey key;
                    key.time = r->time;
                    key.value = r->value;
                    motStream_addValueKey(r->id, key);
                    break;
                }
                case KEY_LIGHT_PARAMETERS: {
                    KeyRecord *r = (KeyRecord *)record;
                    Float4Key key;
                    key.time = r->time;
                    key.value = vector(r->pos);
                    motStream_addLightParameters(r->id, key);
                    break;
                }
                case KEY_PLANE: {
                    KeyRecord *r = (KeyRecord *)record;
                    PoseKey key;
                    key.time = r->time;
                    u128 size = makeVector(r->scale.x / 128.0f, r->scale.y / 128.0f, r->scale.z / 128.0f, 0.0f);
                    u128 place = point(r->pos);
                    u128 turn = rotation(r->rot);
                    key.scale = size;
                    key.position = place;
                    key.rotation = turn;
                    key.jumps = r->flag != 0;
                    motStream_addPlaneKey(r->id, key);
                    break;
                }
                case KEY_PLANE_COLOR: {
                    ColorRecord *r = (ColorRecord *)record;
                    f32 time = r->time;
                    ColorKey key;
                    setColorAndTime(key, r->color.r, r->color.g, r->color.b, r->color.a, time);
                    motStream_addPlaneColor(r->id, key);
                    break;
                }
                case KEY_PLANE_VISIBILITY: {
                    IdRecord *r = (IdRecord *)record;
                    IntKey key;
                    key.time = r->time;
                    key.value = r->value;
                    motStream_addPlaneVisibility(r->id, key);
                    break;
                }
                case KEY_FOG_COLOR: {
                    FadeRecord *r = (FadeRecord *)record;
                    ColorKey key;
                    setTimeAndColor(key, r->time, r->color[0], r->color[1], r->color[2], r->color[3]);
                    motStream_addFogColor(key);
                    break;
                }
                case KEY_FOG_PARAMETERS: {
                    Vec4Record *r = (Vec4Record *)record;
                    Float4Key key;
                    f32 time = r->time;
                    key.value = makeVector(r->x, r->y, r->z, r->w);
                    key.time = time;
                    motStream_addFogParameters(key);
                    break;
                }
                }
            }
        }
        record += ((Record *)record)->size;
    }
}

}
