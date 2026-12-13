extern char D_006B29E8[];
extern void func_00325A74(void *);

#define CLEAR_STATE(name) \
void name(char *object) { \
    *(void **)object = D_006B29E8; \
    (*(char **)(object + 0x168))[0x46] = 0; \
    func_00325A74(object); \
    __asm__ volatile("" ::: "memory"); \
}

CLEAR_STATE(func_005930E8)
CLEAR_STATE(func_00593150)
CLEAR_STATE(func_005953B8)
