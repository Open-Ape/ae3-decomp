#pragma interface

extern "C" void func_0020AF68(void *);
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A5178 {
    virtual ~C_006A5178();

    unsigned char reserved_4[0x25C];
    unsigned char member_260;
    unsigned char reserved_261[0xDF];
    unsigned char member_340;
    unsigned char reserved_341[0x7F];
    unsigned char member_3C0;
    unsigned char reserved_3C1[0x7F];
    unsigned char member_440;
};

C_006A5178::~C_006A5178() {
    func_0020AF68(this);
    func_0010D608(&member_440);
    func_0010D608(&member_3C0);
    func_0010D608(&member_340);
    func_0010CE28(&member_260);
    func_00103CE8(this);
}
