#include "game/entity/StrDemoLauncherEntity.h"

typedef simd::Octaword Name;

/* The first store goes through an enum: its type decides the order of the stores. */
enum Mode { Default = 9 };

extern "C" {
extern s32 playerStatus;
extern u8 StrDemoLauncherEntity_vtable[], StrDemoEvent_vtable[], StrDemoLauncherTrigger_vtable[];
extern const char D_006E6D38[], D_006E6D48[], D_006E6D50[], D_006E6D58[], D_006E6D60[];
void Entity_construct_base(StrDemoLauncherEntity *, const char *, s32, const char *, s32);
char *strcpy(char *, const char *);
unsigned int strlen(const char *);
s32 strncmp(const char *, const char *, unsigned int);
char *strcat(char *, const char *);
Name Octaword_fromText(const char *);
}

extern "C" void StrDemoLauncherEntity_construct_base(StrDemoLauncherEntity *self, const char *text)
{
    char buffer[32];
    Entity_construct_base(self, D_006E6D38, sizeof(StrDemoLauncherEntity), text, 1);
    bool useFirst = playerStatus == 0;
    self->triggered = 0;
    *(Mode *)&self->triggerOn = Default;
    self->triggerOff = 9;
    self->fA0 = 0;
    self->triggerTicks = 0;
    self->triggerNext = false;
    *(void **)self = StrDemoLauncherEntity_vtable;
    self->demoMethods = StrDemoEvent_vtable;
    self->triggerMethods = StrDemoLauncherTrigger_vtable;

    /* The caller must supply at least two characters and leave room for the suffix. */
    strcpy(buffer, text);
    s32 len = strlen(buffer);
    if (strncmp(buffer, D_006E6D48, 2) && strncmp(buffer + len - 2, D_006E6D50, 2)) {
        if (useFirst)
            strcat(buffer, D_006E6D60);
        else
            strcat(buffer, D_006E6D58);
    }

    Name name = Octaword_fromText(buffer);
    self->streamName = name;
    self->demoName = name;
    self->stopped = false;
}
