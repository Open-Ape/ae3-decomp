#include "common.h"

/* The game's copy of the GCC 3.2 reference-counted string. Only the parts used here. */
struct Rep {
    u32 length;
    u32 capacity;
    s32 references;
};

struct String;
extern "C" void string_M_leak_hard(String *);

struct String {
    char *data;
    Rep *rep() const { return (Rep *)data - 1; }
    void leak()
    {
        if (rep()->references >= 0)
            string_M_leak_hard(this);
    }
    char *begin()
    {
        leak();
        return data;
    }
    char *end()
    {
        leak();
        return data + rep()->length;
    }
};

/* A packet for the debug host: a header followed by the text. */
struct Packet {
    u16 length;
    u16 reserved;
    u16 protocol;
    u8 source;
    u8 destination;
    u32 extra;
    char text[1];
};

/* The host interrupt handler is assumed to change the volatile fields. */
struct Channel {
    volatile u8 busy;
    s32 socket;
    volatile s32 length;
    volatile s32 sent;
    Packet *send;
    void *receive;
    volatile s32 received;
};

extern "C" {
extern Channel D_00742308;
extern u8 D_00742440[];
extern u8 D_00742840[];
s32 sceDeci2ReqSend(s32, char);
}

#define UNCACHED(p) ((u32)(p) | 0x20000000)

/* Sends a line of text to the debug host. */
extern "C" s32 CDeci2Connect_transmit(void *, String *text)
{
    D_00742308.busy = 1;
    D_00742308.length = 0;
    D_00742308.sent = 0;
    D_00742308.received = 0;
    Packet *packet = (Packet *)UNCACHED(D_00742440);
    D_00742308.receive = (void *)UNCACHED(D_00742840);
    D_00742308.send = packet;

    char *out = packet->text;
    s32 count = 0;
    for (char *in = text->begin(); in != text->end(); ++in) {
        char *dst = out;
        ++out;
        ++count;
        *dst = *in;
    }
    *out = 0;
    D_00742308.length = count + 13;
    packet->length = D_00742308.length;
    packet->reserved = 0;
    packet->protocol = 0xE000;
    packet->source = 'E';
    packet->destination = 'H';
    packet->extra = 0;
    /* matching device: the local reference keeps the last call from becoming a tail jump. */
    const s32 &value = sceDeci2ReqSend(D_00742308.socket, 'H');
    return value;
}
