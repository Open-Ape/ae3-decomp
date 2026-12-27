extern int D_00697030;
int cameras_find(void *);

/* Gives the camera of the radar, or 0 if there is none. */
int radarCamera_find(void)
{
    return cameras_find(&D_00697030);
}
