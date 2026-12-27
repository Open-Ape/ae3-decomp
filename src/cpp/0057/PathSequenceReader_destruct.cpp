// PathSequenceReader_destruct: destructor of PathSequenceReader (vtable at 0x006B1550), derived from XmlParser: destroys three
// std::vector members (GCC 3.2 libstdc++ shape; placeholder names), last member first.
// vector_destroyPointers_PathSequenceSound / vector_destroyPointers_PathSequenceEffect / vector_destroyPointers_PathSequenceSpan = _Destroy(first, last, ...),
// vector_free_PathSequenceSound / vector_free_PathSequenceEffect / vector_free_PathSequenceSpan = deallocate(p, n).
// The inlined ~vector bodies are spelled out: through the library's member destructors the inlined
// vector `this` pointers would stay in saved registers.
typedef unsigned int size_t;
struct E0 { char d[48]; };
struct E1 { char d[80]; };
struct E2 { char d[48]; };
extern "C" {
void vector_destroyPointers_PathSequenceSpan(E0 *a, E0 *b, int c) throw();
void vector_free_PathSequenceSpan(E0 *p, size_t n) throw();
void vector_destroyPointers_PathSequenceEffect(E1 *a, E1 *b, int c) throw();
void vector_free_PathSequenceEffect(E1 *p, size_t n) throw();
void vector_destroyPointers_PathSequenceSound(E2 *a, E2 *b, int c) throw();
void vector_free_PathSequenceSound(E2 *p, size_t n) throw();
}

struct V0 { E0 *_M_start; E0 *_M_finish; E0 *_M_end_of_storage; };
struct V1 { E1 *_M_start; E1 *_M_finish; E1 *_M_end_of_storage; };
struct V2 { E2 *_M_start; E2 *_M_finish; E2 *_M_end_of_storage; };

struct XmlParser {
    void *m_parser;
    virtual void key();
    virtual ~XmlParser();
};

struct PathSequenceReader : XmlParser {
    char pad[0x30 - 8];
    V0 a;
    V1 b;
    V2 c;
    virtual void key2();
    virtual ~PathSequenceReader();
};
PathSequenceReader::~PathSequenceReader()
{
    vector_destroyPointers_PathSequenceSound(c._M_start, c._M_finish, 0);
    vector_free_PathSequenceSound(c._M_start, c._M_end_of_storage - c._M_start);
    vector_destroyPointers_PathSequenceEffect(b._M_start, b._M_finish, 0);
    vector_free_PathSequenceEffect(b._M_start, b._M_end_of_storage - b._M_start);
    vector_destroyPointers_PathSequenceSpan(a._M_start, a._M_finish, 0);
    vector_free_PathSequenceSpan(a._M_start, a._M_end_of_storage - a._M_start);
}
extern "C" void PathSequenceReader_destruct(PathSequenceReader *) __attribute__((alias("_ZN18PathSequenceReaderD2Ev")));
