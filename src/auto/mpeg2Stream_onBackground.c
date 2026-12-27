

extern unsigned char boss_flagEventRuns;

extern int playerStatus;

extern unsigned char boss_enemiesAllowed;

extern char boss_fightCameraSettings[];




/* Would do other work while the MPEG library waits for the decoder, but does nothing. */
int mpeg2Stream_onBackground(void) {
    return 1;
}
