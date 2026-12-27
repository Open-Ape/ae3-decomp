#include "common.h"

typedef struct { int state, group, file; } Studio;
typedef struct { s128 data[2]; } Name;
extern char D_006C7F50[], D_006C7F60[], D_006C7F70[];
extern void *fileReader(void);
extern void *FileReader_getChunk(void *, int, int);
extern void ArchiveReader_construct(void *, void *);
extern void ArchiveReader_addResources(void *);
extern void *getSceneManager(void);
extern void *SceneManager_getFirst(void *);
extern void Octaword_fromText(Name *, char *);
extern void *Scene_findModel(void *, Name *);
extern void *ArchiveReader_getTexture(void *, int);
extern void Model_replaceTexture(void *, Name *, void *);
extern void *getTexDb(void);
extern void TexDb_visitNames(void *);
extern void ArchiveReader_destruct(void *);

/* Checked every frame after a request: once the set is loaded, puts its two pictures, one of them for the floor, on
 * the studio model and returns 1. */
int studioKeeper_applyLoadedSet(Studio *studio) {
    register void *resource asm("s0") = fileReader();
    Name name;
    s128 pack[1];
    if (studio->state == 1 && FileReader_getChunk(resource, studio->group, studio->file)) {
        ArchiveReader_construct(pack, FileReader_getChunk(resource, studio->group, studio->file));
        ArchiveReader_addResources(pack);
        resource = SceneManager_getFirst(getSceneManager());
        Octaword_fromText(&name, D_006C7F50);
        resource = Scene_findModel(resource, &name);
        Octaword_fromText(&name, D_006C7F60);
        Model_replaceTexture(resource, &name, ArchiveReader_getTexture(pack, 0));
        resource = SceneManager_getFirst(getSceneManager());
        Octaword_fromText(&name, D_006C7F50);
        resource = Scene_findModel(resource, &name);
        TexDb_visitNames(getTexDb());
        Octaword_fromText(&name, D_006C7F70);
        Model_replaceTexture(resource, &name, ArchiveReader_getTexture(pack, 1));
        studio->state = 2;
        ArchiveReader_destruct(pack);
        return 1;
    }
    return 0;
}

typedef struct {
    int unknown[3];
    s8 *cues;
    int lastFrame;
} VoiceTrack;

/* Places a sound effect at one frame of the film; 0 means none. */
void studioKeeper_setFrameSound(VoiceTrack *track, int frame, int cue) {
    track->cues[frame] = cue;
}

/* Number of the sound effect at one frame of the film, 0 for none; nothing calls it. */
int studioKeeper_getFrameSound(VoiceTrack *track, int frame) {
    return track->cues[frame];
}
