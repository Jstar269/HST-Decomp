/* HSTMATCH module=hstp_trans_main.prx start=0x001c8b70 end=0x001c8c14 symbol=FUN_001c8b70 lang=c++ */
/* Clone of src/eboot/walk_filtered_array_001bae28.cpp (hstclone.py tag u2r1s): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): changed together with its exemplar; exact match verified; names and types await human review. */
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

extern "C" void FUN_00214624(int, int);

extern "C" void FUN_001c8b70(View *self) {
  It first = self->begin();
  int i = 0;
  for (; first != self->end(); ++first, ++i) {
    if (self->flags1[i] != 0) {
      if (self->flags2[i] == 0) {
        FUN_00214624(*first, 0);
      }
    }
  }
}
