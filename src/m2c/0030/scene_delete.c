#include "scene_cleanup.h"

/* Tears down the record screen and frees its memory. */
void ApeThrowRecord_delete(u8 *obj) {
    destroy_3057F4(obj);
    _ZdlPv(obj);
}

/* Tears down the winner screen and frees its memory. */
void ApeThrowWinner_delete(u8 *obj) {
    destroy_30A820(obj);
    _ZdlPv(obj);
}

/* Tears down the versus screen and frees its memory. */
void ApeThrowVs_delete(u8 *obj) {
    destroy_309964(obj);
    _ZdlPv(obj);
}

/* Ends an Ape Throw match and frees its memory. */
void ApeThrowGame_delete(u8 *obj) {
    destroy_2FBE74(obj);
    _ZdlPv(obj);
}

/* Tears down the selection of the monkeys and frees its memory. */
void ApeThrowSelect_delete(u8 *obj) {
    destroy_3065CC(obj);
    _ZdlPv(obj);
}

/* Destroys the menu that compares two persons and frees its memory; called when Fortune_run closes it. */
void FortuneSynastry_delete(u8 *obj) {
    destroy_1F7F4C(obj);
    _ZdlPv(obj);
}

/* Destroys the menu of the fortune of the day and frees its memory; called when Fortune_run closes it. */
void FortuneToday_delete(u8 *obj) {
    destroy_1FE63C(obj);
    _ZdlPv(obj);
}

/* Removes the Ape Fist option screen and frees its memory. */
void ApeFistOption_delete(u8 *obj) {
    destroy_2FA21C(obj);
    _ZdlPv(obj);
}

/* Destroys the menu of the fortune by star sign and frees its memory; called when Fortune_run closes it. */
void Fortune12Signs_delete(u8 *obj) {
    destroy_1F32D0(obj);
    _ZdlPv(obj);
}
