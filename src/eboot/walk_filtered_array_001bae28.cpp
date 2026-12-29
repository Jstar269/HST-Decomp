/* HSTMATCH module=EBOOT.BIN start=0x001bae28 end=0x001baecc symbol=FUN_001bae28 lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Codex, gpt-6.3-astra): typed walk, and by an AI agent (Claude Code, claude-opus-5-6): iterators compared by reference, no copy constructor; exact match verified; names and types await human review. */

struct It {
  int *p;
  It(int *x) : p(x) {}
  It& operator++() { ++p; return *this; }
  int operator*() const { return *p; }
};
inline bool operator==(const It &a, const It &b) { return a.p == b.p; }
inline bool operator!=(const It &a, const It &b) { return !(a == b); }

struct View {
  char pad[4];
  int *data;
  int count;
  char pad_c[0x8];
  unsigned char flags1[4]; /* 0x14 */
  unsigned char flags2[4]; /* 0x18 */

  It begin() const { return It(data); }
  It end() const { return It(data + count); }
};

extern "C" void FUN_00205dbc(int, int);

extern "C" void FUN_001bae28(View *self) {
  It first = self->begin();
  int i = 0;
  for (; first != self->end(); ++first, ++i) {
    if (self->flags1[i] != 0) {
      if (self->flags2[i] == 0) {
        FUN_00205dbc(*first, 0);
      }
    }
  }
}
