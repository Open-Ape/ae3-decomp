int *playerCamera_getName(void);
int cameras_find(void *);

/* Gives the normal camera behind the player, or 0 if there is none. */
int playerCamera_find(void)
{
    return cameras_find(playerCamera_getName());
}
