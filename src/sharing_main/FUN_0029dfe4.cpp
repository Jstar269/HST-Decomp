/* HSTMATCH module=hstp_trans_main.prx start=0x0029dfe4 end=0x0029e028 symbol=FUN_0029dfe4 */
/* Clone of src/eboot/FUN_0028c760.cpp (hstclone.py tag u4r3s): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent (tool not recorded; early session work from before provenance notes were recorded; it may have started from Ghidra pseudocode); exact match verified; names and types await human review. */
struct Arg1 { int v; };
extern "C" void FUN_0029eaf0(void *a, Arg1 b);
extern "C" void FUN_0029e84c(void *a, int b, void *c);
extern "C" void FUN_0029dfe4(void *a, void *b) { Arg1 x; x.v = 1; FUN_0029eaf0(a, x); FUN_0029e84c(a, 1, b); }
