#pragma interface

extern char D_006A3280[];
extern "C" void func_0010CE28(void *);
extern "C" void func_00103CE8(void *);

struct C_006A5030 {
    virtual ~C_006A5030();

    unsigned char reserved_4[0x12C];
    unsigned char member_130;
    unsigned char reserved_131[0xDF];
    void *field_210;
};

C_006A5030::~C_006A5030() {
    field_210 = D_006A3280;
    func_0010CE28(&member_130);
    func_00103CE8(this);
}
