typedef struct { int words[4]; } Request;
typedef struct {
    unsigned char pad[0x34];
    Request slots[16];
} FileControl;

extern int func_001DBA64(void *);
extern int func_001DBC28(FileControl *, Request *, int, int, int, int, int);

int func_001DC70C(FileControl *table, int *outIndex, int arg2, int arg3, int arg4, int arg5, unsigned char enabled)
{
    int index = func_001DBA64(table);
    int result = 0;
    *outIndex = index;
    if (index >= 0)
        result = func_001DBC28(table, &table->slots[index], arg2, arg3, arg4, arg5, enabled ? 4 : 0);
    return result;
}
