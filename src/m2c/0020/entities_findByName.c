typedef struct Entry Entry;
typedef struct Table Table;
typedef struct Key Key;

extern Table *D_00647A5C;
extern Entry *EntityTable_find(Table *, const Key *);

/* Second function that looks for an object by name, or gives 0; mostly used for names from the settings, such as a
 * watched trigger. */
Entry *entities_findByName(const Key *key)
{
    return EntityTable_find(D_00647A5C, key);
}
