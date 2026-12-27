/* Weak linkage is a code-generation hypothesis: it preserves the retail conditional load; original linkage is unknown. */
extern void *D_006B3EB0 __attribute__((weak));
extern void *D_00697F10;
extern void *_Znwj(unsigned int size);
extern void Sound_construct(void *object);
extern void Sound_createState(void *object);
extern void Sound_findObject(void *object, int arg);

void sound_findNamedObject(int arg)
{
    if (D_006B3EB0 == 0) {
        void *object = _Znwj(0x34);
        Sound_construct(object);
        D_006B3EB0 = object;
    }
    if (D_00697F10 == 0)
        Sound_createState(D_006B3EB0);

    /* Retail reloads the pointer on the branch to the final call. */
    Sound_findObject(D_006B3EB0, arg);
}
