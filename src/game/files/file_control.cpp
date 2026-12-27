/*
 * How FileControl_default connects with file3.irx on the second processor (IOP), and FileControl_cdvd, a second way to read
 * files, which nothing uses. The header says more about both.
 */
#include "game/files/file_control.h"
#include "game/system/memory_manager.h"

/* A SIF command of the system: sets a software register of the other processor. */
enum { SIF_CMD_SET_SREG = 0x80000001 };

struct IopRegisterPacket {
    u8 header[0x10];        /* 0x00: sceSifCmdHdr */
    s32 number;             /* 0x10 */
    s32 value;              /* 0x14 */
};

/* file3.irx (file.irx in the Japanese version) gets its settings in these registers of the second processor. */
enum IopRegister {
    IOP_ARCHIVE_SECTOR = 0x19,      /* where DATA.BIN begins on the disc */
    IOP_ARCHIVE_CONTENTS = 0x1A,    /* its table of contents, an address of the second processor */
    IOP_ANSWER_COMMAND = 0x1B,      /* the SIF command for its answers */
    IOP_RING_COMMAND = 0x1C,        /* the SIF command that comes with new commands in the ring */
    IOP_RING_SIZE = 0x1D,           /* bytes */
    IOP_UNKNOWN_1E = 0x1E,          /* 0x80 */
    IOP_BEGIN = 0x1F                /* 1: all settings are there */
};

/* Its answers, in the registers of the main processor. */
enum AnswerRegister {
    ANSWER_RING = 0x1E,             /* the address of the ring on the second processor */
    ANSWER_READY = 0x1F             /* not 0 when the module is ready */
};

extern "C" {
extern IopRegisterPacket iopRegisterPacket;
extern const char D_006DB3C0[];     /* "command_buffer" */
extern const char D_006DB380[];     /* "bool FileControl_default::initializeSifCmd(int, int, int, int)" */

void FileControl_default_onAnswer(struct FileAnswer *answer, FileControl_default *self);

s32 sceSifSendCmd(u32 command, void *packet, s32 packetSize, void *source, void *target, s32 size);
s32 sceSifAddCmdHandler(s32 command, void *handler, void *data);
s32 sceSifDmaStat(s32 transfer);        /* below 0: it is over */
s32 sceSifGetSreg(s32 number);

/* Functions of CdvdFile. */
bool CdvdFile_update(CdvdFile *);
bool CdvdFile_wait(CdvdFile *, s32 request, u8 block);
bool CdvdFile_getInfo(CdvdFile *, s32 *result, const char *path, FileInfo *info);
bool CdvdFile_readFolder(CdvdFile *, s32 *result, const char *path, void *entries, s32 maxEntries, s32 maxNameBytes);
bool CdvdFile_readFile(CdvdFile *, s32 *result, const char *path, void *target, s32 offset, s32 size);
bool CdvdFile_getResult(CdvdFile *, s32 request, s32 *result);
bool CdvdFile_release(CdvdFile *, s32 request);

/* Returns the number of the transfer; 0 if it could not be started. */
s32 FileControl_default_setIopRegister(FileControl_default *, s32 number, s32 value)
{
    iopRegisterPacket.number = number;
    iopRegisterPacket.value = value;
    return sceSifSendCmd(SIF_CMD_SET_SREG, &iopRegisterPacket, sizeof(iopRegisterPacket), 0, 0, 0);
}

}

/* Sets a register and waits for the end of the transfer. Leaves the function with false if it cannot be sent. */
#define SET_IOP_REGISTER(number, value)                                                                                    \
    if (!(transfer = FileControl_default_setIopRegister(this, number, value)))                                             \
        return false;                                                                                                      \
    while (sceSifDmaStat(transfer) >= 0)

/*
 * Called at the start of the program with (1, 1, 0x2000, 0x80). Tells file3.irx where the archive on the disc is and how both
 * sides talk to each other, waits until the module is ready, and makes the ring for the commands (ringSize bytes).
 */
bool FileControl_default::initializeSifCmd(int answerCommand, int ringCommand, int ringSize, int unknown)
{
    s32 transfer;

    sceSifAddCmdHandler(answerCommand, (void *)FileControl_default_onAnswer, this);
    SET_IOP_REGISTER(IOP_ARCHIVE_SECTOR, CdvdFile::instance().firstSector);
    SET_IOP_REGISTER(IOP_ARCHIVE_CONTENTS, (s32)CdvdFile::instance().iopContents);
    SET_IOP_REGISTER(IOP_ANSWER_COMMAND, answerCommand);
    SET_IOP_REGISTER(IOP_RING_COMMAND, ringCommand);
    SET_IOP_REGISTER(IOP_RING_SIZE, ringSize);
    SET_IOP_REGISTER(IOP_UNKNOWN_1E, unknown);
    SET_IOP_REGISTER(IOP_BEGIN, 1);
    while (!sceSifGetSreg(ANSWER_READY))
        ;

    if (!(iopRing = sceSifGetSreg(ANSWER_RING)))
        return false;
    if (!(begin = (u8 *)MemoryManager_allocate(ringSize, D_006DB3C0, D_006DB380)))
        return false;
    end = begin + ringSize;
    sending = begin;
    sent = begin;
    write = begin;
    sifCommand = ringCommand;
    for (s32 i = 0; i < FILE_REQUESTS; i++) {
        requests[i].magic = 0;
        requests[i].number = 0;
        requests[i].progress = 0;
        requests[i].flags.command = 0;
        requests[i].flags.done = 0;
        requests[i].result = 0;
    }
    return true;
}

extern "C" {
/* Nothing to send: every request is finished at once. */
bool FileControl_cdvd_update(FileControl_cdvd *)
{
    return CdvdFile_update(&CdvdFile::instance());
}

bool FileControl_cdvd_wait(FileControl_cdvd *, s32 request, u8 block)
{
    return CdvdFile_wait(&CdvdFile::instance(), request, block);
}

bool FileControl_cdvd_getInfo(FileControl_cdvd *, s32 *request, const char *path, FileInfo *info)
{
    return CdvdFile_getInfo(&CdvdFile::instance(), request, path, info);
}

bool FileControl_cdvd_readFolder(FileControl_cdvd *, s32 *request, const char *path, void *entries, s32 maxEntries,
                                s32 maxNameBytes)
{
    return CdvdFile_readFolder(&CdvdFile::instance(), request, path, entries, maxEntries, maxNameBytes);
}

bool FileControl_cdvd_readFile(FileControl_cdvd *, s32 *request, const char *path, void *target, s32 offset, s32 size)
{
    return CdvdFile_readFile(&CdvdFile::instance(), request, path, target, offset, size);
}

/*
 * The requests that this control does not know: writeFile, createFile, open, close, seek, read, write... They do nothing.
 * FileControl has nine functions at this place and here are only eight, so it is not certain which one is which.
 */
bool FileControl_cdvd_ignoreWriteFileOrCreateFile()
{
    return true;
}

/* A request that the control for the disc does not support, probably createFile or open; it does nothing and says true. */
bool FileControl_cdvd_ignoreCreateFileOrOpen()
{
    return true;
}

/* A request that the control for the disc does not support, probably open or close; it does nothing and says true. */
bool FileControl_cdvd_ignoreOpenOrClose()
{
    return true;
}

/* A request that the control for the disc does not support, probably close or seek; it does nothing and says true. */
bool FileControl_cdvd_ignoreCloseOrSeek()
{
    return true;
}

/* A request that the control for the disc does not support, probably seek or read; it does nothing and says true. */
bool FileControl_cdvd_ignoreSeekOrRead()
{
    return true;
}

/* A request that the control for the disc does not support, probably read or write; it does nothing and says true. */
bool FileControl_cdvd_ignoreReadOrWrite()
{
    return true;
}

/* A request that the control for the disc does not support, probably write or setPaused; it does nothing and says true. */
bool FileControl_cdvd_ignoreWriteOrSetPaused()
{
    return true;
}

/* A request that the control for the disc does not support, probably setPaused or cancel; it does nothing and says true. */
bool FileControl_cdvd_ignoreSetPausedOrCancel()
{
    return true;
}

bool FileControl_cdvd_getProgress(FileControl_cdvd *, s32, s32 *bytes)
{
    *bytes = 0;
    return true;
}

bool FileControl_cdvd_getResult(FileControl_cdvd *, s32 request, s32 *result)
{
    return CdvdFile_getResult(&CdvdFile::instance(), request, result);
}

bool FileControl_cdvd_release(FileControl_cdvd *, s32 request)
{
    return CdvdFile_release(&CdvdFile::instance(), request);
}

}
