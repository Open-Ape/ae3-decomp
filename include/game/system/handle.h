#ifndef GAME_SYSTEM_HANDLE_H
#define GAME_SYSTEM_HANDLE_H

#include "common.h"

/*
 * Handles: numbers that stand for objects which can go away at any time, such as a sound that is playing or a text on the
 * screen. The owner of the object makes the handle and kills it together with the object; others keep the handle and ask for
 * the object each time. After the end of the object they get 0 and not a wrong address.
 *
 * SHandle is original. It is a pointer to nothing: the "address" is the number, counted up from 1 since the start of the
 * game and never used twice. 0 is the handle of no object.
 */
class SHandle {
public:
    /* Forgets the object; it is the end of all copies of the handle. Returns the object, 0 if it was forgotten before. Deletes
     * nothing. */
    void *kill();
};

extern "C" {
/* A new handle for an object. */
SHandle *SHandle_create(void *object);
/* The object ("handle to pointer"); 0 if it is gone. */
void *SHandle_h2p(SHandle *handle);
bool SHandle_isAlive(SHandle *handle);
/* The handle of no object, for variables that have none yet. */
SHandle *SHandle_none();
}

#endif
