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

extern int MonkeyPacks_request(void *, int);
extern s32 MonkeyPacks_isLoaded(void *, int, int);
extern void Puppet_setPosition(CastActor *, s128 *);

/* Starts loading the monkey with this number for a slot of the cast; with the last argument set it waits until the
 * monkey is loaded. */
void castKeeper_requestActor(Cast *cast, int slot, int id, u8 mode) {
    if (!cast->slots[slot].state) {
        cast->slots[slot].handle = MonkeyPacks_request(cast->manager, id);
        MonkeyPacks_isLoaded(cast->manager, cast->slots[slot].handle, mode);
        if (mode)
            cast->slots[slot].state = 2;
        else
            cast->slots[slot].state = 1;
    }
}

/* Places an actor in the world; the slot must have an actor. */
void castKeeper_setActorPosition(Cast *cast, int slot, s128 value) {
    Puppet_setPosition(cast->slots[slot].actor, &value);
}

/* Direction in which an actor looks, or zero if the slot is empty. */
s128 castKeeper_getActorDirection(Cast *cast, int slot) {
    CastActor *actor = cast->slots[slot].actor;
    if (!actor)
        return m2c_ee_vec4_bits(0, 0, 0, 0);
    return actor->direction;
}

typedef struct { u8 pad[0x48]; s8 *switchData; } Camera; /* cameraKeeper, see camera_keeper.cpp */
extern void cameraKeeper_showTrackFrame(Camera *, int, int);

/* Puts the film camera where it was recorded for this frame, 60 frames to a second; used while a film plays or is
 * edited. */
void cameraKeeper_showFrame(Camera *camera, int frame) {
    cameraKeeper_showTrackFrame(camera, camera->switchData[frame], frame);
}

extern void MonkeyPacks_deletePuppet(void *, int);
extern void MonkeyPacks_release(void *, int);

/* Deletes the figure in a slot of the cast and releases its loaded files. */
void castKeeper_removeActor(Cast *cast, int slot) {
    switch (cast->slots[slot].state) {
    case 1:
        break;
    case 3:
        MonkeyPacks_deletePuppet(cast->manager, cast->slots[slot].handle);
        /* fall through */
    case 2:
        MonkeyPacks_release(cast->manager, cast->slots[slot].handle);
    }
    cast->slots[slot].actor = 0;
    cast->slots[slot].state = 0;
}

extern void MemoryManager_free(void *);
extern void MonkeyPacks_close(void *);
extern void MonkeyPacks_destruct(void *);
extern void operator_delete(void *);

/* Frees the recordings of the actors and all loaded monkeys when the film mode ends. */
void castKeeper_exit(Cast *cast) {
    int i;
    for (i = 0; i < 4; ++i)
        MemoryManager_free(cast->tracks[i]);
    for (i = 0; i < 6; ++i)
        if (cast->slots[i].state)
            MonkeyPacks_release(cast->manager, cast->slots[i].handle);
    if (cast->manager) {
        void *manager;
        MonkeyPacks_close(cast->manager);
        manager = cast->manager;
        if (manager) {
            MonkeyPacks_destruct(manager);
            operator_delete(manager);
        }
        cast->manager = 0;
    }
}

typedef struct { u16 a, b; char text[64]; } Entry;
extern int strlen_call(const char *) __asm__("strlen"); /* Tells whether the film has no spoken lines yet; the word screen asks about replacing them otherwise. */
/* a call of strlen; under its own name the compiler would only look at the first letter */
int captionKeeper_isEmpty(Entry **entries) {
    int i;
    for (i = 0; i < 15; ++i)
        if (strlen_call((*entries)[i].text))
            return 0;
    return 1;
}

extern void castKeeper_setActorDirection(Cast *, int, s128);
extern void *castKeeper_getMotionName(void *, Cast *, int);
extern int Puppet_setMotion(CastActor *, void *, int, int, float);
extern void Puppet_applyMotions(CastActor *);
extern f32 Puppet_getMotionLength(CastActor *, int, int);

/* Puts one actor into the place, direction and motion recorded for this frame, or stops its motion if the frame is
 * behind the end of the film. */
void castKeeper_showActorFrame(Cast *cast, int slot, int frame) {
    if (cast->slots[slot].actor) {
        if (frame >= D_006A59F8->frames) {
            cast->slots[slot].actor->hidden = 1;
        } else if (frame >= 0) {
            CastActor *actor;
            s128 name[2];
            CastFrame **track = (CastFrame **)(slot * 4 + (unsigned)cast + 0x60);
            castKeeper_setActorPosition(cast, slot, m2c_ee_vec4_bits(track[1][frame].x, 0, track[1][frame].z, 0));
            castKeeper_setActorDirection(cast, slot, m2c_ee_vec4_bits(track[1][frame].dirX, 0, track[1][frame].dirZ, 0));
            actor = cast->slots[slot].actor;
            castKeeper_getMotionName(name, cast, track[1][frame].motion);
            if (Puppet_setMotion(actor, name, 0, 0, track[1][frame].time)) {
                Puppet_applyMotions(actor);
            }
            Puppet_getMotionLength(actor, 0, 0);
            cast->slots[slot].actor->time = track[1][frame].time;
            cast->slots[slot].actor->hidden = 0;
        }
    }
}

extern char D_006C40B8[], D_006C4090[], D_006C40A8[];
extern void Octaword_fromText(Name *, char *);
extern void *operator_new(int);
extern void MonkeyPacks_construct(void *);
extern void MonkeyPacks_open(void *, int, int);
extern void *MemoryManager_allocate(int, char *, char *);
extern void castKeeper_clearTracks(Cast *);

/* Opens the loader for six monkeys, empties the six actor slots and allocates four tracks with one record of place and
 * motion per frame. */
void castKeeper_init(Cast *cast) {
    int i, j;
    void *manager = operator_new(200);
    MonkeyPacks_construct(manager);
    cast->manager = manager;
    MonkeyPacks_open(manager, 0, 6);
    for (i = 0; i < 6; ++i) {
        cast->slots[i].state = 0;
        cast->slots[i].actor = 0;
    }
    for (j = 0; j < 4; ++j) {
        Name name;
        cast->tracks[j] = MemoryManager_allocate(sizeof(CastFrame) * D_006A59F8->frames, D_006C40A8, D_006C4090);
        Octaword_fromText(&name, D_006C40B8);
        cast->names[j] = name;
    }
    castKeeper_clearTracks(cast);
}
