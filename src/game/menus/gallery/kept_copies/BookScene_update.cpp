/* A part of the gallery (../../gallery.cpp). matching device: this function needs -fno-elide-constructors: it copies the two names
 * at its end. */
#include "game/menus/gallery_internal.h"

/* Draws one frame of the book. When it is closed, the game goes back to the station, into the room with the exhibits. */
GameScene *BookScene_update(BookScene *self)
{
    void **drawList = &self->drawList;

    ProcessList_begin(drawList);
    ProcessList_step(drawList);
    screenFade_update();
    self->book->update();
    ModalScreen *book = self->book;
    book->wasActive = book->isActive;
    book->draw();
    ProcessList_update(drawList);
    spriteLayers_draw();
    screenModels_draw();
    ProcessList_draw(drawList);
    SceneManager_draw(getSceneManager());
    shadow_draw(renderContexts[2]);
    ProcessList_end(drawList);
    GameScene *next = 0;
    if (!self->book->isActive) {
        simd::Octaword place = NAME_bookScene_room, stage = NAME_bookScene_station;
        next = createAreaScene(stage, place);
    }
    return next;
}
