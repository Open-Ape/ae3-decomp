#include "common.h"

/*
 * expat 1.95.8 (xmlparse.c) as built in the game (x030926, -O2 -G8, XML_CONTEXT_BYTES 1024).
 * Four expat functions in a row, each under its own address: XML_GetBuffer (0x003D7180), XML_StopParser
 * (0x003D7330), XML_ResumeParser (0x003D7388) and XML_GetParsingStatus (0x003D7468).
 */
typedef struct Parser Parser;
typedef struct Encoding Encoding;
typedef s32 (*Processor)(Parser *, const char *, const char *, const char **);

struct Encoding {
    u8 pad0[0x30];
    void (*updatePosition)(const Encoding *, const char *, const char *, void *);
};

typedef struct {
    u32 parsing;
    u8 finalBuffer;
} ParsingStatus;

struct Parser {
    u8 pad0[0x8];
    char *m_buffer;                     /* 0x08 */
    void *(*malloc_fcn)(u32);           /* 0x0C */
    void *(*realloc_fcn)(void *, u32);  /* 0x10 */
    void (*free_fcn)(void *);           /* 0x14 */
    const char *m_bufferPtr;            /* 0x18 */
    char *m_bufferEnd;                  /* 0x1C */
    const char *m_bufferLim;            /* 0x20 */
    u8 pad24[0x4];
    s64 m_parseEndByteIndex;            /* 0x28 */
    const char *m_parseEndPtr;          /* 0x30 */
    u8 pad34[0x98 - 0x34];
    const Encoding *m_encoding;         /* 0x98 */
    u8 pad9C[0x110 - 0x9C];
    Processor m_processor;              /* 0x110 */
    s32 m_errorCode;                    /* 0x114 */
    const char *m_eventPtr;             /* 0x118 */
    const char *m_eventEndPtr;          /* 0x11C */
    const char *m_positionPtr;          /* 0x120 */
    u8 pad124[0x198 - 0x124];
    u8 m_position[0x1E8 - 0x198];       /* 0x198 */
    ParsingStatus m_parsingStatus;      /* 0x1E8 */
};

#define parsing m_parsingStatus.parsing
#define finalBuffer m_parsingStatus.finalBuffer

enum { XML_INITIALIZED, XML_PARSING, XML_FINISHED, XML_SUSPENDED };
enum { XML_STATUS_ERROR, XML_STATUS_OK, XML_STATUS_SUSPENDED };
#define XML_ERROR_NONE 0
#define XML_ERROR_NO_MEMORY 1
#define XML_ERROR_SUSPENDED 33
#define XML_ERROR_NOT_SUSPENDED 34
#define XML_ERROR_FINISHED 36
#define XML_CONTEXT_BYTES 1024
#define INIT_BUFFER_SIZE 1024

extern s32 errorProcessor(Parser *, const char *, const char *, const char **);
extern void *memmove(void *, const void *, u32);
extern void *memcpy(void *, const void *, u32);
extern void func_00428B50(const char *file, s32 line, const char *expr); /* __assert */

void *func_003D7180(Parser *parser, s32 len)
{
    switch (parser->parsing) {
    case XML_SUSPENDED:
        parser->m_errorCode = XML_ERROR_SUSPENDED;
        return NULL;
    case XML_FINISHED:
        parser->m_errorCode = XML_ERROR_FINISHED;
        return NULL;
    default:;
    }

    if (len > parser->m_bufferLim - parser->m_bufferEnd) {
        s32 neededSize = len + (parser->m_bufferEnd - parser->m_bufferPtr);
        s32 keep = parser->m_bufferPtr - parser->m_buffer;

        if (keep > XML_CONTEXT_BYTES)
            keep = XML_CONTEXT_BYTES;
        neededSize += keep;
        if (neededSize <= parser->m_bufferLim - parser->m_buffer) {
            if (keep < parser->m_bufferPtr - parser->m_buffer) {
                s32 offset = (parser->m_bufferPtr - parser->m_buffer) - keep;
                memmove(parser->m_buffer, &parser->m_buffer[offset], parser->m_bufferEnd - parser->m_bufferPtr + keep);
                parser->m_bufferEnd -= offset;
                parser->m_bufferPtr -= offset;
            }
        } else {
            char *newBuf;
            s32 bufferSize = parser->m_bufferLim - parser->m_bufferPtr;
            if (bufferSize == 0)
                bufferSize = INIT_BUFFER_SIZE;
            do {
                bufferSize *= 2;
            } while (bufferSize < neededSize);
            newBuf = (char *)parser->malloc_fcn(bufferSize);
            if (newBuf == 0) {
                parser->m_errorCode = XML_ERROR_NO_MEMORY;
                return NULL;
            }
            parser->m_bufferLim = newBuf + bufferSize;
            if (parser->m_bufferPtr) {
                s32 keep = parser->m_bufferPtr - parser->m_buffer;
                if (keep > XML_CONTEXT_BYTES)
                    keep = XML_CONTEXT_BYTES;
                memcpy(newBuf, &parser->m_bufferPtr[-keep], parser->m_bufferEnd - parser->m_bufferPtr + keep);
                parser->free_fcn(parser->m_buffer);
                parser->m_buffer = newBuf;
                parser->m_bufferEnd = parser->m_buffer + (parser->m_bufferEnd - parser->m_bufferPtr) + keep;
                parser->m_bufferPtr = parser->m_buffer + keep;
            } else {
                parser->m_bufferEnd = newBuf + (parser->m_bufferEnd - parser->m_bufferPtr);
                parser->m_bufferPtr = parser->m_buffer = newBuf;
            }
        }
    }
    return parser->m_bufferEnd;
}

/* XML_StopParser */
s32 func_003D7330(Parser *parser, u8 resumable)
{
    switch (parser->parsing) {
    case XML_SUSPENDED:
        if (resumable) {
            parser->m_errorCode = XML_ERROR_SUSPENDED;
            return XML_STATUS_ERROR;
        }
        parser->parsing = XML_FINISHED;
        break;
    case XML_FINISHED:
        parser->m_errorCode = XML_ERROR_FINISHED;
        return XML_STATUS_ERROR;
    default:
        if (resumable) {
            parser->parsing = XML_SUSPENDED;
        } else
            parser->parsing = XML_FINISHED;
    }
    return XML_STATUS_OK;
}

/* XML_ResumeParser */
s32 func_003D7388(Parser *parser)
{
    s32 result = XML_STATUS_OK;

    if (parser->parsing != XML_SUSPENDED) {
        parser->m_errorCode = XML_ERROR_NOT_SUSPENDED;
        return XML_STATUS_ERROR;
    }
    parser->parsing = XML_PARSING;

    parser->m_errorCode = parser->m_processor(parser, parser->m_bufferPtr, parser->m_parseEndPtr, &parser->m_bufferPtr);

    if (parser->m_errorCode != XML_ERROR_NONE) {
        parser->m_eventEndPtr = parser->m_eventPtr;
        parser->m_processor = errorProcessor;
        return XML_STATUS_ERROR;
    } else {
        switch (parser->parsing) {
        case XML_SUSPENDED:
            result = XML_STATUS_SUSPENDED;
            break;
        case XML_INITIALIZED:
        case XML_PARSING:
            if (parser->finalBuffer) {
                parser->parsing = XML_FINISHED;
                return result;
            }
        default:;
        }
    }

    parser->m_encoding->updatePosition(parser->m_encoding, parser->m_positionPtr, parser->m_bufferPtr, parser->m_position);
    parser->m_positionPtr = parser->m_bufferPtr;
    return result;
}

extern const char D_00723908[];
extern const char D_00723918[];

/* XML_GetParsingStatus */
void func_003D7468(Parser *parser, ParsingStatus *status)
{
    if (status == NULL)
        func_00428B50(D_00723908, 0x6CB, D_00723918);
    *status = parser->m_parsingStatus;
}
