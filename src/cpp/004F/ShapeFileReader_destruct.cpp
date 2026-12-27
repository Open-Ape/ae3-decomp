// ShapeFileReader_destruct: destructor of the class whose vtable is at 0x006AEB58
struct XmlParser { virtual void key(); virtual ~XmlParser(); };
struct ShapeFileReader : XmlParser { virtual void key(); virtual ~ShapeFileReader(); };
ShapeFileReader::~ShapeFileReader() {}
