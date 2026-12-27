#include "common.h"
#include "game/mgs/MGSGameoverScene.h"

typedef struct { u128 a, b; } Name;
extern const Name D_006F9580, D_006F95A0;

void mgsTasks_update(void *);
void spriteLayers_draw(void);
void *getGameValues(void);
void *Variables_getText(Name *, void *, const Name *);
void *createStageSceneAt(Name *, Name *);
void *MGSTitleScene_create(void);

/* Runs once a frame: draws the screen until the player has chosen, then returns the last area at its last start place
 * or the title scene. */
void *MGSGameoverScene_update(MGSGameoverScene *self)
{
    Name first, second, key;
    if (!self->step) {
        self->step = 1;
    } else if (self->step == 1) {
        mgsTasks_update(self->task);
        spriteLayers_draw();
    } else if (self->step == 2) {
        if (self->active) {
            void *owner = getGameValues();
            second = D_006F9580;
            /* matching device: preserve argument preparation order. */
            register void *object asm("a1") = owner;
            const Name *name = &second;
            __asm__("" : "+r"(object), "+r"(name));
            Variables_getText(&first, object, name);
            key = D_006F95A0;
            Variables_getText(&second, owner, &key);
            return createStageSceneAt(&second, &first);
        }
        return MGSTitleScene_create();
    }
    return 0;
}
