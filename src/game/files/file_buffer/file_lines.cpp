/*
 * FileLines: the lines of a text file, the second half of the original file file_buffer. Nothing in the game uses it.
 *
 * The folder has a build.flags of its own: the paths of the standard library, and -finline-limit=400, without which the compiler
 * decides differently what of the library it puts inline.
 */
#include <bits/c++config.h>
#define __USE_MALLOC 1          /* the vector takes its memory from malloc */
#include <string>
#include <vector>
#include "game/files/file_buffer.h"

/* matching device: the executable has this function from another source. */
extern template void std::vector<std::string>::_M_insert_aux(std::vector<std::string>::iterator, const std::string &);

struct FileLinesData : std::vector<std::string> {
    FileBuffer *file;       /* 0xC: stays in memory although the lines are copies */
};

/* A line ends with a carriage return or a line feed; so a file with both gets an extra empty line behind each line. */
FileLines::FileLines(const char *path)
{
    lines = new FileLinesData;
    lines->file = new FileBuffer(path, FileBuffer_getDefaultAllocator());

    const u8 *text = (const u8 *)lines->file->data;
    int size = lines->file->size;
    std::string line;
    line.clear();
    for (int i = 0; i < size; i++, text++) {
        if (*text == '\r' || *text == '\n') {
            lines->push_back(line);
            line.clear();
        } else {
            line.push_back(*text);
        }
    }
    if (!line.empty())
        lines->push_back(line);
}

FileLines::~FileLines()
{
    delete lines->file;
    delete lines;
}

s32 FileLines::getCount()
{
    return lines->size();
}

const char *FileLines::getLine(u32 index)
{
    return lines->at(index).c_str();
}
