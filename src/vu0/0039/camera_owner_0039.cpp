#ifndef CAMERA_OWNER_CTOR
/* matching device: -mvu0-use-vf1-vf31 enables the vector additions. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
struct Matrix { s128 x, y, z, w; };
struct VehicleEntity;
struct Link { char *vt; VehicleEntity *owner; };
struct Camera {
    void *vt;
    u8 pad4[0x90];
    VehicleEntity *owner;
    bool active;
    s32 state;
    u8 padA0[0x20];
};
struct Model {
    u8 pad0[0x10];
    void *link;
    u8 pad14[0x8D];
    bool active;
    u8 padA2[0xE];
    f32 size;
    u8 padB4[0x60];
    f32 rate;
    u8 pad118[0x68];
};
struct Params {
    Name name;
    bool raised;
    u8 pad21[8];
    bool overridePos;
    s128 pos;
};
struct Actor { u8 pad[0x20]; s128 pos, direction; };
struct Info { u8 pad[0x74]; s32 count; };
struct Record {
    Name first, second, third;
    s16 a, b;
    s32 fields[3];
};
struct Motion {
    s128 direction, pos;
    u8 pad20[0xE4];
    f32 speed, range;
};

/* Layout inferred from the constructor calls and groups of three aligned names. */
struct VehicleEntity {
    void *vt;
    u8 pad4[0x5C];
    f32 count, initial;
    u8 pad68[0x758];
    Motion motion;
    Model *model;
    bool active;
    Matrix first, second;
    Camera *camera;
    f32 field964;
    s32 state, field96C;
    u8 pad970[8];
    f32 field978, field97C;
    u8 pad980[8];
    f32 field988, field98C;
    bool flag990, flag991;
    f32 field994;
    s32 field998;
    Link *link;
    s32 field9A0;
    s128 zero;
    Name name;
    s16 firstIndex, lastIndex;
    s128 axes[6];
    u8 padA50[0x10];
    Record records[7];
    s32 fieldD70;
};

extern "C" {
extern Name D_0071EDD0, D_0071EDF0, D_0071EE10, D_0071EE30;
extern Name D_0071EE50, D_0071EE70, D_0071EE90;
extern Name D_0071EEB0, D_0071EED0, D_0071EEF0;
extern Name D_0071EF10, D_0071EF30, D_0071EF50;
extern Name D_0071EF70, D_0071EF90, D_0071EFB0;
extern Name D_0071EFD0, D_0071EFF0, D_0071F010;
extern Name D_0071F030, D_0071F050, D_0071F070;
extern Name D_0071F090, D_0071F0B0, D_0071F0D0;
extern char VehicleEntity_robot_vtable[], RobotPuppetListener_vtable[], RobotCamera_vtable[], D_0071F0F0[];
extern Name D_00699E10;
extern s32 stagePlaceholders;
void VehicleEntity_construct_base(VehicleEntity *, Params *, u32, const Name &, s32);
void RigidBody_construct(Motion *);
void Matrix_construct(Matrix *);
void Octaword_fromText(Name *, const char *);
void RobotJet_construct(Record *);
void RigidBody_setBoxMass(Motion *, f32, f32, f32, f32);
s32 VehicleEntitySettings_getSpawnName(Params *);
Actor *PlaceholderTable_find(s32, s32);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void Puppet_construct(Model *, VehicleEntity *, s128, s128, const Name &, const Name &);
void Puppet_addShapes(Model *, const Name &);
f32 vehicle_speedFromKmh(f32);
Info *VehicleEntity_getConfig(VehicleEntity *);
void VehicleWarpIn_start(void *, s128);
void VehicleEntity_robot_playMotion(VehicleEntity *, s32);
void Camera_construct_base(Camera *, const Name &);
void cameras_add(Camera *);
}

static inline s128 add(s128 a, s128 b)
{
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a);
}

/* matching device: copy each name through a two-quadword temporary. */
static inline Name readName(const Name &src) { return src; }

/* matching device: compile the two constructor entries separately so they share
   source without inlining their local copies into a wrapper. */
#define CAMERA_OWNER_CTOR VehicleEntity_robot_construct_base
#include "camera_owner_0039.cpp"
#undef CAMERA_OWNER_CTOR
#define CAMERA_OWNER_CTOR VehicleEntity_robot_construct
#include "camera_owner_0039.cpp"
#undef CAMERA_OWNER_CTOR
#else
extern "C" void CAMERA_OWNER_CTOR(VehicleEntity *self, Params *params)
{
    /* matching device: end the key lifetime before copying the record names. */
    {
        Name key = D_0071EDD0;
        VehicleEntity_construct_base(self, params, sizeof(VehicleEntity), key, 3);
        self->vt = VehicleEntity_robot_vtable;
        RigidBody_construct(&self->motion);
        Matrix_construct(&self->first);
        Matrix_construct(&self->second);
        self->field998 = 0;
        self->field9A0 = 0;
        Octaword_fromText(&self->name, D_0071F0F0);
        self->lastIndex = self->firstIndex = -1;
        /* matching device: preserve the empty construction loop over the six axes. */
        s32 left = 5;
        do {} while (--left != -1);
        Record *entry = self->records;
        s32 i = 6;
        do {
            RobotJet_construct(entry++);
        } while (--i != -1);
        self->fieldD70 = 0;
        RigidBody_setBoxMass(&self->motion, 1.0f, 20.0f, 40.0f, 20.0f);

        /* matching device: pack the six signed axes from scalar float pairs. */
        self->axes[0] = m2c_ee_vec4_bits(1, 0, 0, -10);
        self->axes[1] = m2c_ee_vec4_bits(-1, 0, 0, -10);
        self->axes[2] = m2c_ee_vec4_bits(0, 0, 1, -10);
        self->axes[3] = m2c_ee_vec4_bits(0, 0, -1, -10);
        self->axes[4] = m2c_ee_vec4_bits(0, 1, 0, -10);
        self->axes[5] = m2c_ee_vec4_bits(0, -1, 0, -10);
        self->zero = m2c_ee_vec4_bits(0, 0, 0, 0);

        Actor *actor = PlaceholderTable_find(stagePlaceholders, VehicleEntitySettings_getSpawnName(params));
        self->motion.pos = add(actor->pos, m2c_ee_vec4_bits(0, 20, 0, 0));
        if (params->raised)
            self->motion.pos = add(self->motion.pos, m2c_ee_vec4_bits(0, 30, 0, 0));
        if (params->overridePos)
            self->motion.pos = add(params->pos, m2c_ee_vec4_bits(0, 50, 0, 0));
        self->motion.direction = actor->direction;
        Matrix transform;
        Matrix_construct(&transform);
        Matrix_fromQuaternion(&transform, actor->direction);
        s128 pos = actor->pos;
        /* matching device: replace the W lane while preserving XYZ. */
        s128 pair = m2c_ee_ppacw_bits(1.0f, pos);
        transform.w = m2c_ee_pcpyld(m2c_ee_prot3w(pair), pos);

        Model *model = new Model;
        s128 z = transform.z;
        s128 w = transform.w;
        key = D_0071EDF0;
        Puppet_construct(model, self, w, z, key, D_00699E10);
        self->model = model;
        key = D_0071EE10;
        Puppet_addShapes(model, key);
        self->model->active = false;
        self->model->rate = 0.3f;
        self->model->size = 15.0f;
        Link *link = new Link;
        link->vt = RobotPuppetListener_vtable;
        link->owner = self;
        self->link = link;
        self->model->link = link;
        self->motion.speed = vehicle_speedFromKmh(150.1f);
        self->motion.range = 800.0f;
        self->active = false;
        self->field978 = 0;
        self->field97C = 0;
        self->field988 = 0;
        self->field98C = 0;
        self->flag990 = false;
        self->flag991 = false;
        self->field96C = 0;
        self->field964 = 0;
        self->field994 = 0;
        self->count = self->initial = VehicleEntity_getConfig(self)->count;
        if (params->raised) {
            self->state = 0;
            VehicleWarpIn_start((u8 *)self + 0x7A0, self->motion.pos);
            VehicleEntity_robot_playMotion(self, 10);
        } else {
            self->state = 1;
        }

        Camera *cam = new Camera;
        key = D_0071EE30;
        Camera_construct_base(cam, key);
        cam->vt = RobotCamera_vtable;
        cam->owner = self;
        cam->active = false;
        cam->state = 0;
        self->camera = cam;
        cameras_add(cam);
    }

    self->records[0].first = readName(D_0071EE50);
    self->records[0].second = readName(D_0071EE70);
    self->records[0].third = readName(D_0071EE90);
    self->records[1].first = readName(D_0071EEB0);
    self->records[1].second = readName(D_0071EED0);
    self->records[1].third = readName(D_0071EEF0);
    self->records[2].first = readName(D_0071EF10);
    self->records[2].second = readName(D_0071EF30);
    self->records[2].third = readName(D_0071EF50);
    self->records[5].first = readName(D_0071EF70);
    self->records[5].second = readName(D_0071EF90);
    self->records[5].third = readName(D_0071EFB0);
    self->records[6].first = readName(D_0071EFD0);
    self->records[6].second = readName(D_0071EFF0);
    self->records[6].third = readName(D_0071F010);
    self->records[3].first = readName(D_0071F030);
    self->records[3].second = readName(D_0071F050);
    self->records[3].third = readName(D_0071F070);
    self->records[4].first = readName(D_0071F090);
    self->records[4].second = readName(D_0071F0B0);
    self->records[4].third = readName(D_0071F0D0);
}
#endif
