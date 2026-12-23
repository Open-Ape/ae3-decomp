#include "text_command.h"

/* A command as the data of a document describe it. */
typedef struct { s32 type; const char *letters; Color color; s32 value; } CommandData;

void *_Znwj(u32);
void func_001F0430(TextCommand *, s32);
void func_001F04C4(TextCommand *, const char *, u32);
u32 strlen(const char *);

TextCommand *func_001F0558(CommandData *data) {
    TextCommand *command = _Znwj(sizeof(TextCommand));
    func_001F0430(command, data->type);
    if (data->letters != NULL) {
        func_001F04C4(command, data->letters, strlen(data->letters));
    } else {
        func_001F04C4(command, NULL, 0);
    }
    {
        /* matching device: bind the first loaded word to t6. */
        register s32 value asm("t6") = data->value;
        /* matching device: keep the first load ahead of the second. */
        __asm__("" : "+r"(value));
        Color color = data->color;
        command->value = value;
        command->color = color;
    }
    return command;
}
