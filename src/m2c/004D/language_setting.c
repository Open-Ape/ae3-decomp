extern int sceScfGetLanguage(void);
typedef struct {
    int unknown[2], field08, reserved[49], language;
} Settings;

/* Convert the five supported console selections to the internal language index. */
void func_004D9AB0(Settings *settings)
{
    settings->field08 = 0;
    switch (sceScfGetLanguage()) {
    case 1:
    default: settings->language = 0; break;
    case 2: settings->language = 1; break;
    case 3: settings->language = 4; break;
    case 4: settings->language = 2; break;
    case 5: settings->language = 3; break;
    }
}
