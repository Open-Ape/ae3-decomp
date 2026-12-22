// Memory card worker: starts the requested operation, then polls it and reports the result.
#include "common.h"

struct CardJob;
struct CardListener;
struct CardListenerTable {
    void (*infoChanged)(CardListener *self, CardJob *job, s32 result);
    void (*failed)(CardListener *self, CardJob *job, s32 state, s32 result);
};
struct CardListener { CardListenerTable *table; };

enum CardState { CARD_IDLE, CARD_INFO, CARD_FORMAT, CARD_READ, CARD_WRITE, CARD_MAKE_DIR, CARD_DELETE, CARD_LIST };
/* Command numbers returned by sceMcSync. */
enum CardCommand { COMMAND_OPEN = 2, COMMAND_CLOSE = 3, COMMAND_READ = 5, COMMAND_WRITE = 6 };

struct CardJob {
    s32 unk0;
    CardListener *listener;
    s32 state;
    s32 request;
    u8 done;
    s32 unk14;
    s32 command;
    s32 result;
    s32 lastResult;
    s32 infoResult;
    s32 lastInfoResult;
    s32 infoCount;
    s32 type, lastType;
    s32 space, lastSpace;
    s32 format, lastFormat;
    s32 file;
    void *buffer;
    s32 length;
    s32 unk54;
    s32 listMode, listMax;
    void *listTable;
    char directory[0x100];
    char name[0x100];
};

extern "C" {
extern s32 D_00649684; /* port */
extern s32 D_00649688; /* slot */
extern const char D_006EB8A0[]; /* "%s%s" */
s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *space, s32 *format);
s32 sceMcSync(s32 mode, s32 *command, s32 *result);
s32 sceMcFormat(s32 port, s32 slot);
s32 sceMcOpen(s32 port, s32 slot, const char *name, s32 mode);
s32 sceMcRead(s32 file, void *buffer, s32 length);
s32 sceMcWrite(s32 file, void *buffer, s32 length);
s32 sceMcClose(s32 file);
s32 sceMcDelete(s32 port, s32 slot, const char *name);
s32 sceMcGetDir(s32 port, s32 slot, const char *name, s32 mode, s32 max, void *table);
s32 func_004138D8(s32 port, s32 slot, const char *name); /* make directory */
s32 snprintf(char *text, u32 size, const char *format, ...);
u32 strlen(const char *text);
}

static inline void trimSlash(char *path)
{
    u32 length = strlen(path);
    if (length != 0 && path[length - 1] == '/')
        path[length - 1] = 0;
}

extern "C" void func_00256640(CardJob *self)
{
    char path[0x100];

    if (self->state == CARD_IDLE) {
        self->state = self->request;
        switch (self->request) {
        case CARD_IDLE: /* nothing requested: watch for a card change */
            sceMcGetInfo(D_00649684, D_00649688, &self->type, &self->space, &self->format);
            self->state = CARD_INFO;
            break;
        case CARD_INFO:
            break;
        case CARD_FORMAT:
            sceMcFormat(D_00649684, D_00649688);
            self->request = 0;
            break;
        case CARD_READ:
        case CARD_WRITE:
            snprintf(path, 0x100, D_006EB8A0, self->directory, self->name);
            sceMcOpen(D_00649684, D_00649688, path, self->state == CARD_READ ? 1 : 0x202);
            break;
        case CARD_MAKE_DIR:
            snprintf(path, 0x100, D_006EB8A0, self->directory, self->name);
            trimSlash(path);
            func_004138D8(D_00649684, D_00649688, path);
            self->request = 0;
            break;
        case CARD_DELETE:
            snprintf(path, 0x100, D_006EB8A0, self->directory, self->name);
#ifdef VERSION_SCPS_15096
            sceMcDelete(D_00649684, D_00649688, path);
#else
            trimSlash(path);
            sceMcDelete(D_00649684, D_00649688, path);
#endif
            self->request = 0;
            break;
        case CARD_LIST:
            snprintf(path, 0x100, D_006EB8A0, self->directory, self->name);
            sceMcGetDir(D_00649684, D_00649688, path, self->listMode, self->listMax, self->listTable);
            self->request = 0;
            break;
        }
    }

    if (self->state == CARD_IDLE)
        return;
    if (sceMcSync(1, &self->command, self->state == CARD_INFO ? &self->infoResult : &self->result) != 1)
        return;

    if (self->state != CARD_INFO) {
        if (self->result == -2)
            self->lastFormat = 0;
        else if (self->result < -10)
            self->lastType = 0;
        if (self->listener && self->result < 0)
            self->listener->table->failed(self->listener, self, self->state, self->result);

        switch (self->state) {
        case CARD_READ:
        case CARD_WRITE:
            switch (self->command) {
            case COMMAND_OPEN:
                if (self->result >= 0) {
                    self->file = self->result;
                    if (self->state == CARD_READ)
                        sceMcRead(self->file, self->buffer, self->length);
                    else
                        sceMcWrite(self->file, self->buffer, self->length);
                } else {
                    self->state = CARD_IDLE;
                    self->done = 1;
                    self->request = 0;
                }
                break;
            case COMMAND_READ:
            case COMMAND_WRITE:
                if (self->result >= 0) {
                    sceMcClose(self->file);
                    self->request = 0;
                } else {
                    self->state = CARD_IDLE;
                    self->done = 1;
                    self->request = 0;
                }
                break;
            case COMMAND_CLOSE:
                self->state = CARD_IDLE;
                self->done = 1;
                break;
            }
            break;
        default:
            self->state = CARD_IDLE;
            self->done = 1;
            break;
        }
        if (self->done)
            self->lastResult = self->result;
    } else {
        bool changed = self->lastType != self->type;
        self->lastType = self->type;
        self->lastSpace = self->space;
        self->lastFormat = self->format;
        self->lastInfoResult = self->infoResult;
        if (self->listener && (self->infoResult < 0 || changed))
            self->listener->table->infoChanged(self->listener, self, self->infoResult);
        self->state = CARD_IDLE;
        self->infoCount++;
    }
}
