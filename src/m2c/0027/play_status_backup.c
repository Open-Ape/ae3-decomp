typedef struct { char *data; unsigned size; } Buffer;
typedef struct { Buffer result; unsigned reserved[2]; } Compressor;
extern void *func_002716BC(void);
extern char *func_0036EDAC(unsigned, const char *, const char *);
extern int func_003713C8(void *, char *);
extern int func_0026FCF0(void *, char *);
extern void func_0036C630(Compressor *, char *, int, int);
extern void func_0036EDE8(char *);
extern void func_0036C74C(Compressor *);
extern void *_Znaj(unsigned);
extern void *memcpy(void *, const void *, unsigned);
extern char D_006ED518[], D_006ED540[], D_00649910[];

/* Serialize the shared archive and player state into one compressed backup. */
#define DEFINE_BACKUP(name) \
void name(Buffer *self) \
{ \
    Compressor compressed; \
    void *source = func_002716BC(); \
    char *data = func_0036EDAC(0x10000, D_006ED540, D_006ED518); \
    int size = func_003713C8(source, data); \
    size += func_0026FCF0(D_00649910, data + size); \
    func_0036C630(&compressed, data, size, 6); \
    func_0036EDE8(data); \
    self->size = compressed.result.size; \
    self->data = _Znaj(self->size); \
    memcpy(self->data, compressed.result.data, self->size); \
    func_0036C74C(&compressed); \
}

DEFINE_BACKUP(func_002717C0)
DEFINE_BACKUP(func_0027187C)

extern char D_006ED558[];
extern void func_0036CC44(const char *, unsigned, char *, unsigned);
extern void func_00371388(void *);
extern int func_003713E0(void *, char *);
extern void func_0026FB54(void *);
extern void func_00270144(void *, char *);

void _ZN16PlayStatusBackup8_restoreEb(Buffer *self, unsigned char skipPlayer)
{
    void *player = D_00649910;
    void *source = func_002716BC();
    char *data = func_0036EDAC(0x10000, D_006ED540, D_006ED558);
    func_0036CC44(self->data, self->size, data, 0x10000);
    func_00371388(source);
    int size = func_003713E0(source, data);
    __asm__("" : : "r"(player));
    if (!skipPlayer) {
        func_0026FB54(player);
        func_00270144(player, data + size);
    }
    func_0036EDE8(data);
}
