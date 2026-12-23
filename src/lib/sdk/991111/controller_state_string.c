extern char *strcpy(char *, const char *);
extern const char *D_0069E2D0[];
extern const char D_00728030[];

void scePad2StateIntToStr(unsigned int state, char *text)
{
    if (state < 4)
        strcpy(text, D_0069E2D0[state]);
    else
        *text = D_00728030[0];
}
