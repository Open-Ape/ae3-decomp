#pragma interface

extern "C" void _ZdlPv(void *);
extern "C" void PlayerGrip_destruct_base(void *);

struct PlayerRope {
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual ~PlayerRope();

    unsigned char reserved_4[0x4];
    void *field_8;
};

PlayerRope::~PlayerRope() {
    _ZdlPv(field_8);
    PlayerGrip_destruct_base(this);
}
