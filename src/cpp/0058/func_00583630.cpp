#pragma interface

extern char D_006B3D70[];
extern "C" void func_00352A28(void *);
extern "C" void func_00584E50(void *);
extern "C" void func_00323730(void *);

struct C_006B1D60 {
    virtual ~C_006B1D60();

    unsigned char reserved_4[0x2C];
    unsigned char member_30;
    unsigned char reserved_31[0x17];
    void *field_48;
};

C_006B1D60::~C_006B1D60() {
    field_48 = D_006B3D70;
    func_00352A28(&field_48);
    func_00584E50(&member_30);
    func_00323730(this);
}
