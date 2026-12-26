/* HSTMATCH module=EBOOT.BIN start=0x000a3018 end=0x000a3054 symbol=FUN_000a3018 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane lib, Claude Opus 5.6); exact match verified; names and types await human review. */

/* Whether the player's stroke turns the direction of the running step. Not for stroke strength 1 or 11,
   and not while the player's move is 0 or 1. The only caller is the player's movement at 0x000a1a78. */
extern "C" bool FUN_000a3018(int strength, int move)
{
    if (strength != 1 && strength != 11 && move != 0 && move != 1)
        return true;
    return false;
}
