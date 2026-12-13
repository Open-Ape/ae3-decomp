#pragma interface

extern "C" void func_0020AF68(void *);
extern "C" void func_0010D608(void *);
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4FE8 {
    virtual ~C_006A4FE8();

    unsigned char reserved_4[0x13C];
    unsigned char member_140;
    unsigned char reserved_141[0xDF];
    unsigned char member_220;
    unsigned char reserved_221[0xDF];
    unsigned char member_300;
    unsigned char reserved_301[0xDF];
    unsigned char member_3E0;
    unsigned char reserved_3E1[0xDF];
    unsigned char member_4C0;
    unsigned char reserved_4C1[0x7F];
    unsigned char member_540;
    unsigned char reserved_541[0x7F];
    unsigned char member_5C0;
    unsigned char reserved_5C1[0x7F];
    unsigned char member_640;
    unsigned char reserved_641[0x7F];
    unsigned char member_6C0;
};

C_006A4FE8::~C_006A4FE8() {
    func_0020AF68(this);
    func_0010D608(&member_6C0);
    func_0010D608(&member_640);
    func_0010D608(&member_5C0);
    func_0010D608(&member_540);
    func_0010D608(&member_4C0);
    func_0010CE28(&member_3E0);
    func_0010CE28(&member_300);
    func_0010CE28(&member_220);
    func_0010CE28(&member_140);
    func_00103CE8(this);
}
