/* HSTMATCH module=EBOOT.BIN start=0x000657e4 end=0x00065888 symbol=FUN_000657e4 lang=c++ */
/* Reconstruction by an AI agent: port of csv_reader_get_by_row_key_00066bb0.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */
struct Cell {
  virtual int GetValue2(); /* slot 2 */
  virtual const char *GetString();
  virtual float GetFloat();
};
struct Row {
  Cell **data;
  int size;
  int cap;
};
struct MapNode {
  MapNode *left;
  MapNode *right;
  unsigned parent;
  const char *key;
  int data;
};
struct MapIt {
  MapNode *node;
  MapIt() {}
};
struct Map;
extern "C" void FUN_00065c60(MapIt *r, Map *m, const char *const &key);
struct MapHeader {
  MapNode *root;
  MapNode *left;
  MapNode *right;
};
struct Map {
  int size;
  MapHeader header;
  MapNode *end() { return (MapNode *)&header; }
  MapIt find(const char *const &key)
  {
    MapIt it;
    FUN_00065c60(&it, this, key);
    return it;
  }
};

struct CsvReader {
  void *vptr;
  Row *rows;
  int numRow;
  int capRow;
  Map rowIndex;
  Map columnIndex;

  int GetNumRow() { return numRow; }
  int GetNumColumn(int row)
  {
    Row *r = rows + row;
    return r->size;
  }
  Cell *GetCell(int row, int column)
  {
    return rows[row].data[column];
  }
  int FindRow(const char *key)
  {
    MapIt it = rowIndex.find(key);
    return it.node != rowIndex.end() ? it.node->data : -1;
  }
};

extern "C" float FUN_000657e4(CsvReader *self, const char *rowKey, int column)
{
  int row = self->FindRow(rowKey);
  if (row >= 0 && column >= 0) {
    return self->GetCell(row, column)->GetFloat();
  }
  return 0.0f;
}
