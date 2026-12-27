// State_scene_particle_destruct: destructor of the class whose vtable is at 0x006B64A8
struct EntityState { virtual void key(); virtual ~EntityState(); };
struct State_scene_particle : EntityState { virtual void key(); virtual ~State_scene_particle(); };
State_scene_particle::~State_scene_particle() {}
