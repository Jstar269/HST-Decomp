/* HSTMATCH module=hstp_trans_main.prx start=0x000f16dc end=0x000f17f4 symbol=__dt__12FootprintMgrFv lang=c++ */
/* Clone of src/eboot/dtor_slots_000ec0ec.cpp (hstclone.py tag c071107): addresses substituted; corrected by an AI agent (Claude Code, claude-opus-5-6): the destructor of FootprintMgr as C++; the members and the base class destroy themselves; exact match verified; names and types await human review. */
#define HST_SHARING_MAIN
#pragma opt_strength_reduction off
#include "hst/footprint_mgr.h"

extern "C" {
extern const char DAT_003b09f4[];   /* virtual functions of the class */
void FUN_000f1c54(FootprintMgr *);  /* deletes the sprites */
}

/* Deletes the sprites and the vertices of the prints, then empties the records. */
FootprintMgr::~FootprintMgr()
{
    vtable = DAT_003b09f4;
    FUN_000f1c54(this);
    for (int i = 0; i < FOOT_PRINTS; i++) {
        if (prints[i].batch != 0) {
            delete prints[i].batch;
            prints[i].batch = 0;
        }
    }
    records.clear();
}
