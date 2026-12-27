typedef void *(*Query)(void *);
extern signed char D_0072D568;
extern char D_007728E0[], D_0071BCC0[];
extern void Octaword_fromText(void *, const char *);
extern void Puppet_setOptions(void *, void *, int, int);

/* Lets the last created enemy leave its entrance motion, and forgets it so that the spawner is free for the next one. */
void enemySpawn_releaseEnemy(Query ***slot)
{
    if (*slot) {
        if (!D_0072D568) {
            Octaword_fromText(D_007728E0, D_0071BCC0);
            D_0072D568 = 1;
        }
        register Query **object __asm__("t7") = *slot;
        register Query **receiver __asm__("a0") = object;
        Puppet_setOptions((*object)[11](receiver), D_007728E0, 0, 0);
        *slot = 0;
    }
}
