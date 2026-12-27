#include "common.h"

typedef struct { int pad[5], selection; } CinemaMusic;
extern int D_006326A8;
extern int SHandle_isAlive(int);
extern void bgm_stop(int, int);
extern void bgm_unload(int);
extern void bgm_kill(int);
extern int bgm_load(const char *, int);
extern char D_006C79B8[];
extern char D_006C79C0[];
extern char D_006C79C8[];
extern char D_006C79D0[];
extern char D_006C79D8[];
extern char D_006C79E0[];
extern char D_006C79E8[];
extern char D_006C79F0[];
extern char D_006C79F8[];
extern char D_006C7A00[];
extern char D_006C7A08[];
extern char D_006C7A10[];
extern char D_006C7A18[];
extern char D_006C7A20[];
extern char D_006C7A28[];
extern char D_006C7A30[];
extern char D_006C7A38[];
extern char D_006C7A40[];
extern char D_006C7A48[];
extern char D_006C7A50[];
extern char D_006C7A58[];

/* Replaces the loaded music by the piece with this number: 1 to 20 for films, 99 for the menus, 0 or 21 for silence.
 * Playing starts separately. */
void FilmList_loadMusic(CinemaMusic *music, int id) {
    if ((u8)SHandle_isAlive(D_006326A8)) {
        bgm_stop(D_006326A8, 0);
        bgm_unload(D_006326A8);
        bgm_kill(D_006326A8);
    }
    music->selection = id;
    switch (id) {
    case 0: break;
    case 1: D_006326A8 = bgm_load(D_006C79B8, 1); break;
    case 2: D_006326A8 = bgm_load(D_006C79C0, 1); break;
    case 3: D_006326A8 = bgm_load(D_006C79C8, 1); break;
    case 4: D_006326A8 = bgm_load(D_006C79D0, 1); break;
    case 5: D_006326A8 = bgm_load(D_006C79D8, 1); break;
    case 6: D_006326A8 = bgm_load(D_006C79E0, 1); break;
    case 7: D_006326A8 = bgm_load(D_006C79E8, 1); break;
    case 8: D_006326A8 = bgm_load(D_006C79F0, 1); break;
    case 9: D_006326A8 = bgm_load(D_006C79F8, 1); break;
    case 10: D_006326A8 = bgm_load(D_006C7A00, 1); break;
    case 11: D_006326A8 = bgm_load(D_006C7A08, 1); break;
    case 12: D_006326A8 = bgm_load(D_006C7A10, 1); break;
    case 13: D_006326A8 = bgm_load(D_006C7A18, 1); break;
    case 14: D_006326A8 = bgm_load(D_006C7A20, 1); break;
    case 15: D_006326A8 = bgm_load(D_006C7A28, 1); break;
    case 16: D_006326A8 = bgm_load(D_006C7A30, 1); break;
    case 17: D_006326A8 = bgm_load(D_006C7A38, 1); break;
    case 18: D_006326A8 = bgm_load(D_006C7A40, 1); break;
    case 19: D_006326A8 = bgm_load(D_006C7A48, 1); break;
    case 20: D_006326A8 = bgm_load(D_006C7A50, 1); break;
    case 99: D_006326A8 = bgm_load(D_006C7A58, 1); break;
    }
}
