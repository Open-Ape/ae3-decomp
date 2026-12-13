#pragma interface

extern "C" void func_0036EDE8(void *);
extern "C" void func_0024D358(void *);

struct C_006AD640 {
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual void slot_C();
    virtual ~C_006AD640();

    unsigned char reserved_4[0x8];
    void *field_C;
};

C_006AD640::~C_006AD640() {
    func_0036EDE8(field_C);
    func_0024D358(this);
}
