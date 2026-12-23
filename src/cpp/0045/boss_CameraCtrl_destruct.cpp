#pragma interface

extern "C" void _ZdlPv(void *);
extern "C" void boss_bossBase_destruct_base(void *);

struct boss_CameraCtrl {
    virtual ~boss_CameraCtrl();

    unsigned char reserved_4[0x120];
    void *field_124;
};

boss_CameraCtrl::~boss_CameraCtrl() {
    _ZdlPv(field_124);
    boss_bossBase_destruct_base(this);
}
