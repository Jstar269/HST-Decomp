/* HSTMATCH module=hstp_trans_main.prx start=0x00243e54 end=0x0024403c symbol=FUN_00243e54 lang=c++ */
/* Clone of src/eboot/singleton_ctor_challenge_00233d54.cpp (hstclone.py tag clean-twin-20261227): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly (structure taken from singleton_ctor_002313c8.cpp); exact match verified (new-expressions written out: the allocation is tested inside the condition 'DAT == 0 && (lobby = operator new(20)) != 0', each of the first two owned objects is 'if (obj != 0) lobby->x = Init(obj); else lobby->x = obj;', and the table loop's menu pointer is declared after the counter); names and types await human review. */
#include "hst/challenge_lobby.h"
#include "hst/challenge_menu.h"
#include "hst/vtable_obj.h"

extern "C" {
extern char DAT_003b2b28[];
extern VtableObj *DAT_003f3998;
extern ChallengeLobby *DAT_003f3994;
extern int DAT_003f3458;
extern char DAT_003b7ebc[];
extern char DAT_0039c73c[];
extern char DAT_0039c758[];
extern char DAT_0039c6e8[];
extern char DAT_0039c774[];

extern void FUN_0001ec44(void *);
extern void *FUN_00000bcc(unsigned);
extern void FUN_0001c684(void *, int, char *);
extern void FUN_0001c73c(void *);
extern void FUN_0001c5f4(void *, char *);
extern void *FUN_0024177c(void *);
extern void *FUN_0022f648(void *);
extern void *FUN_00230474(void *);
extern int FUN_000143b0(char *, char *, ...);
extern void *FUN_000518d4(void *);
extern void FUN_00051ad8(void *, char *, int);
extern void FUN_00051d38(void *, float);
extern void FUN_002bf5d0(int, int);
extern void FUN_002bf730(int);
extern void FUN_0024312c(ChallengeLobby *, int);
extern void FUN_00242fc4(ChallengeLobby *);
}

/* Constructor of the object that owns the challenge lobby: registers itself, and when no lobby exists yet builds one
   (menu, two helpers and ten named widgets on the menu) and enters its initial state. */
extern "C" VtableObj *FUN_00243e54(VtableObj *self)
{
    char name[256];
    FUN_0001ec44(self);
    self->vtable = DAT_003b2b28;
    DAT_003f3998 = self;
    ChallengeLobby *lobby;
    if (DAT_003f3994 == 0 && (lobby = (ChallengeLobby *)::operator new(sizeof(ChallengeLobby))) != 0) {
        lobby->menu = 0;
        lobby->unk4 = 0;
        DAT_003f3994 = lobby;
        lobby->unk10 = 0;
        lobby->unk11 = 0;
        lobby->unk12 = 0;
        FUN_0001c684(DAT_003b7ebc, 1, DAT_0039c73c);
        void *obj = ::operator new(sizeof(ChallengeMenu));
        if (obj != 0)
            lobby->menu = (LobbyMenu *)FUN_0024177c(obj);
        else
            lobby->menu = (LobbyMenu *)obj;
        obj = ::operator new(0x78);
        if (obj != 0)
            lobby->unk4 = (LobbyHelper4 *)FUN_0022f648(obj);
        else
            lobby->unk4 = (LobbyHelper4 *)obj;
        obj = ::operator new(0xa0);
        if (obj != 0)
            obj = FUN_00230474(obj);
        lobby->unk8 = (LobbyHelper8 *)obj;
        FUN_0001c73c(DAT_003b7ebc);
        FUN_0001c5f4(DAT_003b7ebc, DAT_0039c758);
        int i;
        ChallengeMenu *menu;
        menu = (ChallengeMenu *)lobby->menu;
        i = 0;
        do {
            FUN_000143b0(name, DAT_0039c6e8, i + 1);
            void *widget = ::operator new(0x48);
            if (widget != 0)
                widget = FUN_000518d4(widget);
            menu->extras[i] = widget;
            FUN_00051ad8(widget, name, 0);
            FUN_00051d38(menu->extras[i], 1100.0f);
            i++;
        } while (i < CHALLENGE_EXTRAS);
        FUN_0001c73c(DAT_003b7ebc);
        FUN_0001c684(DAT_003b7ebc, 1, DAT_0039c774);
        FUN_002bf5d0(DAT_003f3458, 0);
        FUN_002bf730(1);
        FUN_0001c73c(DAT_003b7ebc);
        FUN_0024312c(lobby, LOBBY_STATE_INITIAL);
    }
    FUN_00242fc4(DAT_003f3994);
    return self;
}
