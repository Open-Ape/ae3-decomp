

extern unsigned char boss_flagEventRuns;

extern int playerStatus;

extern unsigned char boss_enemiesAllowed;

extern char boss_fightCameraSettings[];




/* Number of messages that wait in the pipe; nobody calls it. */
int MessagePipe_getCount(char *p) {
    return *(int *)(*(char **)(p + 4) + 0);
}
