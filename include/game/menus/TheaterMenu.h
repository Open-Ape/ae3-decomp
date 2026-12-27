#ifndef GAME_MENUS_THEATER_MENU_H
#define GAME_MENUS_THEATER_MENU_H

#include "game/menus/GalleryMenu.h"

/* 0x1C0 bytes. Table of virtual functions: TheaterMenu_vtable, below GalleryMenu. */
typedef struct TheaterMenu {
    GalleryMenu_FIELDS
} TheaterMenu;

#endif
