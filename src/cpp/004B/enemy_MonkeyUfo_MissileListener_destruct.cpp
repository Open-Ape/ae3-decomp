#pragma interface

extern "C" void EntityHandle_destruct(void *);

struct enemy_MonkeyUfo_MissileListener {
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual void slot_C();
    virtual ~enemy_MonkeyUfo_MissileListener();

    unsigned char member_4;
};

enemy_MonkeyUfo_MissileListener::~enemy_MonkeyUfo_MissileListener() {
    EntityHandle_destruct(&member_4);
}
