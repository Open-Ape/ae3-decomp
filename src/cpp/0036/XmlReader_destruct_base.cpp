// XmlReader_destruct_base: destructor of XmlParser (vtable at 0x006B40C0): frees its expat parser.
extern "C" void XML_ParserFree(void *parser);

struct XmlParser {
    void *m_parser;
    virtual void key();
    virtual ~XmlParser();
};
XmlParser::~XmlParser()
{
    if (m_parser)
        XML_ParserFree(m_parser);
}
extern "C" void XmlReader_destruct_base(XmlParser *) __attribute__((alias("_ZN9XmlParserD2Ev")));
