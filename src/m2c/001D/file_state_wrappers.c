typedef struct { int a, b, c, d; } FileState;
extern signed char D_0072C7D8;
extern FileState D_00771CC0;

/* First use clears the shared file state. These wrappers retain a return
 * after the call to match the EE stack frames. Parameter names are provisional. */
static inline FileState *state(void)
{
    if (!D_0072C7D8) {
        D_0072C7D8 = 1;
        D_00771CC0.a = 0;
        D_00771CC0.b = 0;
        D_00771CC0.c = 0;
        D_00771CC0.d = 0;
    }
    return &D_00771CC0;
}

int func_001D8E18(FileState *);
int func_001DD410(void *self)
{
    int result = func_001D8E18(state());
    __asm__ volatile("" ::: "memory");
    return result;
}

int func_001D92E0(FileState *, int, unsigned char);
int func_001DD45C(void *self, int arg1, unsigned char arg2)
{
    int result = func_001D92E0(state(), arg1, arg2);
    __asm__ volatile("" ::: "memory");
    return result;
}

int func_001D8FE8(FileState *, int *, int, int);
int func_001DD4AC(void *self, int *arg1, int arg2, int arg3)
{
    int result = func_001D8FE8(state(), arg1, arg2, arg3);
    __asm__ volatile("" ::: "memory");
    return result;
}

int func_001D908C(FileState *, int *, int, int, int, int);
int func_001DD4F8(void *self, int *arg1, int arg2, int arg3, int arg4, int arg5)
{
    int result = func_001D908C(state(), arg1, arg2, arg3, arg4, arg5);
    __asm__ volatile("" ::: "memory");
    return result;
}

int func_001D8FB0(FileState *, int, int, int, int, int);
int func_001DD544(void *self, int arg1, int arg2, int arg3, int arg4, int arg5)
{
    int result = func_001D8FB0(state(), arg1, arg2, arg3, arg4, arg5);
    __asm__ volatile("" ::: "memory");
    return result;
}

int func_001D92E8(FileState *, int, int *);
int func_001DD5DC(void *self, int value, int *out)
{
    int result = func_001D92E8(state(), value, out);
    __asm__ volatile("" ::: "memory");
    return result;
}

int func_001D92F4(FileState *, int);
int func_001DD628(void *self, int arg1)
{
    int result = func_001D92F4(state(), arg1);
    __asm__ volatile("" ::: "memory");
    return result;
}
