struct FileTable;
int func_002505F4(struct FileTable *, const char *, int, int);

int func_00252B3C(struct FileTable **table, const char *file, int arg, int flag)
{
    return func_002505F4(*table, file, arg, flag);
}
