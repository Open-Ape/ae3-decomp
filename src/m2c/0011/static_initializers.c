extern char boss_fightCameraSettings[];
extern void boss_FightCameraSettings_construct(void *);

extern char D_0063DD10[];
extern void enemy_System_construct(void *);

/* Constructs the enemy system only during the matching startup phase. */
void enemySystem_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        enemy_System_construct(D_0063DD10);
}

extern char D_006970F0[];
extern void SoundLimiter_construct(void *);

/* At startup, initializes the limiter for the sound that plays when the player collects energy. */
void dress_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        SoundLimiter_construct(D_006970F0);
}

extern char D_00697C40[];
extern void Matrix_construct(void *);

/* Constructs the shared matrix used when a thrown net reports a catch to the player. */
void catching_initStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0)
        Matrix_construct(D_00697C40);
}

extern char wipe_state[];
extern void WipeState_construct(void *);

void wipe_initializeStatics(int init, int priority)
{
    if (((priority ^ 65535) | (init ^ 1)) == 0) {
        WipeState_construct(wipe_state);
        __asm__ volatile ("" ::: "memory");
    }
}
