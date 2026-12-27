/*
 * main: sets the game up, then goes round once for each picture until something asks to quit. Everything else is reached from
 * here: game_update updates the game and collects what is to be drawn.
 */
#include "game/system/ipu_queue.h"
#include "game/system/game_setup.h"
#include "game/system/main_loop.h"
#include "game/system/region.h"

extern "C" {
extern void *i3dRender;            /* the graphics library's data for the picture that is being made */

void debugFiles_setPaths(char *programPath, char *argument);
s32 I3dRender_freeTextureMemory(void *graphics);
void i3dManager_beginFrame();
void renderContexts_use(s32 layer);
s32 renderContexts_open();
void debug_updateDisplays();
void i3dManager_endFrame();
void renderContexts_clear();
void screen_present();
void debug_saveScreenShot();
void i3dManager_show();

/* The program's path tells where it was started from: from the disc or from a developer's computer. */
s32 main(s32 argc, char **argv)
{
    /* Rate of the pictures and language of this version, the names of the files for the developers, then all parts of the game. */
#ifdef VERSION_SCPS_15096
    game_setVersion(argv[0]);
#else
    game_setVersion(argc, argv);
#endif
    language_setDefault();
    debugFiles_setPaths(argv[0], argc < 2 ? 0 : argv[1]);
    main_state = MAIN_STARTS;
#ifdef VERSION_SCPS_15096
    game_start();
#else
    game_start(argc, argv);
#endif
    main_state = MAIN_RUNS;
    do {
        /* A new picture. It has 19 layers; renderContexts_use marks each one that is needed, renderContexts_open makes them. */
        I3dRender_freeTextureMemory(i3dRender);
        i3dManager_beginFrame();
        renderContexts_use(0);
        renderContexts_use(9);
        renderContexts_use(10);
        renderContexts_use(11);
        renderContexts_use(12);
        renderContexts_use(1);
        renderContexts_use(2);
        renderContexts_use(3);
        renderContexts_use(4);
        renderContexts_use(5);
        renderContexts_use(6);
        renderContexts_use(7);
        renderContexts_use(8);
        renderContexts_use(13);
        renderContexts_use(14);
        renderContexts_use(15);
        renderContexts_use(16);
        renderContexts_use(17);
        renderContexts_use(18);
        renderContexts_open();
        game_update();        /* updates and draws the game */
        debug_updateDisplays();        /* the displays for the developers; may set MAIN_QUIT */
        i3dManager_endFrame();        /* closes the picture and calls the functions that wait for that */
        renderContexts_clear();        /* forgets the layers */
        screen_present();        /* waits for the screen, then probably shows the picture made before */
        debug_saveScreenShot();        /* development build: START of the second controller saves the picture */
        ipuQueue_run();         /* the decoder for films begins its next pictures */
        i3dManager_show();        /* sends the picture to the graphics chip */
        if (main_state == MAIN_RESTART) {
            game_restart();
            main_state = MAIN_RUNS;
        }
    } while (main_state == MAIN_RUNS);
    game_end();
    main_state = MAIN_ENDED;
    return 0;
}

}
