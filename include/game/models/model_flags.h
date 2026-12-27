#ifndef GAME_MODELS_MODEL_FLAGS_H
#define GAME_MODELS_MODEL_FLAGS_H

/*
 * Loads the scene of a stage or a menu from its packages, and holds the collision of the stage.
 *
 * scene_loadFiles is called once while a stage is loaded. The collision meshes it makes stay until
 * sceneCollision_deleteAll at the end of the stage; collisionStep_get gives the job that enters them in each frame.
 */

struct CollisionStep;

extern "C" {
/* Loads all packages (.pck) of a folder into the scene "default", which must exist. */
void scene_loadFiles(const char *folder);
/* The job for the list of jobs of the stage: enters all collision meshes for the frame. */
CollisionStep *collisionStep_get();
void sceneCollision_deleteAll();
}

#endif
