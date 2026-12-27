/* Each field is exposed through a presence test and an address accessor. */
typedef struct GraphicsPacket GraphicsPacket;
typedef struct GraphicsRecord GraphicsRecord;

extern int I3dLayer_hasTextureTransform(const GraphicsPacket *);
extern const GraphicsRecord *I3dLayer_getTextureTransform(const GraphicsPacket *);

extern int I3dTextureTransform_hasOffset(const GraphicsRecord *);
extern const int *I3dTextureTransform_getOffset(const GraphicsRecord *);
extern int I3dTextureTransform_hasScale(const GraphicsRecord *);
extern const int *I3dTextureTransform_getScale(const GraphicsRecord *);
extern int I3dTextureTransform_hasRotation(const GraphicsRecord *);
extern const int *I3dTextureTransform_getRotation(const GraphicsRecord *);

#define DEFINE_PACKET_FIELD(name, present, address) \
int name(const GraphicsPacket *packet) \
{ \
    int value; \
    if (!I3dLayer_hasTextureTransform(packet)) { \
        value = 0; \
    } else { \
        const GraphicsRecord *record = I3dLayer_getTextureTransform(packet); \
        if (!present(record)) \
            value = 0; \
        else \
            value = *address(record); \
    } \
    return value; \
}

DEFINE_PACKET_FIELD(I3dLayer_getTextureOffset, I3dTextureTransform_hasOffset, I3dTextureTransform_getOffset)
DEFINE_PACKET_FIELD(I3dLayer_getTextureScale, I3dTextureTransform_hasScale, I3dTextureTransform_getScale)
DEFINE_PACKET_FIELD(I3dLayer_getTextureRotation, I3dTextureTransform_hasRotation, I3dTextureTransform_getRotation)
