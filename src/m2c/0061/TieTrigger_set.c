

extern unsigned char boss_flagEventRuns;

extern int playerStatus;

extern unsigned char boss_enemiesAllowed;

extern char boss_fightCameraSettings[];




/* Asks for the trigger to be on or off; other objects see it from the next preDraw of the Tie object on. */
void TieTrigger_set(char *p, int v) {
    *(char *)(p + 20) = v;
}
