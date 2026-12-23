#include "common.h"
#include "m2c_ee_packed.h"
#include "cinema_clock.h"

typedef struct {
    float x, z, dirX, dirZ, time;
    short motion, unknown;
} CastFrame;

typedef struct {
    u8 pad[0x50];
    s128 direction;
    u8 pad60[0xA0];
    float time;
    u8 pad104[0x19], hidden;
} CastActor;

typedef struct {
    int state, handle;
    CastActor *actor;
    int unknown;
} CastSlot;

typedef struct { s128 part[2]; } Name;

typedef struct {
    void *manager;
    CastSlot slots[6];
    CastFrame *tracks[4];
    Name names[4];
} Cast;

extern int func_0025D6A4(void *, int);
extern s32 func_0025D878(void *, int, int);
extern void func_00276234(CastActor *, s128 *);

void func_001177C8(Cast *cast, int slot, int id, u8 mode) {
    if (!cast->slots[slot].state) {
        cast->slots[slot].handle = func_0025D6A4(cast->manager, id);
        func_0025D878(cast->manager, cast->slots[slot].handle, mode);
        if (mode)
            cast->slots[slot].state = 2;
        else
            cast->slots[slot].state = 1;
    }
}

void func_00117A28(Cast *cast, int slot, s128 value) {
    func_00276234(cast->slots[slot].actor, &value);
}

s128 func_00117AA0(Cast *cast, int slot) {
    CastActor *actor = cast->slots[slot].actor;
    if (!actor)
        return m2c_ee_vec4_bits(0, 0, 0, 0);
    return actor->direction;
}

typedef struct { u8 pad[0x48]; s8 *switchData; } Camera; /* cameraKeeper, see camera_keeper.cpp */
extern void func_001155EC(Camera *, int, int);

void func_001151C0(Camera *camera, int frame) {
    func_001155EC(camera, camera->switchData[frame], frame);
}

extern void func_0025DF0C(void *, int);
extern void func_0025D738(void *, int);

void func_001179A8(Cast *cast, int slot) {
    switch (cast->slots[slot].state) {
    case 1:
        break;
    case 3:
        func_0025DF0C(cast->manager, cast->slots[slot].handle);
        /* fall through */
    case 2:
        func_0025D738(cast->manager, cast->slots[slot].handle);
    }
    cast->slots[slot].actor = 0;
    cast->slots[slot].state = 0;
}

extern void func_0036EDE8(void *);
extern void func_0025D618(void *);
extern void func_0025D548(void *);
extern void func_0041A3B0(void *);

void func_00116760(Cast *cast) {
    int i;
    for (i = 0; i < 4; ++i)
        func_0036EDE8(cast->tracks[i]);
    for (i = 0; i < 6; ++i)
        if (cast->slots[i].state)
            func_0025D738(cast->manager, cast->slots[i].handle);
    if (cast->manager) {
        void *manager;
        func_0025D618(cast->manager);
        manager = cast->manager;
        if (manager) {
            func_0025D548(manager);
            func_0041A3B0(manager);
        }
        cast->manager = 0;
    }
}

typedef struct { u16 a, b; char text[64]; } Entry;
extern int func_0042CE60(const char *);
int func_001162BC(Entry **entries) {
    int i;
    for (i = 0; i < 15; ++i)
        if (func_0042CE60((*entries)[i].text))
            return 0;
    return 1;
}

extern void func_00117A68(Cast *, int, s128);
extern void *func_00116B30(void *, Cast *, int);
extern int func_00276B68(CastActor *, void *, int, int, float);
extern void func_002767F4(CastActor *);
extern f32 func_002773D4(CastActor *, int, int);

void func_001169DC(Cast *cast, int slot, int frame) {
    if (cast->slots[slot].actor) {
        if (frame >= D_006A59F8->frames) {
            cast->slots[slot].actor->hidden = 1;
        } else if (frame >= 0) {
            CastActor *actor;
            s128 name[2];
            CastFrame **track = (CastFrame **)(slot * 4 + (unsigned)cast + 0x60);
            func_00117A28(cast, slot, m2c_ee_vec4_bits(track[1][frame].x, 0, track[1][frame].z, 0));
            func_00117A68(cast, slot, m2c_ee_vec4_bits(track[1][frame].dirX, 0, track[1][frame].dirZ, 0));
            actor = cast->slots[slot].actor;
            func_00116B30(name, cast, track[1][frame].motion);
            if (func_00276B68(actor, name, 0, 0, track[1][frame].time)) {
                func_002767F4(actor);
            }
            func_002773D4(actor, 0, 0);
            cast->slots[slot].actor->time = track[1][frame].time;
            cast->slots[slot].actor->hidden = 0;
        }
    }
}

extern char D_006C40B8[], D_006C4090[], D_006C40A8[];
extern void Octaword_fromText(Name *, char *);
extern void *func_0041B800(int);
extern void func_0025D4FC(void *);
extern void func_0025D55C(void *, int, int);
extern void *func_0036EDAC(int, char *, char *);
extern void func_00116860(Cast *);

void func_0011666C(Cast *cast) {
    int i, j;
    void *manager = func_0041B800(200);
    func_0025D4FC(manager);
    cast->manager = manager;
    func_0025D55C(manager, 0, 6);
    for (i = 0; i < 6; ++i) {
        cast->slots[i].state = 0;
        cast->slots[i].actor = 0;
    }
    for (j = 0; j < 4; ++j) {
        Name name;
        cast->tracks[j] = func_0036EDAC(sizeof(CastFrame) * D_006A59F8->frames, D_006C40A8, D_006C4090);
        Octaword_fromText(&name, D_006C40B8);
        cast->names[j] = name;
    }
    func_00116860(cast);
}
