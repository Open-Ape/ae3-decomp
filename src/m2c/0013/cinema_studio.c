#include "common.h"

typedef struct { int state, group, file; } Studio;
typedef struct { s128 data[2]; } Name;
extern char D_006C7F50[], D_006C7F60[], D_006C7F70[];
extern void *func_00252E1C(void);
extern void *func_00252CD8(void *, int, int);
extern void func_0026E704(void *, void *);
extern void func_0026EA64(void *);
extern void *func_00281870(void);
extern void *func_00281994(void *);
extern void Octaword_fromText(Name *, char *);
extern void *func_00280190(void *, Name *);
extern void *func_0026E8BC(void *, int);
extern void func_0026AFD8(void *, Name *, void *);
extern void *func_0028A31C(void);
extern void func_0028ACAC(void *);
extern void func_0026E7D8(void *);

int func_00131920(Studio *studio) {
    register void *resource asm("s0") = func_00252E1C();
    Name name;
    s128 pack[1];
    if (studio->state == 1 && func_00252CD8(resource, studio->group, studio->file)) {
        func_0026E704(pack, func_00252CD8(resource, studio->group, studio->file));
        func_0026EA64(pack);
        resource = func_00281994(func_00281870());
        Octaword_fromText(&name, D_006C7F50);
        resource = func_00280190(resource, &name);
        Octaword_fromText(&name, D_006C7F60);
        func_0026AFD8(resource, &name, func_0026E8BC(pack, 0));
        resource = func_00281994(func_00281870());
        Octaword_fromText(&name, D_006C7F50);
        resource = func_00280190(resource, &name);
        func_0028ACAC(func_0028A31C());
        Octaword_fromText(&name, D_006C7F70);
        func_0026AFD8(resource, &name, func_0026E8BC(pack, 1));
        studio->state = 2;
        func_0026E7D8(pack);
        return 1;
    }
    return 0;
}

typedef struct {
    int unknown[3];
    s8 *cues;
    int lastFrame;
} VoiceTrack;

void func_00131B8C(VoiceTrack *track, int frame, int cue) {
    track->cues[frame] = cue;
}

int func_00131B9C(VoiceTrack *track, int frame) {
    return track->cues[frame];
}
