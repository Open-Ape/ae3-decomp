/*
 * The three consoles of the developers (see the header): lists of texts and places that are collected while the game is updated
 * and written on the screen, or thrown away, at the end of each picture.
 */
#include <stdarg.h>
#include "game/system/console.h"
#include "game/system/debug_menu_window.h"
#include "game/system/dlmalloc_heap.h"
#include "game/system/preference.h"

/* One thing to do when the console is drawn. The data stand directly behind it. */
struct ConsoleCommand {
    ConsoleCommand *next;       /* 0x00 */
    s32 kind;                   /* 0x04: CommandKind */
    void *data;                 /* 0x08: 0 if there are none */
    s32 unused;
};

enum CommandKind {
    COMMAND_MOVE,               /* two s32: x and y */
    COMMAND_PRINT,              /* the text */
    COMMAND_DEPTH,              /* s32; nothing makes this one or the next */
    COMMAND_COLOR,              /* s32 */
    COMMAND_NOTHING
};

/* matching device: with more than one byte its address is kept in a register, as in the game. */
struct PlacedWriter {
    u8 text;                    /* a DebugText */
    u8 unused[15];

    operator DebugText *() { return (DebugText *)this; }
};

enum {
    GS_ALPHA_1 = 0x42,          /* registers of the graphics chip: how to blend with the picture */
    GS_TEST_1 = 0x47            /* and which points to leave out */
};

enum {
    MESSAGE_LINES = 20,
    LINE_LENGTH = 29,           /* columns */
    MESSAGES_SHOWN_FOR = 600    /* pictures: about ten seconds */
};

extern "C" {
extern s32 pictureHeight;          /* height of the screen in pixels */

extern char console_messages[2][0x4000];    /* the text of CONSOLE_MESSAGES; when lines are removed, the rest goes to the other */
extern s32 console_messagesInUse;           /* 0 or 1 */
extern DebugConsoles *debugConsoles;
extern const char D_006CD2F0[];             /* "" */
extern const char D_006CD2F8[];             /* "%s" */

void *memcpy(void *to, const void *from, u32 size);
char *strcpy(char *to, const char *from);
char *strcat(char *to, const char *from);
u32 strlen(const char *text);
s32 vsnprintf(char *text, s32 size, const char *format, va_list arguments);     /* vsnprintf */

/* The graphics library. A packet is a list of commands for the graphics chip; each function returns its new end. */
s32 GsState_construct(void *settings);
void *RenderContext_getState(void *view, void *settings);
s32 RenderContext_useState(void *view, void *layer);
u64 *RenderContext_beginPacket(void *view, f32 depth);              /* begins a packet */
void RenderContext_endPacket(void *view, u64 *packet);            /* ends it */
u64 *dmaPacket_addGsRegister(u64 *packet, u64 address, u64 value); /* sets a register of the chip */
u64 gs_packXyz(s32 x, s32 y, s32 z);                 /* a corner; x and y in sixteenths of a pixel */
u64 *dmaPacket_addSprite(u64 *packet, u64 corner, u64 opposite, u64 color);   /* a rectangle */

void Console_draw(Console *self);
void Console_setKind(Console *self, s32 kind);
void Console_discard(Console *self);
void ConsoleSet_update(ConsoleSet *self);
Console *ConsoleSet_getConsole(ConsoleSet *self, s32 kind);
void ConsoleSet_draw(ConsoleSet *self, void *view);
void ConsoleText_print(ConsoleText *self, const char *text);
void ConsoleText_add(ConsoleText *self, s32 kind, const void *data, u32 size);
void ConsoleText_draw(ConsoleText *self);
void ConsoleText_discard(ConsoleText *self);

}

ConsoleSet::ConsoleSet()
{
    for (s32 i = 0; i < 3; i++)
        Console_setKind(&consoles[i], i);
    unknown_0C = 0;
}

extern "C" {
void DebugConsoles_update(DebugConsoles *self)
{
    ConsoleSet_update(self->set);
}

void DebugConsoles_draw(DebugConsoles *self, void *view)
{
    ConsoleSet_draw(self->set, view);
}

Console *DebugConsoles_getConsole(DebugConsoles *self, s32 kind)
{
    return ConsoleSet_getConsole(self->set, kind);
}

void ConsoleSet_update(ConsoleSet *)
{
}

Console *ConsoleSet_getConsole(ConsoleSet *self, s32 kind)
{
    return &self->consoles[kind];
}

/* Whether something with this switch is shown now. */
static inline bool isShown(bool requested)
{
    return (requested || preference_showAll) && !preference_hideAll;
}

void ConsoleSet_draw(ConsoleSet *self, void *view)
{
    u8 settings[0x20];
    PlacedWriter writer;

    if (isShown(preference_darken_screen)) {
        GsState_construct(settings);
        RenderContext_useState(view, RenderContext_getState(view, settings));
        u64 *packet = RenderContext_beginPacket(view, 0.0f);
        packet = dmaPacket_addGsRegister(packet, GS_TEST_1, 0x31001);
        packet = dmaPacket_addGsRegister(packet, GS_ALPHA_1, 0x42);       /* the picture minus the color */
        s32 top = 0x800 - pictureHeight / 2;                       /* the middle of the screen is at 0x800, 0x800 */
        u64 opposite = gs_packXyz(0x9000, (top + pictureHeight) << 4, 0x2FFFFFF);
        u64 corner = gs_packXyz(0x7000, top << 4, 0x2FFFFFF);
        packet = dmaPacket_addSprite(packet, corner, opposite, 0x28FFFFFF);
        RenderContext_endPacket(view, packet);
    }
    writer.text = debugText_get()->unused;
    DebugText_setDepth(writer, -14);
    if (isShown(preference_temporal_console)) {
        DebugText_moveTo(writer, 8, 8);
        DebugText_setColor(writer, -1);
        Console_draw(&self->consoles[CONSOLE_TEMPORAL]);
    } else {
        Console_discard(&self->consoles[CONSOLE_TEMPORAL]);
    }
    if (isShown(preference_message_console)) {
        DebugText_moveTo(writer, 256, 8);
        DebugText_setColor(writer, -1);
        Console_draw(&self->consoles[CONSOLE_MESSAGES]);
    } else {
        Console_discard(&self->consoles[CONSOLE_MESSAGES]);
    }
    if (isShown(preference_status_console)) {
        DebugText_moveTo(writer, 8, 320);
        DebugText_setColor(writer, -1);
        Console_draw(&self->consoles[CONSOLE_STATUS]);
    } else {
        Console_discard(&self->consoles[CONSOLE_STATUS]);
    }
}

}

ConsoleText::ConsoleText() : first(0), last(0), column(0)
{
}

Console::Console()
{
    text = new ConsoleText;
}

extern "C" {
void Console_draw(Console *self)
{
    ConsoleText_draw(self->text);
}

DebugConsoles *debugConsoles_get()
{
    if (debugConsoles == 0)
        debugConsoles = new DebugConsoles;
    return debugConsoles;
}

void Console_print(Console *self, const char *format, ...)
{
    char text[2048];
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(text, sizeof(text), format, arguments);
    ConsoleText_print(self->text, text);
}

void Console_moveTo(Console *self, s32 x, s32 y)
{
    s32 place[2];
    ConsoleText *text = self->text;
    if (text->kind == CONSOLE_STATUS) {
        place[0] = x;
        place[1] = y;
        ConsoleText_add(text, COMMAND_MOVE, place, sizeof(place));
    }
}

}

DebugConsoles::DebugConsoles() : set(0)
{
    set = new ConsoleSet;
}

extern "C" {
void Console_setKind(Console *self, s32 kind)
{
    self->text->kind = kind;
}

/* In place of Console_draw while the console is switched off. */
void Console_discard(Console *self)
{
    ConsoleText_discard(self->text);
}

void Console_clearMessages(Console *self)
{
    if (self->text->kind == CONSOLE_MESSAGES) {
        strcpy(console_messages[0], D_006CD2F0);
        strcpy(console_messages[1], D_006CD2F0);
    }
}

char *console_getMessages()
{
    return console_messages[console_messagesInUse];
}

/*
 * matching device: helper of ConsoleText_print. The quotient of two numbers without its fraction, all of it in the floating
 * point unit; the compiler would go through an ordinary register.
 */
static inline f32 wholeQuotient(f32 a, f32 b)
{
    f32 x;
    __asm__("div.s %0,%1,%2" : "=f"(x) : "f"(a), "f"(b));
    __asm__("cvt.w.s %0,%0" : "+f"(x));
    __asm__("cvt.s.w %0,%0" : "+f"(x));
    return x;
}

/*
 * Adds a text. CONSOLE_STATUS takes it as it is. For the other two, lines longer than 29 columns are broken: a character of
 * one byte takes one column, any other (UTF-8) two, a tab goes to the next multiple of 4, and "$A?", "$C?" and "$H?", probably
 * commands for the text output, take none. "$$" is one "$".
 */
void ConsoleText_print(ConsoleText *self, const char *text)
{
    char line[256];
    char broken[256];
    s32 i;
    s32 lines;
    s32 start;
    u8 c;

    switch (self->kind) {
    case CONSOLE_TEMPORAL:
    case CONSOLE_MESSAGES:
        strcpy(line, text);
        i = 0;
        while (line[i] != 0) {
            c = line[i];
            if (!(c & 0x80)) {
                switch ((s8)c) {
                case '\n':
                    self->column = 0;
                    i++;
                    break;
                case '\t': {
                    /* column += 4 - column % 4, calculated with floating point numbers.
                     * matching device: register pins and single instructions keep all of it in the floating point unit. */
                    register s32 column asm("$15") = self->column;
                    f32 position = column;
                    f32 width = 4.0f;
                    register f32 rest asm("$f2") = wholeQuotient(position, width);
                    rest = rest * width;
                    __asm__("sub.s %0,%1,%2" : "=f"(rest) : "f"(position), "f"(rest));
                    {
                        register f32 bits asm("$f1");
                        s32 over;
                        __asm__("cvt.w.s %0,%1" : "=f"(bits) : "f"(rest));
                        __asm__("addiu %0,%0,1" : "+r"(i) : "f"(bits)); /* i++ */
                        __asm__("mfc1 %0,%1" : "=r"(over) : "f"(bits), "r"(i));
                        self->column = column - over + 4;
                    }
                    break;
                }
                case '$':
                    i++;
                    switch (line[i]) {
                    case 'A':
                    case 'C':
                    case 'H':
                        i += 2;
                        break;
                    case '$':
                        self->column++;
                        i++;
                        break;
                    }
                    break;
                default:
                    self->column++;
                    i++;
                    break;
                }
            } else {
                if ((c & 0xE0) == 0xC0) {
                    self->column += 2;
                    i += 2;
                } else if ((c & 0xF0) == 0xE0) {
                    self->column += 2;
                    i += 3;
                } else {
                    self->column += 2;
                    i += 4;
                }
            }
            if (self->column >= LINE_LENGTH) {
                strcpy(broken, line);
                broken[i] = '\n';
                broken[i + 1] = 0;
                strcpy(&broken[i + 1], &line[i]);
                strcpy(line, broken);
                self->column = 0;
            }
        }

        if (self->kind == CONSOLE_TEMPORAL) {
            ConsoleText_add(self, COMMAND_PRINT, line, strlen(line) + 1);
            break;
        }

        self->shownFor = MESSAGES_SHOWN_FOR;
        strcat(console_messages[console_messagesInUse], line);
        lines = 0;
        for (start = 0; console_messages[console_messagesInUse][start] != 0; start++) {
            if (console_messages[console_messagesInUse][start] == '\n')
                lines++;
        }
        /* Goes over the oldest lines until 20 are left, then copies the rest into the other buffer. */
        for (start = 0; console_messages[console_messagesInUse][start] != 0 && lines > MESSAGE_LINES; start++) {
            if (console_messages[console_messagesInUse][start] == '\n')
                lines--;
        }
        if (start != 0) {
            char *buffers = console_messages[0];
            char *other = buffers + 0x4000;
            if (console_messagesInUse)
                other = buffers;
            strcpy(other, &console_messages[console_messagesInUse][start]);
            console_messagesInUse = !console_messagesInUse;
        }
        break;
    case CONSOLE_STATUS:
        ConsoleText_add(self, COMMAND_PRINT, text, strlen(text) + 1);
        break;
    }
}

/* Adds a command with a copy of its data (size bytes, which may be 0). */
void ConsoleText_add(ConsoleText *self, s32 kind, const void *data, u32 size)
{
    ConsoleCommand *command = (ConsoleCommand *)malloc(size + sizeof(ConsoleCommand));

    if (size != 0) {
        command->data = command + 1;
        memcpy(command->data, data, size);
    } else {
        command->data = 0;
    }
    command->next = 0;
    command->kind = kind;
    if (self->first != 0)
        self->last->next = command;
    else
        self->first = command;
    self->last = command;
}

/* Writes the contents on the screen; afterwards the console is empty, except the one with the messages. */
/* Whether the messages disappear after a while. */
static inline bool hides(bool requested)
{
    return requested && !preference_showAll;
}

void ConsoleText_draw(ConsoleText *self)
{
    ConsoleCommand *command = self->first;
    DebugText writer = *debugText_get();

    if (self->kind == CONSOLE_MESSAGES) {
        if (hides(preference_hide_message)) {
            if (self->shownFor <= 0)
                return;
            self->shownFor--;
        }
        DebugText_print(&writer, D_006CD2F8, console_messages[console_messagesInUse]);
        return;
    }
    while (command != 0) {
        ConsoleCommand *next;
        switch (command->kind) {
        case COMMAND_MOVE:
            DebugText_moveTo(&writer, ((s32 *)command->data)[0], ((s32 *)command->data)[1]);
            break;
        case COMMAND_PRINT:
            DebugText_print(&writer, D_006CD2F8, command->data);
            break;
        case COMMAND_DEPTH:
            DebugText_setDepth(&writer, *(s32 *)command->data);
            break;
        case COMMAND_COLOR:
            DebugText_setColor(&writer, *(s32 *)command->data);
            break;
        case COMMAND_NOTHING:
            break;
        }
        next = command->next;
        free(command);
        command = next;
    }
    self->first = 0;
    self->last = 0;
    self->column = 0;
}

/* Empties the console without writing anything; the messages stay. */
void ConsoleText_discard(ConsoleText *self)
{
    ConsoleCommand *command = self->first;
    ConsoleCommand *next;

    if (self->kind != CONSOLE_MESSAGES) {
        while (command != 0) {
            next = command->next;
            free(command);
            command = next;
        }
        self->first = 0;
        self->last = 0;
    }
}

}
