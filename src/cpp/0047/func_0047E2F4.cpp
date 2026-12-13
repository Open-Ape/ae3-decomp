#pragma interface

extern char D_006A3280[];
extern "C" void func_0010D608(void *);
extern "C" void func_00103CE8(void *);

struct C_006A4F50 {
    virtual ~C_006A4F50();

    unsigned char reserved_4[0x12C];
    unsigned char member_130;
    unsigned char reserved_131[0x7F];
    unsigned char member_1B0;
    unsigned char reserved_1B1[0x7F];
    void *field_230;
};

C_006A4F50::~C_006A4F50() {
    field_230 = D_006A3280;
    func_0010D608(&member_1B0);
    func_0010D608(&member_130);
    func_00103CE8(this);
}
