#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef struct {
    s32 a;
    s32 b;
    s32 pad;
    void *view;
} State;

extern State *D_00693D24;
extern const Name D_006FD860;
void *getSceneManager(void);
void *SceneManager_find(void *, Name *);
void Scene_setHidden(void *, s32);
void mgsPauseBackground_close(void *);

/* Ends the pause: shows the scene of the stage again and switches off the background of the pause menu. */
void mgsPause_close(void) {
    State *st = D_00693D24;
    Name name;
    st->a = 0;
    st->b = 0;
    name = D_006FD860;
    Scene_setHidden(SceneManager_find(getSceneManager(), &name), 0);
    mgsPauseBackground_close(st->view);
}
