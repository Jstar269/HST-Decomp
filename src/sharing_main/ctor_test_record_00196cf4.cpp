/* HSTMATCH module=hstp_trans_main.prx start=0x00196cf4 end=0x00196dd8 symbol=__ct__12LobbyMessageFv lang=c++ */
/* Reconstruction by an AI agent from the disassembly; corrected by an AI agent (Claude Code, claude-opus-5-6): written as a real constructor with typed members and a plain loop; exact match verified; names and types await human review. */
#include "hst/layout_pane.h"
#include "hst/phase_screen.h"
/* The message window of the lobby as a class; C sources see it as PhaseScreen (hst/phase_screen.h). */
struct LobbyMessage : B_00102e38 {
    LobbyMessage();
    virtual ~LobbyMessage();

    int phase;                          /* 0x54 */
    int frame;                          /* 0x58 */
    int unk5c;
    int unk60;
    int unk64;
    u32 input;                          /* 0x68 */
    u8 unk6c;
    u8 unk6d;
    u8 unk6e;
    u8 unk6f;
    u8 confirm;                         /* 0x70 */
    u8 unk71;
    void *unk74;
    TextBox *boxes[PHASE_BOX_COUNT];    /* 0x78 */
    u32 unk84[5];
    u32 buffer_mode;                    /* 0x98 */
    char buffers[PHASE_BOX_COUNT][PHASE_BUFFER_SIZE];   /* 0x9c */
};

extern "C" {
extern u32 DAT_00388174;         /* buffer mode a new screen starts with */
extern char DAT_00388178[];      /* text put into every buffer */
extern char DAT_0038817c[];      /* text of the first box */
void FUN_00196e34(LobbyMessage *);
void FUN_00197158(LobbyMessage *, int phase);
int FUN_000143b0(char *, const char *, ...);   /* sprintf */
void FUN_0019709c(LobbyMessage *, void *buffer);
void FUN_001970ac(LobbyMessage *, u32 buffer_mode, int reset);
}
/* Loads the layout of the window, clears its state and fills the text buffers. */
LobbyMessage::LobbyMessage()
{
    FUN_00196e34(this);
    FUN_00197158(this, 4);
    frame = 0;
    unk5c = 0;
    unk60 = 0;
    unk64 = 0;
    input = 0;
    buffer_mode = DAT_00388174;
    unk6c = 0;
    unk6d = 1;
    unk6e = 1;
    unk6f = 1;
    confirm = 0;
    unk71 = 0;
    for (int i = 0; i < PHASE_BOX_COUNT; i++)
        FUN_000143b0(buffers[i], DAT_00388178);
    FUN_0019709c(this, DAT_0038817c);
    FUN_001970ac(this, DAT_00388174, 0);
}
