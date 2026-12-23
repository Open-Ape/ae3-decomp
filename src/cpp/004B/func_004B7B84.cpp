#pragma interface

extern "C" void EntityHandle_destruct(void *);

struct C_006A85F0 {
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual void slot_C();
    virtual ~C_006A85F0();

    unsigned char member_4;
};

C_006A85F0::~C_006A85F0() {
    EntityHandle_destruct(&member_4);
}
