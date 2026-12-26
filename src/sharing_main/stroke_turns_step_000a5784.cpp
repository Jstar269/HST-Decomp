/* HSTMATCH module=hstp_trans_main.prx start=0x000a5784 end=0x000a57c0 symbol=FUN_000a5784 lang=c++ */
/* Reconstruction by an AI agent: port of stroke_turns_step_000a3018.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */

/* Whether the player's stroke turns the direction of the running step. Not for stroke strength 1 or 11,
   and not while the player's move is 0 or 1. The only caller is the player's movement at 0x000a1a78. */
extern "C" bool FUN_000a5784(int strength, int move)
{
    if (strength != 1 && strength != 11 && move != 0 && move != 1)
        return true;
    return false;
}
