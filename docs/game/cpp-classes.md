# C++ classes seen in the executable

The game is written in C++ (GCC 3.2). Some of its strings contain `Class::Member` names, which show part of how the
code is organised. They are leads, not names for specific functions yet: most of them are used by several functions
(as debug or allocation tags), and a C++ function can only be named properly once its parameter types are known
(GCC's encoded "mangled" names include them).

The classes of the game objects have their own page, [classes.md](classes.md). Other matched C++ code uses placeholder
class names until real ones are known: `C_<vtable address>` and `B_<destructor address>` (`src/cpp/`,
`config/cpp_symbols.txt`). Standard library code
(std::vector, std::map with std::string keys, std::deque) is matched from minimal copies of GCC 3.2's libstdc++.

Found by listing the strings that functions refer to (`asm/`, after a split):

| Area | Names in strings |
|---|---|
| Bosses | `boss::bossBase`, `boss::Manager`, `boss::Cutin`, `boss::Drag`, `boss::DemoProxy`, `boss::Util::MotionCamera` |
| Tasks / objects | `CTask::AddTask`, `CBox::noname`, `Liq::Liq`, `Stone::Stone`, `Transmitter::TYPE_AREA`, `Transmitter::TYPE_BANANA` |
| Navigation | `NavGraph::naviList`, `NavGraph::naviErrList` |
| Animation | `Animator::NodeSet`, `Animator::NodeSet::localTransform`, `NodeSet::history` |
| Sound | `SoundBgm::reserveAllocForCostume::hd`, `SoundBgm::reserveAllocForCostume::midi` |
| Debug link | `CDeci2Connect::OnStart` (DECI2 is the PS2 development-kit debug protocol) |
| C++ library | `basic_string::assign`, `at`, `insert`, `replace`, `reserve`, `resize`, `substr`, `_M_check`, `_S_create` (GCC's `std::string`; the end of `.text`, around `0x00626CB0`-`0x00627F00`, holds its out-of-line functions) |

`CTask::AddTask` (at `0x001EF4CC`) and `CDeci2Connect::OnStart` (`0x00357BEC`) are each referred to by exactly one
function, which is most likely the function of that name.

The PAL executable has the same names. The Japanese one, which is older, says `boss::Base` instead of `boss::bossBase`,
and four signatures are not in it: a constructor of `Recorder`, `LoadScreenProcessState::onUpdate`,
`SoundStream::init` and `Tim2::initialize2`. The constructor of `OnceAllocator` takes no size there.

## Functions named from their own signatures

Many game functions pass `__PRETTY_FUNCTION__`, their full C++ signature, as a tag (to the memory or file managers,
or to error messages): `bool CdvdFile::initialize(const char*)`, `void AnimBlender::getMotion(I3mPosture_s*, int)`,
`virtual void* MemoryManagerFileBufferAllocator::alloc(int, const char*)`. A signature that exactly one function
refers to names that function. 54 functions are named this way in `config/symbol_addrs.txt`, with
their mangled names: each signature was compiled with the EE g++ itself and the resulting symbol demangled back to
the same signature, so the mangling is the compiler's own. The readable signature is on the comment line above each
entry. Left out:

- constructors: GCC 3 emits two copies of each (complete object and base object, usually identical code), and which
  copy is which cannot be told apart, so their signatures are always referred to by two functions;
- functions in anonymous namespaces (`<unnamed>::...`): their mangled names contain a name derived from the
  original file, which is not known;
- signatures referred to by more than one function (inlined copies).

The game was built without run-time type information. The type-name strings in the executable all belong to the C++
runtime and the standard library (`__cxxabiv1::__class_type_info`, `std::logic_error`, the streams and locale facets),
so the vtables of the game's own classes carry no class names.

`simd::Octaword` in these signatures is not a 128-bit integer but a text of 32 bytes (eight words, two registers):
`enemy::zak_srb_nrm::BaseProcess::initialize` gets the name of the object and the name of its type in it, both made by
`Octaword_fromText`. `include/game/entity.h` declares it.

## Classes outside the game objects

893 functions set a table of virtual functions and use a text. 137 of them build game objects ([classes.md](classes.md)). The
other 756 were read one by one. Most of their texts name files, bones, sounds or cameras. These name a class:

| Class | Table | Size | What shows it |
|---|---|---:|---|
| `SpriteEmitter` | `0x006A6160` | 0x390 | constructor passes the text as type; the factory `0x0015FF18` compares it |
| `PolylineEmitter` | `0x006A60F0` | 0x400 | the same |
| `CylinderEmitter` | `0x006A6080` | 0x440 | the same |
| `BitmapTagHandler` | `0x006AD518` | | constructor stores the text as the name; the tag it handles is `bitmap` |
| `StopTagHandler` | `0x006AD668` | | the same; the tag is `stop` |
| `CBox` | `0x006AD730` | | constructor stores `CBox::noname` as the default name |
| `CSpr` | `0x006AD570` | | constructor stores the text as a remark in its task; likely |
| `MonkeyDB` | | 0x8 | signature of the constructor |
| `<unnamed>::OnceAllocator` | `0x006AD648` | 0x10 | signature of the constructor |
| `<unnamed>::LocalExdbAllocator` | `0x006AF000` | | signature of the constructor, which is inlined in 39 functions |
| `Scene::Ambient` | `0x006A4438` | 0x50 | signature of `LMAlloc<Scene::Ambient>::allocate`, the vector of these objects |
| `Scene::DirLight` | `0x006A4470` | 0x60 | the same for `Scene::DirLight` |
| `Scene::PointLight` | `0x006A4B48` | 0x60 | the same for `Scene::PointLight` |
| `Scene::HemiSphLight` | `0x006AF7F0` | 0x70 | the same for `Scene::HemiSphLight` |
| `Scene::SpotLight` | `0x006AF7B8` | 0x80 | the same for `Scene::SpotLight` |
| `Scene::LightManager::LightRegion` | | 0x80 | the same for `Scene::LightManager::LightRegion` |

Their constructors and destructors have these names (`SpriteEmitter_construct`, `Scene_DirLight_destruct`), except for
`LocalExdbAllocator`, which has no function of its own.

Likely, and not used as names yet: the modes of the game and the mini games give their name to the main task they start with
`0x0025B1BC` or a sibling: `GameTitle` (`0x006AE788`), `Fortune12Signs` (`0x006AD8A8`), `FortuneSynastry` (`0x006AD8B8`),
`FortuneTitle` (`0x006AD8C8`), `FortuneToday` (`0x006AD8D8`), `ApeFistChar` (`0x006B0970`), `ApeFistGameMain` (`0x006B09A0`),
`ApeFistOption` (`0x006B09C8`), `ApeFistInst` (`0x006B09D8`), `ApeFistTitle` (`0x006B09E8`), `ApeThrowGame` (`0x006B0AA0`),
`ApeThrowRecord` (`0x006B0AB0`), `ApeThrowSelect` (`0x006B0AD0`), `ApeThrowVs` (`0x006B0B00`), `ApeThrowTitle`
(`0x006B0B10`). `ApeFistPlayer` and `ApeThrowWinner` are used by two classes each. A window is called `CCaptionWin`
(`0x006AD748`), a camera `CtrlCam` (`0x006A3D48`). The actions of the player pass a 16-byte name to `0x0032593C`
(`FlyerAction`, `Greet`, `NetJumping`, `NetLying`, `NetStanding`, `WallRunning`, `Glide`, `StandSwing`): their list has not
been read completely.
