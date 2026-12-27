#pragma interface

extern "C" void EntityHandle_destruct(void *);

struct enemy_MonkeyUfo_ParalyzerListener {
    virtual void slot_0();
    virtual void slot_4();
    virtual void slot_8();
    virtual void slot_C();
    virtual ~enemy_MonkeyUfo_ParalyzerListener();

    unsigned char member_4;
};

enemy_MonkeyUfo_ParalyzerListener::~enemy_MonkeyUfo_ParalyzerListener() {
    EntityHandle_destruct(&member_4);
}
