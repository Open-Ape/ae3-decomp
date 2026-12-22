# C++ classes seen in the executable

The game is written in C++ (GCC 3.2). Some of its strings contain `Class::Member` names, which show part of how the
code is organised. They are leads, not names for specific functions yet: most of them are used by several functions
(as debug or allocation tags), and a C++ function can only be named properly once its parameter types are known
(GCC's encoded "mangled" names include them).

Matched C++ code uses placeholder class names until real ones are known: `C_<vtable address>` and
`B_<destructor address>`, about 620 classes so far (`src/cpp/`, `config/cpp_symbols.txt`). Standard library code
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
