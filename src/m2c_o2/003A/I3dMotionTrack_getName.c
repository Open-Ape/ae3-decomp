/* Returns the name of the node that a track of a motion file moves. No caller in the game. */
int I3dMotionTrack_getName(void *p) {
    return *(int *)p;
}
