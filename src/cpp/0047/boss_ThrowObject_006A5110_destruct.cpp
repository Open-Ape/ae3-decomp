#pragma interface

extern char D_006A3280[];
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_ThrowObject_006A5110 {
    virtual ~boss_ThrowObject_006A5110();

    unsigned char reserved_4[0x12C];
    unsigned char member_130;
    unsigned char reserved_131[0xDF];
    unsigned char member_210;
    unsigned char reserved_211[0x7F];
    unsigned char member_290;
    unsigned char reserved_291[0x7F];
    void *field_310;
};

boss_ThrowObject_006A5110::~boss_ThrowObject_006A5110() {
    field_310 = D_006A3280;
    func_0010D608(&member_290);
    func_0010D608(&member_210);
    func_0010CE28(&member_130);
    boss_bossBase_destruct_base(this);
}
