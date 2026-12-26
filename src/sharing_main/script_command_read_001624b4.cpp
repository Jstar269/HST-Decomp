/* HSTMATCH module=hstp_trans_main.prx start=0x001624b4 end=0x0016465c symbol=FUN_001624b4 lang=c++ rodata=0x002d1f14 */
/* Reconstruction by an AI agent: port of script_command_read_00155fac.cpp from the other module, addresses taken from the disassembly; exact match verified; names and types await human review. */
/* Reads the next command of an event script: its number (the top bit asks the script to wait for it), then the
   command object takes its own arguments from the stream. */
#pragma exceptions off

extern "C" {
void FUN_0015bb68(const char *format, const char *text, const char *file, int line);
extern const char DAT_0038408c[];   /* "assertion \"%s\" failed: file \"%s\", line %d\n" */
extern const char DAT_003840b8[];   /* "0 <= m_Index && m_Index < MS_STRINGS_BUF_MAX" */
extern const char DAT_003840e8[];   /* "lobby_script.cpp" */
extern const char DAT_00384134[];   /* "pCommand != 0" */
}

#define HST_SHARING_MAIN
#define ASSERT(cond, text, line)                                       \
    do {                                                               \
        if (!(cond)) {                                                 \
            FUN_0015bb68(DAT_0038408c, text, DAT_003840e8, line);      \
            for (;;)                                                   \
                ;                                                      \
        }                                                              \
    } while (0)

#include "hst/script_commands.h"

enum { COMMAND_WAIT_BIT = 15, COMMAND_MASK = 0x7fff };

struct ScriptReader;

extern "C" ScriptCommand *FUN_001624b4(ScriptReader *self, StreamCursor *s)
{
    int code = (unsigned short)ReadU16(s);
    bool wait = ((code >> COMMAND_WAIT_BIT) & 1) != 0;
    ScriptCommand *pCommand = 0;
    switch (code & COMMAND_MASK) {
    case 0: pCommand = new CmdNop; break;
    case 1: pCommand = new CmdComment(s); break;
    case 2: pCommand = new CmdWait(s); break;
    case 3: pCommand = new CmdCall(s); break;
    case 4: pCommand = new CmdSetFlag(s); break;
    case 6: pCommand = new CmdEnd(s); break;
    case 7: pCommand = new CmdIf(s); break;
    case 8: pCommand = new CmdElse(s); break;
    case 9: pCommand = new CmdWhile(s); break;
    case 12: pCommand = new CmdCopyReg(s); break;
    case 13: pCommand = new CmdAddFlag(s); break;
    case 16: pCommand = new CmdBlackIn(s); break;
    case 17: pCommand = new CmdBlackOut(s); break;
    case 18: pCommand = new CmdWhiteIn(s); break;
    case 19: pCommand = new CmdWhiteOut(s); break;
    case 20: pCommand = new CmdCmd20(s); break;
    case 21: pCommand = new CmdCmd21(s); break;
    case 22: pCommand = new CmdSetPos(s); break;
    case 23: pCommand = new CmdTextNo(s); break;
    case 24: pCommand = new CmdTextOut(s); break;
    case 25: pCommand = new CmdTextOutSelect(s); break;
    case 26: pCommand = new CmdIsExistText(s); break;
    case 27: pCommand = new CmdTextQuest(s); break;
    case 28: pCommand = new CmdEventText(s); break;
    case 29: pCommand = new CmdMatchQuest(s); break;
    case 30: pCommand = new CmdMatch(s); break;
    case 31: pCommand = new CmdMatchRecord(s); break;
    case 32: pCommand = new CmdEnableInput(s); break;
    case 33: pCommand = new CmdDisableInput(s); break;
    case 34: pCommand = new CmdGetItem(s); break;
    case 35: pCommand = new CmdGetPc(s); break;
    case 36: pCommand = new CmdAction(s); break;
    case 37: pCommand = new CmdCheckTalkProc(s); break;
    case 38: pCommand = new CmdCheckMatchProc(s); break;
    case 39: pCommand = new CmdSetMyLevel(s); break;
    case 40: pCommand = new CmdRequestEvent(s); break;
    case 41: pCommand = new CmdSetVisible(s); break;
    case 42: pCommand = new CmdGetEquipItem(s); break;
    case 43: pCommand = new CmdGetEventItem(s); break;
    case 44: pCommand = new CmdReleaseEventItem(s); break;
    case 45: pCommand = new CmdIsEquipItem(s); break;
    case 46: pCommand = new CmdAreaInside(s); break;
    case 47: pCommand = new CmdMoveRoute(s); break;
    case 48: pCommand = new CmdMoveOffset(s); break;
    case 49: pCommand = new CmdChangeCamera(s); break;
    case 50: pCommand = new CmdSePlay(s); break;
    case 51: pCommand = new CmdSeStop(s); break;
    case 52: pCommand = new CmdActionObj(s); break;
    case 53: pCommand = new CmdGetMode(s); break;
    case 54: pCommand = new CmdSetActiveArea(s); break;
    case 55: pCommand = new CmdIsMyBoss(s); break;
    case 56: pCommand = new CmdGetDifficulty(s); break;
    case 57: pCommand = new CmdLook(s); break;
    case 58: pCommand = new CmdCompleteStage(s); break;
    case 59: pCommand = new CmdStageUnlock(s); break;
    case 60: pCommand = new CmdGotoRoom(s); break;
    case 61: pCommand = new CmdIconPopUp(s); break;
    case 62: pCommand = new CmdEventTextNpcIndex(s); break;
    case 64: pCommand = new CmdEventMatchQuest(s); break;
    case 65: pCommand = new CmdEventMatch(s); break;
    case 66: pCommand = new CmdMovePos(s); break;
    case 67: pCommand = new CmdSetTalkDist(s); break;
    case 68: pCommand = new CmdSetWaitMotion(s); break;
    case 69: pCommand = new CmdTargetCamera(s); break;
    case 70: pCommand = new CmdLoadKomono(s); break;
    case 71: pCommand = new CmdGetPcNumber(s); break;
    case 72: pCommand = new CmdGetRoomNo(s); break;
    case 73: pCommand = new CmdBgmVolume(s); break;
    case 74: pCommand = new CmdLinkKomono(s); break;
    case 75: pCommand = new CmdActionKomono(s); break;
    case 76: pCommand = new CmdJinglePlay(s); break;
    case 77: pCommand = new CmdShopItem(s); break;
    case 78: pCommand = new CmdCameraShake(s); break;
    case 79: pCommand = new CmdEffect(s); break;
    case 80: pCommand = new CmdSetEnablePatrol(s); break;
    case 81: pCommand = new CmdGroundTexAnim(s); break;
    case 82: pCommand = new CmdSetFacial(s); break;
    case 83: pCommand = new CmdMoveCamera(s); break;
    case 84: pCommand = new CmdPatrolReset(s); break;
    case 85: pCommand = new CmdObjTexAnim(s); break;
    case 86: pCommand = new CmdSeVolume(s); break;
    case 87: pCommand = new CmdSePitch(s); break;
    case 88: pCommand = new CmdGetLastCourt(s); break;
    case 89: pCommand = new CmdGetLastJudge(s); break;
    case 90: pCommand = new CmdGetPocket(s); break;
    case 91: pCommand = new CmdGetRandom(s); break;
    case 92: pCommand = new CmdReturnMenu(s); break;
    case 93: pCommand = new CmdCmd93(s); break;
    case 94: pCommand = new CmdSelectPcQuest(s); break;
    case 95: pCommand = new CmdDeleteNpc(s); break;
    case 96: pCommand = new CmdSetGameOverMatch(s); break;
    case 97: pCommand = new CmdReloadSelectPc(s); break;
    case 98: pCommand = new CmdAppealText(s); break;
    case 99: pCommand = new CmdBgmStart(s); break;
    case 100: pCommand = new CmdBgmStop(s); break;
    case 101: pCommand = new CmdEnvSeStart(s); break;
    case 102: pCommand = new CmdEnvSeStop(s); break;
    case 103: pCommand = new CmdUnlinkKomono(s); break;
    case 104: pCommand = new CmdNumToSecText(s); break;
    }
    ASSERT(pCommand != 0, DAT_00384134, 3301);
    pCommand->wait = wait;
    return pCommand;
}
