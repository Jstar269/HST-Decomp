/* HSTMATCH module=EBOOT.BIN start=0x000651b8 end=0x000652e8 symbol=FUN_000651b8 lang=c++ */
/* Reconstruction by an AI agent: port of csv_reader_read_indexed_00066260.cpp from the other module, addresses and asserts taken from the disassembly; exact match verified; names and types await human review. */

#pragma opt_strength_reduction off
struct Cell { virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual const char *Text(); };
struct Row {
  Cell **data;
  int size;
  int cap;
};
struct Key {
  const char *key;
  int data;
};
struct Res {
  void *node;
  bool inserted;
};
struct Map {
  int f[4];
};
struct CsvReader;
extern "C" {
int FUN_00064bf4(CsvReader *self, void *src, int a, void *b);

void FUN_00066280(Res *r, Map *m, const Key &v);
}

struct CsvReader {
  void *vptr;
  Row *rows;
  int numRow;
  int capRow;
  Map rowIndex;
  Map columnIndex;

  int GetNumRow() { return numRow; }
  int GetNumColumn(int row) const
  {
    return rows[row].size;
  }
};

extern "C" int FUN_000651b8(CsvReader *self, void *src, int rowIndex, int columnIndex, void *opt)
{
  if (!FUN_00064bf4(self, src, 0, opt)) {
    return 0;
  }
  if (rowIndex) {
    for (int i = 0; i < self->GetNumRow(); i++) {
      Res r;
      Key k;
      k.key = self->rows[i].data[0]->Text();
      k.data = i;
      FUN_00066280(&r, &self->rowIndex, k);
    }
  }
  if (columnIndex) {
    for (int i = 0; i < self->GetNumColumn(0); i++) {
      Res r;
      Key k;
      k.key = self->rows[0].data[i]->Text();
      k.data = i;
      FUN_00066280(&r, &self->columnIndex, k);
    }
  }
  return 1;
}
