#ifndef GAME_MENUS_MODAL_SCREEN_H
#define GAME_MENUS_MODAL_SCREEN_H

#include "game/types.h"

/*
 * What a scene can show over itself until it is closed. The owner sets isActive and calls draw in each frame, and update as
 * long as it is active; when isActive is gone, draw has closed it and the owner deletes it. In a stage the owner is a
 * ScreenLauncherEntity.
 */
struct ModalScreen {
    bool wasActive;                 /* 0x04: isActive one frame ago; set by the owner, not read here */
    bool isActive;                  /* 0x05 */

    virtual ~ModalScreen();
    virtual void draw() = 0;        /* 0x08 */
    virtual void update() = 0;      /* 0x0C */
};

#endif
