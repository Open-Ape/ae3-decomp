#pragma interface

extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A5318 {
    virtual ~C_006A5318();

    unsigned char reserved_4[0x25C];
    unsigned char member_260;
    unsigned char reserved_261[0xDF];
    unsigned char member_340;
    unsigned char reserved_341[0xDF];
    unsigned char member_420;
};

C_006A5318::~C_006A5318() {
    func_0010D608(&member_420);
    func_0010CE28(&member_340);
    func_0010CE28(&member_260);
    func_00103CE8(this);
}
