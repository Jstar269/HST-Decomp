/* HSTMATCH module=hstp_trans_main.prx start=0x0014e86c end=0x0014e8ac symbol=FUN_0014e86c lang=c++ */
/* Clone of src/eboot/store_virtual_result_001430c4.cpp (hstclone.py tag u1r1s), corrected by an AI agent (Codex, gpt-6.3-astra): stored the virtual call result in the owner byte at 0xd1d; exact match verified; names and types await human review. */
struct Receiver_1430c4 {
  virtual int f0();
  virtual int f1();
  virtual unsigned char Read(int,int,int,int,int,int);
};
struct Owner_1430c4 {
  char pad00[12];
  Receiver_1430c4 *receiver;
  char pad10[0xd1d - 0x10];
  unsigned char result;
};
extern "C" void FUN_0014e86c(Owner_1430c4 *self,int a,int b,int c) {
  unsigned char r = self->receiver->Read(a,b,c,b,0,0);
  self->result = r;
}
