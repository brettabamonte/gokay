#ifndef _STABLE_H
#define _STABLE_H 1

typedef struct Lexeme {
    unsigned char *start;
    int           len;
} Lexeme;

typedef struct SymbolTableEntry {
    Lexeme lexeme;
} SymbolTableEntry;

typedef struct SymbolTable {
    SymbolTableEntry    *items;
    int                 cnt;
    int                 size;
} SymbolTable;


void                symbol_table_init(SymbolTable *symbol_table);
void                symbol_table_add(SymbolTable *symbol_table, SymbolTableEntry entry);
SymbolTableEntry    *symbol_table_get_idx(SymbolTable *symbol_table, int idx);

#endif
