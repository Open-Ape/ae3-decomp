# libstdc++ (GCC 3.2)

Four of GCC 3.2's libstdc++ sources compile to the game's code unchanged: `src/functexcept.cc` (`std::__throw_*`),
`src/stdexcept.cc` (`logic_error`, `runtime_error` and their subclasses) and the generic locale model's
`config/locale/generic/collate_members.cc` and `messages_members.cc` (as `.cpp`). That is 43 functions, all reported
OK by `tools/build.sh`. The sources are under the GPL with the libstdc++ runtime exception, stated in each file.

Compiled with EE GCC 3.2 build 030926 (`build.compiler`) and `-O2 -G0 -nostdinc++ -fno-implicit-templates`, as
libstdc++'s `src/` Makefile does (`build.flags`). The headers are in `include/libstdcxx/`: the include tree
libstdc++'s Makefile assembles for this target, with `os/newlib`, the generic `atomicity.h` (the game's reference
counts do not use `ll`/`sc`), the generic locale model, stdio-based I/O and single-threaded `gthr`. newlib's
headers (`include/newlib/`, `include/gcc/`) provide the C library underneath.

Sony patched the rest of the library: `ios.cc`, `locale.cc`, `localename.cc`, `basic_file_stdio.cc` (its
destructor flushes before closing), the locale members, and libsupc++'s `eh_alloc.cc`. No 3.2.x release, flag or
compiler reproduces those files, so they are not here. Template instances and inline functions that these objects
emit in `.gnu.linkonce` sections are not compared (`tools/compare_obj.py` reads `.text`).

How the addresses were found: a separate project relinks the whole executable from these objects and reproduces its
SHA-1, so each function's address and size come from the link map. Several of these functions have C++ exception
landing pads after their `jr ra`. Their sizes in `config/symbol_addrs.txt` keep the pads inside the function.
