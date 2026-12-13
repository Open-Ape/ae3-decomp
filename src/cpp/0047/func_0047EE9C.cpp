#pragma interface

extern char D_006A3280[];
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A5108 {
    virtual ~C_006A5108();

    unsigned char reserved_4[0x12C];
    unsigned char member_130;
    unsigned char reserved_131[0xDF];
    unsigned char member_210;
    unsigned char reserved_211[0x7F];
    unsigned char member_290;
    unsigned char reserved_291[0x7F];
    void *field_310;
};

C_006A5108::~C_006A5108() {
    field_310 = D_006A3280;
    func_0010D608(&member_290);
    func_0010D608(&member_210);
    func_0010CE28(&member_130);
    func_00103CE8(this);
}
