#include "common.h"

/* Picture transfer request. Field names are inferred from the slot check and the 16 by 16 block count. */
struct Request {
    s32 field0, id, slot, width, height;
    u8 done, convert;
};

struct Header {
    u16 magic[2];
    s16 hasFormat;
    u16 format;
    s16 width, height;
    u8 kind, pad;
    u16 length;
    u8 data[1];
};

extern "C" bool ipicture_hasMagic(u16 *magic);
extern "C" s32 *getTexDb(void);
extern "C" s32 TexDb_getPixels(s32 *manager, s32 id);
/* matching device: count is declared s32 here, while the definition takes u16; only the s32 prototype gives the retail code. */
extern "C" s32 ipuQueue_add(const void *data, s32 buffer, u16 length, s32 count, u8 format, u8 kind);

/* Queues the transfer of a picture whose header fits the request; true when it got a slot. */
extern "C" bool Ipicture_startDecoding(Request *self, Header *header) {
    if (!ipicture_hasMagic(header->magic)) return false;
    if (header->width != self->width || header->height != self->height) return false;

    s32 *slot = &self->slot;
    if (*slot >= 0) return false;

    u8 format = 0x10;
    if (header->hasFormat)
        format = ((header->format >> 8) & 0xF0) | (*(u8 *)&header->format & 0xF);

    bool convert = (format & 0xF0) == 0x20;
    self->done = 0;
    s32 buffer = TexDb_getPixels(getTexDb(), self->id);
    u16 length = header->length;
    u8 *data = header->data;

    /* matching device: a cast in one arm and a mask in the other keep the two 16-bit truncations apart. */
    s32 count;
    if (convert)
        count = (u16)((self->width / 16) * (self->height / 16) * 48);
    else
        count = ((u32)(self->width * self->height) >> 2) & 0xFFFF;

    *slot = ipuQueue_add(data, buffer, length, count, format, header->kind);
    if (self->slot < 0) return false;
    if (convert) self->convert = 1;
    return true;
}
