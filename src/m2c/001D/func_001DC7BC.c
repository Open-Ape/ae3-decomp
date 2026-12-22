typedef struct { int words[4]; } Request;
typedef struct {
    unsigned char pad[0x34];
    Request slots[16];
} FileControl;

extern int func_001DBA64(void *);
#ifdef VERSION_SCPS_15096
extern int func_001DC33C(FileControl *, Request *, int, int, int, int, int);

int func_001DC7BC(FileControl *table, int *outIndex, int arg2, int arg3, int arg4, int arg5, unsigned char enabled)
#else
extern int func_001DC33C(FileControl *, Request *, int, int, int, int, int, unsigned char);

int func_001DC7BC(FileControl *table, int *outIndex, int arg2, int arg3, int arg4, int arg5, unsigned char mode, unsigned char enabled)
#endif
{
    int index = func_001DBA64(table);
    int result = 0;
    *outIndex = index;
#ifdef VERSION_SCPS_15096
    if (index >= 0)
        result = func_001DC33C(table, &table->slots[index], arg2, arg3, arg4, arg5, enabled ? 4 : 0);
#else
    if (index >= 0)
        result = func_001DC33C(table, &table->slots[index], arg2, arg3, arg4, arg5, enabled ? 4 : 0, mode);
#endif
    return result;
}
