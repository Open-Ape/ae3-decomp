typedef struct { int words[8]; } Key;
extern const char D_006ED130[];
extern int snprintf(char *, unsigned, const char *, ...);
extern void func_0035AB88(Key *, const char *);

Key *func_0026F9A0(Key *out, const char *prefix, int index)
{
    char buffer[32];
    snprintf(buffer, sizeof(buffer), D_006ED130, prefix, index);
    func_0035AB88(out, buffer);
    return out;
}
