/* matching device: -fno-strict-aliasing for retail register allocation and instruction order */
extern signed char D_00734960;
extern char enemy_MonkeyRobot_ImpulseEndContinuation_vtable[], D_00734520[], D_007346E0[];
extern void *D_007349E0;
int enemy_ActionMachine_dispatch(void *, int);
void Puppet_playClip(void *, const char *, int, int);

/* Starts the follow-up impulse animations for the robot and rider when the first animation ends. */
void enemy_MonkeyRobot_ImpulseAnimContinuation_run(void *a, void *b, char *p) {
    if (!D_00734960) {
        D_00734960 = 1;
        D_007349E0 = enemy_MonkeyRobot_ImpulseEndContinuation_vtable;
    }
    *(void **)(p+0x66C) = D_00734520;
    *(int *)(p+0x674) = 0;
    p[0x678] = 0;
    p[0x67A] = 0;
    *(void **)(p+0x684) = &D_007349E0;
    enemy_ActionMachine_dispatch(p+0x690, 3);
    Puppet_playClip(*(void **)(p+0xAF8), D_007346E0, 0, 0);
}
