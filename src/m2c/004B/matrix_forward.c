#include "common.h"

typedef struct { s128 rows[4]; } Matrix;
extern void enemy_MonkeyUfo_MissileListener_forgetMissile(void *, Matrix *);

/* When a missile's time is over, takes it off the count of flying missiles and clears the owner handle after the last
 * one. */
void enemy_MonkeyUfo_MissileListener_onExpired(void *self, Matrix matrix) {
    enemy_MonkeyUfo_MissileListener_forgetMissile(self, &matrix);
}

/* When a missile meets a wall, takes it off the count of flying missiles and clears the owner handle after the last one. */
void enemy_MonkeyUfo_MissileListener_onHitWall(void *self, Matrix matrix) {
    enemy_MonkeyUfo_MissileListener_forgetMissile(self, &matrix);
}

/* When a missile strikes an object, takes it off the count of flying missiles and clears the owner handle after the
 * last one. */
void enemy_MonkeyUfo_MissileListener_onHitObject(void *self, Matrix matrix) {
    enemy_MonkeyUfo_MissileListener_forgetMissile(self, &matrix);
}

/* When somebody hits a missile, takes it off the count of flying missiles and clears the owner handle after the last
 * one. */
void enemy_MonkeyUfo_MissileListener_onWasHit(void *self, Matrix matrix) {
    enemy_MonkeyUfo_MissileListener_forgetMissile(self, &matrix);
}
