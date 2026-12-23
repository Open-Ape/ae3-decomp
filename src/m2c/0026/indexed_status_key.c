typedef struct { int words[8]; } Key;
extern const char D_006ED130[];
extern int snprintf(char *, unsigned, const char *, ...);
extern void Octaword_fromText(Key *, const char *);

Key *func_0026F9A0(Key *out, const char *prefix, int index)
{
    char buffer[32];
    snprintf(buffer, sizeof(buffer), D_006ED130, prefix, index);
    Octaword_fromText(out, buffer);
    return out;
}
