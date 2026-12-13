/* Each field is exposed through a presence test and an address accessor. */
typedef struct GraphicsPacket GraphicsPacket;
typedef struct GraphicsRecord GraphicsRecord;

extern int func_003A9670(const GraphicsPacket *);
extern const GraphicsRecord *func_003A9660(const GraphicsPacket *);

extern int func_003A9438(const GraphicsRecord *);
extern const int *func_003A9430(const GraphicsRecord *);
extern int func_003A9458(const GraphicsRecord *);
extern const int *func_003A9448(const GraphicsRecord *);
extern int func_003A9478(const GraphicsRecord *);
extern const int *func_003A9468(const GraphicsRecord *);

#define DEFINE_PACKET_FIELD(name, present, address) \
int name(const GraphicsPacket *packet) \
{ \
    int value; \
    if (!func_003A9670(packet)) { \
        value = 0; \
    } else { \
        const GraphicsRecord *record = func_003A9660(packet); \
        if (!present(record)) \
            value = 0; \
        else \
            value = *address(record); \
    } \
    return value; \
}

DEFINE_PACKET_FIELD(func_003AF1B8, func_003A9438, func_003A9430)
DEFINE_PACKET_FIELD(func_003AF218, func_003A9458, func_003A9448)
DEFINE_PACKET_FIELD(func_003AF278, func_003A9478, func_003A9468)
