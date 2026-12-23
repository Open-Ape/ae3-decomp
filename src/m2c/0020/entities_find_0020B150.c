typedef struct Entry Entry;
typedef struct Table Table;
typedef struct Key Key;

extern Table *D_00647A5C;
extern Entry *EntityTable_find(Table *, const Key *);

Entry *entities_find_0020B150(const Key *key)
{
    return EntityTable_find(D_00647A5C, key);
}
