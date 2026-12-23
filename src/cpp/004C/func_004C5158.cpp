#pragma interface

extern "C" void EntityHandle_destruct(void *);

struct C_006ACA28 {
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual void slot_C();
    virtual ~C_006ACA28();

    unsigned char member_4;
};

C_006ACA28::~C_006ACA28() {
    EntityHandle_destruct(&member_4);
}
