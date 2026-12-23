int _sceSifLoadModule(const char *filename, int args, const char *argp, int *result, int type);

int sceSifLoadModule(const char *filename, int args, const char *argp)
{
    int result;

    return _sceSifLoadModule(filename, args, argp, &result, 0);
}
