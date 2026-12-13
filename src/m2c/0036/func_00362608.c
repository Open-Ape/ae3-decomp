/* Weak linkage is a code-generation hypothesis: it preserves the retail conditional load; original linkage is unknown. */
extern void *D_006B3EB0 __attribute__((weak));
extern void *D_00697F10;
extern void *_Znwj(unsigned int size);
extern void func_00361AD4(void *object);
extern void func_0035FE34(void *object);
extern void func_003607CC(void *object, int arg);

void func_00362608(int arg)
{
    if (D_006B3EB0 == 0) {
        void *object = _Znwj(0x34);
        func_00361AD4(object);
        D_006B3EB0 = object;
    }
    if (D_00697F10 == 0)
        func_0035FE34(D_006B3EB0);

    /* Retail reloads the pointer on the branch to the final call. */
    func_003607CC(D_006B3EB0, arg);
}
