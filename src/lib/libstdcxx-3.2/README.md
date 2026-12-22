# libstdc++ (GCC 3.2)

Four of GCC 3.2's libstdc++ sources compile to the game's code unchanged: `src/functexcept.cc` (`std::__throw_*`),
`src/stdexcept.cc` (`logic_error`, `runtime_error` and their subclasses) and the generic locale model's
`config/locale/generic/collate_members.cc` and `messages_members.cc` (as `.cpp`). That is 57 functions, all reported OK
by `tools/build.sh`. The sources are under the GPL with the libstdc++ runtime exception, stated in each file.

Compiled with EE GCC 3.2 build 030926 (`build.compiler`) and `-O2 -G0 -nostdinc++ -fno-implicit-templates`, as
libstdc++'s `src/` Makefile does (`build.flags`). The headers are in `include/libstdcxx/`: the include tree libstdc++'s
Makefile assembles for this target, with `os/newlib`, the generic `atomicity.h` (the game's reference counts do not use
`ll`/`sc`), the generic locale model, stdio-based I/O and single-threaded `gthr`. newlib's headers (`include/newlib/`,
`include/gcc/`) provide the C library underneath.

The EE library also differs from the GCC 3.2 release in its streams, locale implementation and exception allocation.
Some stream differences can be traced to earlier GCC revisions.

The addresses of the functions in the four original source files were found with the link map of AutoMoo's separate
rebuild, which relinks the whole executable (pull requests 2 to 5). Each is confirmed here, because the function compiles
to the bytes at that address. Several of these functions have C++ exception landing pads after their `jr ra`. Their sizes in
`config/symbol_addrs.txt` keep the pads inside the function.

`string_stream_members.cpp` instantiates selected members from the bundled GCC 3.2 headers. These cover
`basic_string<char>`, input and seeking in stream buffers, and pointer formatting in `num_put<char>`.
`tools/compare_obj.py` checks their `.gnu.linkonce.t.*` sections with the addresses in
`config/cpp_symbols_libstdcxx.txt`. The stream-buffer destructor loads the address point of the virtual table at
`0x006B7D20`. Its entries confirm the destructor, seek functions and `uflow`. The string constructor calls both the
repeated-character construction routine and the allocator helper.

The four instantiations in `ee-stream/` use the earlier stream-buffer ABI. The constructor at 0x006239F8 sets the
putback size to one at offset 0x38 and clears the pointer at 0x3C. The string-buffer vtable at 0x006B7C78 confirms both
destructors and setbuf. Its methods access the string at 0x4C. File-buffer xsgetn reads the putback flag at 0x48 and
calls the out-of-line destruction helper at 0x006235C8. The include path for this translation unit selects the
historical streambuf and streambuf.tcc. The header declares that helper out of line. The historical headers come from
[GCC revision c7bbe0c4](https://github.com/gcc-mirror/gcc/tree/c7bbe0c4/libstdc%2B%2B-v3/include).

The historical stream-buffer header also supplies the putback and bulk I/O members in `ee_stream_io.cpp`. The
destruction helper is defined out of line there. The retail putback code calls the get-area setter. Bulk output calls
both the output-space and output-pointer helpers.

The EE stream layout places the exception mask and state in `basic_ios`. Its `clear` method at `0x00625C70` reads the
mask at 0xBC and uses the stream buffer and state at 0xC0 and 0xC4. The `time_put<char>` formatting method loads the
locale at offset 0xA8 in `ios_base`. The February GCC header places the two state fields around the stream-buffer
pointer.
[GCC basic_ios header](https://github.com/gcc-mirror/gcc/blob/1bc59af5/libstdc%2B%2B-v3/include/bits/basic_ios.h)

The `ee-file/` build uses the February 2002 stdio backend and file, string and stream-buffer headers. The complete
`__basic_file<char>` source and the explicit stream instantiations reproduce the retail file-open modes, buffering and
seek operations. The `fstream` overlay declares the EE char specializations for the internal and putback buffer
allocators separately; their bodies are in `src/m2c_o2/0062/filebuf_buffers.cpp`.
[GCC library source at 1bc59af5](https://github.com/gcc-mirror/gcc/tree/1bc59af5/libstdc%2B%2B-v3)

The `ee-locale/` build uses the same February revision for the locale facets, stream iterator, string and stream storage
layout. The currency and Boolean facets call the numeric and monetary punctuation accessors out of line. The
`time_get<char>` date and time functions reference the distinct `%x` and `%X` format strings. The codecvt virtual table
identifies the identical narrow input and output conversions by slot.
[GCC locale instantiations](https://github.com/gcc-mirror/gcc/blob/1bc59af5/libstdc%2B%2B-v3/src/locale-inst.cc)

The historical `localefwd.h` and vector header supply the earlier layout of the locale implementation. The retail
category replacement releases its name through the shared string representation, and `locale::global` calls the
out-of-line unsigned minimum. The `ctype<char>` virtual table at `0x006B7638` identifies its complete and deleting
destructors. Both EE compilers report `sizeof(long double) == 8`. Selecting that width in the library limits reproduces
the grouping-buffer allocation in `money_put<char>::do_put`.
[GCC locale implementation](https://github.com/gcc-mirror/gcc/blob/1bc59af5/libstdc%2B%2B-v3/src/locale.cc)

The `ee-containers-*` folders hold the containers and algorithms that the game's own code instantiates: vectors, lists,
deques and trees of the game's records. They were compiled with the game's code, so they are built with its compiler
(040921) at `-Os`, and the folder names list the other options: `-fforce-addr`, `-fno-exceptions`,
`-mno-check-zero-division` (`nodiv`) and `-finline-limit=N` (`inlineN`); each folder's `build.flags` is complete. The
record types are placeholders that carry the address of a function using them. `ee-string-range/` holds one constructor
of `std::string`.

The EE locale implementation uses the malloc allocator for its facet vector. Its copy constructors use the historical
iterator trait for the normal iterator in namespace `std`. Both named-locale constructor variants resolve all 144
relocation fields, including their facet vtables.
[GCC locale constructors](https://github.com/gcc-mirror/gcc/blob/1bc59af5/libstdc%2B%2B-v3/src/localename.cc)
