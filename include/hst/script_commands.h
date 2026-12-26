/* The commands of the event script, each read from the script's byte stream (0x00155fac makes them). The class names are
   the ones the commands print in their trace lines; Cmd20, Cmd21 and Cmd93 print none. C++ only. */
#ifndef HST_SCRIPT_COMMANDS_H
#define HST_SCRIPT_COMMANDS_H

#include "hst/script_node.h"
#include "hst/stream_cursor.h"

/* The sources of hstp_trans_main.prx define HST_SHARING_MAIN: the same functions have other addresses there. */
#ifdef HST_SHARING_MAIN
#define ReadU16 FUN_0015b050
#define ReadS16 FUN_00166458
#define ReadU8 FUN_0016646c
#define ReadS8 FUN_0015b000
#define ReadInt FUN_0015b03c
#define ReadFloat FUN_0015b014
#else
#define ReadU16 FUN_0014f050
#define ReadS16 FUN_00159ee0
#define ReadU8 FUN_00159ef4
#define ReadS8 FUN_0014f000
#define ReadInt FUN_0014f03c
#define ReadFloat FUN_0014f014
#endif

/* The release build has no asserts; the debug sources define ASSERT in front of this header. */
#ifndef ASSERT
#define ASSERT(cond, text, line) ((void)0)
#endif

enum { MS_STRINGS_BUF_MAX = 4 };

extern "C" {
unsigned ReadU16(StreamCursor *);
int ReadS16(StreamCursor *);
unsigned ReadU8(StreamCursor *);
int ReadS8(StreamCursor *);
int ReadInt(StreamCursor *);
float ReadFloat(StreamCursor *);
char *strncpy(char *, const char *, unsigned);
void *memset(void *, int, unsigned);
}

struct ScriptCommand {
    ScriptCommand() : wait(0) {}
    virtual ~ScriptCommand();
    virtual int Run(ScriptRunCtx *ctx) = 0;
    unsigned char wait;         /* 0x04 the script waits for the command */
};

/* Takes a text of `length` bytes out of the stream. */
static inline void ReadText(char *&text, StreamCursor *s, int length)
{
    text = new char[length + 1];
    strncpy(text, (const char *)s->pos, length);
    text[length] = 0;
    s->pos += length;
}

struct CmdNop : ScriptCommand {
    CmdNop() {}
    virtual ~CmdNop();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdComment : ScriptCommand {
    char args[4];
    CmdComment(StreamCursor *s);
    virtual ~CmdComment();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdWait : ScriptCommand {
    char args[4];
    CmdWait(StreamCursor *s);
    virtual ~CmdWait();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCall : ScriptCommand {
    char args[40];
    CmdCall(StreamCursor *s);
    virtual ~CmdCall();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetFlag : ScriptCommand {
    char args[12];
    CmdSetFlag(StreamCursor *s);
    virtual ~CmdSetFlag();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEnd : ScriptCommand {
    CmdEnd(StreamCursor *s);
    virtual ~CmdEnd();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdIf : ScriptCommand {
    char args[12];
    CmdIf(StreamCursor *s);
    virtual ~CmdIf();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdElse : ScriptCommand {
    CmdElse(StreamCursor *s);
    virtual ~CmdElse();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdWhile : CmdIf {
    CmdWhile(StreamCursor *s) : CmdIf(s) {}
    virtual ~CmdWhile();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCopyReg : ScriptCommand {
    char args[8];
    CmdCopyReg(StreamCursor *s);
    virtual ~CmdCopyReg();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdAddFlag : CmdSetFlag {
    CmdAddFlag(StreamCursor *s) : CmdSetFlag(s) {}
    virtual ~CmdAddFlag();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdBlackIn : ScriptCommand {
    int frames;                 /* 0x08 */
    CmdBlackIn(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
    }
    virtual ~CmdBlackIn();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdBlackOut : ScriptCommand {
    int frames;                 /* 0x08 */
    CmdBlackOut(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
    }
    virtual ~CmdBlackOut();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdWhiteIn : ScriptCommand {
    int frames;                 /* 0x08 */
    CmdWhiteIn(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
    }
    virtual ~CmdWhiteIn();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdWhiteOut : ScriptCommand {
    int frames;                 /* 0x08 */
    CmdWhiteOut(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
    }
    virtual ~CmdWhiteOut();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCmd20 : ScriptCommand {
    int arg0;                   /* 0x08 */
    int arg1;                   /* 0x0c */
    CmdCmd20(StreamCursor *s)
    {
        arg0 = (unsigned char)ReadU8(s);
        arg1 = (unsigned char)ReadU8(s);
    }
    virtual ~CmdCmd20();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCmd21 : ScriptCommand {
    int arg0;                   /* 0x08 */
    int arg1;                   /* 0x0c */
    int arg2;                   /* 0x10 */
    CmdCmd21(StreamCursor *s)
    {
        arg0 = (unsigned short)ReadU16(s);
        arg1 = (unsigned short)ReadU16(s);
        arg2 = (unsigned short)ReadU16(s);
    }
    virtual ~CmdCmd21();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetPos : ScriptCommand {
    int target;                 /* 0x08 */
    int point;                  /* 0x0c */
    CmdSetPos(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        point = ReadInt(s);
        ReadInt(s);
        ReadInt(s);
    }
    virtual ~CmdSetPos();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdTextNo : ScriptCommand {
    int number;                 /* 0x08 */
    int option;                 /* 0x0c */
    CmdTextNo(StreamCursor *s)
    {
        number = (unsigned short)ReadU16(s);
        option = ReadInt(s);
    }
    virtual ~CmdTextNo();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdTextOut : ScriptCommand {
    char *text;                 /* 0x08 */
    CmdTextOut(StreamCursor *s)
    {
        int length = (unsigned short)ReadU16(s);
        ReadText(text, s, length);
    }
    virtual ~CmdTextOut();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdTextOutSelect : ScriptCommand {
    char *text;                 /* 0x08 */
    int option;                 /* 0x0c */
    CmdTextOutSelect(StreamCursor *s)
    {
        int length = (unsigned short)ReadU16(s);
        option = (unsigned short)ReadU16(s);
        ReadText(text, s, length);
    }
    virtual ~CmdTextOutSelect();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdIsExistText : ScriptCommand {
    char *text;                 /* 0x08 */
    int reg;                    /* 0x0c */
    CmdIsExistText(StreamCursor *s)
    {
        int length = (unsigned short)ReadU16(s);
        reg = (unsigned short)ReadU16(s);
        ReadText(text, s, length);
    }
    virtual ~CmdIsExistText();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdTextQuest : ScriptCommand {
    char *text;                 /* 0x08 */
    int reg;                    /* 0x0c */
    CmdTextQuest(StreamCursor *s)
    {
        int length = (unsigned short)ReadU16(s);
        ReadU8(s);
        reg = (unsigned char)ReadU8(s);
        ReadText(text, s, length);
    }
    virtual ~CmdTextQuest();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEventText : ScriptCommand {
    char *text;                 /* 0x08 */
    int event;                  /* 0x0c */
    CmdEventText(StreamCursor *s)
    {
        int length = (unsigned short)ReadU16(s);
        event = (unsigned short)ReadU16(s);
        ReadText(text, s, length);
    }
    virtual ~CmdEventText();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdMatchQuest : ScriptCommand {
    char *quest;                /* 0x08 */
    char *textName;             /* 0x0c */
    int reg;                    /* 0x10 */
    CmdMatchQuest(StreamCursor *s)
    {
        quest = 0;
        textName = 0;
        int length = (unsigned short)ReadU16(s);
        reg = (unsigned short)ReadU16(s);
        quest = new char[length + 1];
        strncpy(quest, (const char *)s->pos, length);
        quest[length] = 0;
        textName = new char[length + 16];
        memset(textName, 0, sizeof(char) * length + 16);
        s->pos += length;
    }
    virtual ~CmdMatchQuest();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdMatch : ScriptCommand {
    CmdMatch(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdMatch();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdMatchRecord : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdMatchRecord(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdMatchRecord();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEnableInput : ScriptCommand {
    CmdEnableInput(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdEnableInput();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdDisableInput : ScriptCommand {
    CmdDisableInput(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdDisableInput();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetItem : ScriptCommand {
    int kind;                   /* 0x08 */
    int item;                   /* 0x0c */
    unsigned char banner;       /* 0x10 */
    CmdGetItem(StreamCursor *s)
    {
        kind = (unsigned short)ReadU16(s);
        item = (unsigned short)ReadU16(s);
        banner = ReadU16(s) != 0;
    }
    virtual ~CmdGetItem();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetPc : ScriptCommand {
    int number;                 /* 0x08 */
    CmdGetPc(StreamCursor *s)
    {
        number = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetPc();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdAction : ScriptCommand {
    char args[20];
    CmdAction(StreamCursor *s);
    virtual ~CmdAction();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCheckTalkProc : ScriptCommand {
    CmdCheckTalkProc(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdCheckTalkProc();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCheckMatchProc : ScriptCommand {
    CmdCheckMatchProc(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdCheckMatchProc();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetMyLevel : ScriptCommand {
    char *level;                /* 0x08 */
    CmdSetMyLevel(StreamCursor *s)
    {
        int length = (unsigned short)ReadU16(s);
        ReadText(level, s, length);
    }
    virtual ~CmdSetMyLevel();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdRequestEvent : ScriptCommand {
    char *event;                /* 0x08 */
    CmdRequestEvent(StreamCursor *s)
    {
        int length = (unsigned short)ReadU16(s);
        ReadText(event, s, length);
    }
    virtual ~CmdRequestEvent();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetVisible : ScriptCommand {
    int target;                 /* 0x08 */
    unsigned char visible;      /* 0x0c */
    CmdSetVisible(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        visible = ReadInt(s) != 0;
    }
    virtual ~CmdSetVisible();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetEquipItem : ScriptCommand {
    int reg;                    /* 0x08 */
    int parts;                  /* 0x0c */
    CmdGetEquipItem(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
        parts = ReadInt(s);
    }
    virtual ~CmdGetEquipItem();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetEventItem : ScriptCommand {
    int item;                   /* 0x08 */
    CmdGetEventItem(StreamCursor *s)
    {
        item = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetEventItem();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdReleaseEventItem : ScriptCommand {
    unsigned char soon;         /* 0x08 */
    CmdReleaseEventItem(StreamCursor *s)
    {
        soon = ReadU16(s) != 0;
    }
    virtual ~CmdReleaseEventItem();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdIsEquipItem : ScriptCommand {
    int reg;                    /* 0x08 */
    int parts;                  /* 0x0c */
    int item;                   /* 0x10 */
    CmdIsEquipItem(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
        parts = (unsigned short)ReadU16(s);
        item = (unsigned short)ReadU16(s);
    }
    virtual ~CmdIsEquipItem();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdAreaInside : ScriptCommand {
    int area;                   /* 0x08 */
    int reg;                    /* 0x0c */
    CmdAreaInside(StreamCursor *s)
    {
        area = (unsigned char)ReadU8(s);
        reg = (unsigned char)ReadU8(s);
    }
    virtual ~CmdAreaInside();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdMoveRoute : ScriptCommand {
    int target;                 /* 0x08 */
    int route;                  /* 0x0c */
    int point;                  /* 0x10 */
    int motion;                 /* 0x14 */
    float speed;                /* 0x18 */
    unsigned char wait;         /* 0x1c */
    unsigned char turn;         /* 0x1d */
    CmdMoveRoute(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        route = (unsigned short)ReadU16(s);
        point = (unsigned short)ReadU16(s);
        speed = ReadFloat(s);
        turn = ReadU16(s) != 0;
        motion = (unsigned short)ReadU16(s);
        wait = (point & 0x8000) != 0;
        point &= 0x7fff;
    }
    virtual ~CmdMoveRoute();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdMoveOffset : ScriptCommand {
    char args[12];
    CmdMoveOffset(StreamCursor *s);
    virtual ~CmdMoveOffset();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdChangeCamera : ScriptCommand {
    int camera;                 /* 0x08 */
    int frames;                 /* 0x0c */
    CmdChangeCamera(StreamCursor *s)
    {
        camera = (unsigned short)ReadU16(s);
        frames = ReadInt(s);
    }
    virtual ~CmdChangeCamera();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSePlay : ScriptCommand {
    int volume;                 /* 0x08 */
    char *sound;                /* 0x0c */
    CmdSePlay(StreamCursor *s)
    {
        volume = (unsigned short)ReadU16(s);
        int length = (unsigned short)ReadU16(s);
        ReadText(sound, s, length);
    }
    virtual ~CmdSePlay();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSeStop : ScriptCommand {
    int frames;                 /* 0x08 */
    char *sound;                /* 0x0c */
    CmdSeStop(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
        int length = (unsigned short)ReadU16(s);
        ReadText(sound, s, length);
    }
    virtual ~CmdSeStop();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdActionObj : ScriptCommand {
    char args[24];
    CmdActionObj(StreamCursor *s);
    virtual ~CmdActionObj();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetMode : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdGetMode(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetMode();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetActiveArea : ScriptCommand {
    int area;                   /* 0x08 */
    unsigned char active;       /* 0x0c */
    CmdSetActiveArea(StreamCursor *s)
    {
        area = (signed char)ReadS8(s);
        active = ReadU8(s) != 0;
    }
    virtual ~CmdSetActiveArea();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdIsMyBoss : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdIsMyBoss(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdIsMyBoss();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetDifficulty : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdGetDifficulty(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetDifficulty();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdLook : ScriptCommand {
    int target;                 /* 0x08 */
    int kind;                   /* 0x0c */
    int object;                 /* 0x10 */
    int frames;                 /* 0x14 */
    unsigned char wait;         /* 0x18 */
    CmdLook(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        kind = (unsigned short)ReadU16(s);
        object = (short)ReadS16(s);
        frames = ReadInt(s);
        wait = (kind & 0x8000) != 0;
        kind &= 0x7fff;
    }
    virtual ~CmdLook();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCompleteStage : ScriptCommand {
    CmdCompleteStage(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdCompleteStage();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdStageUnlock : ScriptCommand {
    int stage;                  /* 0x08 */
    CmdStageUnlock(StreamCursor *s)
    {
        stage = (unsigned short)ReadU16(s);
    }
    virtual ~CmdStageUnlock();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGotoRoom : ScriptCommand {
    int room;                   /* 0x08 */
    int entrance;               /* 0x0c */
    CmdGotoRoom(StreamCursor *s)
    {
        room = (unsigned short)ReadU16(s);
        entrance = ReadInt(s);
    }
    virtual ~CmdGotoRoom();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdIconPopUp : ScriptCommand {
    int target;                 /* 0x08 */
    int icon;                   /* 0x0c */
    int delay;                  /* 0x10 */
    unsigned char silent;       /* 0x14 */
    CmdIconPopUp(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        icon = (unsigned short)ReadU16(s);
        delay = (unsigned short)ReadU16(s);
        silent = (icon & 0x8000) != 0;
        icon &= 0x7fff;
    }
    virtual ~CmdIconPopUp();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEventTextNpcIndex : ScriptCommand {
    int npc;                    /* 0x08 */
    int text;                   /* 0x0c */
    CmdEventTextNpcIndex(StreamCursor *s)
    {
        npc = (short)ReadS16(s);
        text = ReadInt(s);
    }
    virtual ~CmdEventTextNpcIndex();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEventMatchQuest : ScriptCommand {
    int reg;                    /* 0x08 */
    int match;                  /* 0x0c */
    CmdEventMatchQuest(StreamCursor *s)
    {
        match = (unsigned short)ReadU16(s);
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdEventMatchQuest();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEventMatch : ScriptCommand {
    int match;                  /* 0x08 */
    int option;                 /* 0x0c */
    int reg;                    /* 0x10 */
    int npc;                    /* 0x14 */
    CmdEventMatch(StreamCursor *s)
    {
        match = (unsigned short)ReadU16(s);
        option = (unsigned short)ReadU16(s);
        reg = (unsigned short)ReadU16(s);
        npc = (short)ReadS16(s);
        ReadU16(s);
    }
    virtual ~CmdEventMatch();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdMovePos : ScriptCommand {
    int target;                 /* 0x08 */
    int point;                  /* 0x0c */
    int motion;                 /* 0x10 */
    float speed;                /* 0x14 */
    unsigned char wait;         /* 0x18 */
    unsigned char turn;         /* 0x19 */
    unsigned char through;      /* 0x1a */
    CmdMovePos(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        point = (unsigned short)ReadU16(s);
        int flags = (unsigned short)ReadU16(s);
        speed = ReadFloat(s);
        turn = ReadU16(s) != 0;
        motion = (unsigned short)ReadU16(s);
        wait = (flags & 0x8000) != 0;
        through = (flags & 0x4000) != 0;
    }
    virtual ~CmdMovePos();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetTalkDist : ScriptCommand {
    int target;                 /* 0x08 */
    float distance;             /* 0x0c */
    CmdSetTalkDist(StreamCursor *s)
    {
        target = (unsigned short)ReadU16(s);
        distance = ReadFloat(s);
    }
    virtual ~CmdSetTalkDist();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetWaitMotion : ScriptCommand {
    int target;                 /* 0x08 */
    int motion;                 /* 0x0c */
    CmdSetWaitMotion(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        motion = ReadInt(s);
    }
    virtual ~CmdSetWaitMotion();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdTargetCamera : ScriptCommand {
    int point;                  /* 0x08 */
    CmdTargetCamera(StreamCursor *s)
    {
        point = (short)ReadS16(s);
    }
    virtual ~CmdTargetCamera();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdLoadKomono : ScriptCommand {
    int slot;                   /* 0x08 */
    char *komono;               /* 0x0c */
    CmdLoadKomono(StreamCursor *s)
    {
        slot = (unsigned short)ReadU16(s);
        int length = (unsigned short)ReadU16(s);
        ReadText(komono, s, length);
    }
    virtual ~CmdLoadKomono();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetPcNumber : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdGetPcNumber(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetPcNumber();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetRoomNo : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdGetRoomNo(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetRoomNo();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdBgmVolume : ScriptCommand {
    int bgm;                    /* 0x08 */
    float volume;               /* 0x0c */
    int frames;                 /* 0x10 */
    int mode;                   /* 0x14 */
    CmdBgmVolume(StreamCursor *s)
    {
        bgm = (unsigned short)ReadU16(s);
        volume = ReadFloat(s);
        frames = (unsigned short)ReadU16(s);
        mode = (unsigned short)ReadU16(s);
    }
    virtual ~CmdBgmVolume();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdLinkKomono : ScriptCommand {
    int komono;                 /* 0x08 */
    int target;                 /* 0x0c */
    CmdLinkKomono(StreamCursor *s)
    {
        komono = (unsigned short)ReadU16(s);
        target = (short)ReadS16(s);
        ReadU16(s);
    }
    virtual ~CmdLinkKomono();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdActionKomono : ScriptCommand {
    int komono;                 /* 0x08 */
    unsigned char wait;         /* 0x0c */
    CmdActionKomono(StreamCursor *s)
    {
        komono = (unsigned short)ReadU16(s);
        wait = ReadU16(s) != 0;
        ReadU16(s);
    }
    virtual ~CmdActionKomono();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdJinglePlay : ScriptCommand {
    int jingle;                 /* 0x08 */
    int frames;                 /* 0x0c */
    unsigned char wait;         /* 0x10 */
    CmdJinglePlay(StreamCursor *s)
    {
        jingle = (unsigned short)ReadU16(s);
        frames = (unsigned short)ReadU16(s);
        wait = ReadU16(s) != 0;
    }
    virtual ~CmdJinglePlay();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdShopItem : ScriptCommand {
    int shop;                   /* 0x08 */
    int item;                   /* 0x0c */
    CmdShopItem(StreamCursor *s)
    {
        shop = (unsigned short)ReadU16(s);
        item = ReadInt(s);
    }
    virtual ~CmdShopItem();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCameraShake : ScriptCommand {
    float power;                /* 0x08 */
    int frames;                 /* 0x0c */
    int mode;                   /* 0x10 */
    CmdCameraShake(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
        power = ReadFloat(s);
        mode = (unsigned short)ReadU16(s);
        ReadU16(s);
    }
    virtual ~CmdCameraShake();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEffect : ScriptCommand {
    int type;                   /* 0x08 */
    int index;                  /* 0x0c */
    int effect;                 /* 0x10 */
    float scale;                /* 0x14 */
    int delay;                  /* 0x18 */
    char *joint;                /* 0x1c */
    CmdEffect(StreamCursor *s)
    {
        type = (unsigned short)ReadU16(s);
        index = (short)ReadS16(s);
        effect = (unsigned short)ReadU16(s);
        scale = ReadFloat(s);
        delay = (unsigned short)ReadU16(s);
        int length = (unsigned short)ReadU16(s);
        ReadText(joint, s, length);
    }
    virtual ~CmdEffect();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetEnablePatrol : ScriptCommand {
    int target;                 /* 0x08 */
    unsigned char enable;       /* 0x0c */
    CmdSetEnablePatrol(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        enable = ReadInt(s) != 0;
    }
    virtual ~CmdSetEnablePatrol();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGroundTexAnim : ScriptCommand {
    float speed;                /* 0x08 */
    int frames;                 /* 0x0c */
    CmdGroundTexAnim(StreamCursor *s)
    {
        speed = (float)ReadU16(s);
        frames = (unsigned short)ReadU16(s);
        ReadU16(s);
    }
    virtual ~CmdGroundTexAnim();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetFacial : ScriptCommand {
    int target;                 /* 0x08 */
    int face;                   /* 0x0c */
    int delay;                  /* 0x10 */
    CmdSetFacial(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        face = (unsigned short)ReadU16(s);
        delay = (unsigned short)ReadU16(s);
    }
    virtual ~CmdSetFacial();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdMoveCamera : ScriptCommand {
    int camera;                 /* 0x08 */
    int route;                  /* 0x0c */
    int frames;                 /* 0x10 */
    CmdMoveCamera(StreamCursor *s)
    {
        camera = (unsigned short)ReadU16(s);
        route = (unsigned short)ReadU16(s);
        frames = (unsigned short)ReadU16(s);
    }
    virtual ~CmdMoveCamera();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdPatrolReset : ScriptCommand {
    int target;                 /* 0x08 */
    CmdPatrolReset(StreamCursor *s)
    {
        target = (short)ReadS16(s);
        ReadU16(s);
        ReadU16(s);
    }
    virtual ~CmdPatrolReset();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdObjTexAnim : ScriptCommand {
    int object;                 /* 0x08 */
    float speed;                /* 0x0c */
    int anim;                   /* 0x10 */
    int loop;                   /* 0x14 */
    CmdObjTexAnim(StreamCursor *s)
    {
        object = (unsigned short)ReadU16(s);
        speed = (float)ReadS16(s);
        anim = (unsigned char)ReadU8(s);
        loop = (unsigned char)ReadU8(s);
    }
    virtual ~CmdObjTexAnim();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSeVolume : ScriptCommand {
    float volume;               /* 0x08 */
    int frames;                 /* 0x0c */
    char *sound;                /* 0x10 */
    CmdSeVolume(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
        volume = ReadFloat(s);
        int length = (unsigned short)ReadU16(s);
        ReadText(sound, s, length);
    }
    virtual ~CmdSeVolume();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSePitch : ScriptCommand {
    float pitch;                /* 0x08 */
    int frames;                 /* 0x0c */
    char *sound;                /* 0x10 */
    CmdSePitch(StreamCursor *s)
    {
        frames = (unsigned short)ReadU16(s);
        pitch = ReadFloat(s);
        int length = (unsigned short)ReadU16(s);
        ReadText(sound, s, length);
    }
    virtual ~CmdSePitch();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetLastCourt : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdGetLastCourt(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetLastCourt();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetLastJudge : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdGetLastJudge(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetLastJudge();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetPocket : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdGetPocket(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetPocket();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdGetRandom : ScriptCommand {
    int reg;                    /* 0x08 */
    int low;                    /* 0x0c */
    int high;                   /* 0x10 */
    CmdGetRandom(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
        low = (unsigned short)ReadU16(s);
        high = (unsigned short)ReadU16(s);
    }
    virtual ~CmdGetRandom();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdReturnMenu : ScriptCommand {
    CmdReturnMenu(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdReturnMenu();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdCmd93 : ScriptCommand {
    int arg0;                   /* 0x08 */
    int arg1;                   /* 0x0c */
    CmdCmd93(StreamCursor *s)
    {
        arg0 = (unsigned short)ReadU16(s);
        arg1 = (unsigned short)ReadU16(s);
        ReadU16(s);
    }
    virtual ~CmdCmd93();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSelectPcQuest : ScriptCommand {
    int reg;                    /* 0x08 */
    CmdSelectPcQuest(StreamCursor *s)
    {
        reg = (unsigned short)ReadU16(s);
    }
    virtual ~CmdSelectPcQuest();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdDeleteNpc : ScriptCommand {
    int npc;                    /* 0x08 */
    CmdDeleteNpc(StreamCursor *s)
    {
        npc = (short)ReadS16(s);
    }
    virtual ~CmdDeleteNpc();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdSetGameOverMatch : ScriptCommand {
    CmdSetGameOverMatch(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdSetGameOverMatch();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdReloadSelectPc : ScriptCommand {
    CmdReloadSelectPc(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdReloadSelectPc();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdAppealText : ScriptCommand {
    int text;                   /* 0x08 */
    CmdAppealText(StreamCursor *s)
    {
        text = (unsigned short)ReadU16(s);
        ReadU16(s);
        ReadU16(s);
    }
    virtual ~CmdAppealText();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdBgmStart : ScriptCommand {
    CmdBgmStart(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdBgmStart();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdBgmStop : ScriptCommand {
    CmdBgmStop(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdBgmStop();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEnvSeStart : ScriptCommand {
    CmdEnvSeStart(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdEnvSeStart();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdEnvSeStop : ScriptCommand {
    CmdEnvSeStop(StreamCursor *s)
    {
        ReadU16(s);
    }
    virtual ~CmdEnvSeStop();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdUnlinkKomono : ScriptCommand {
    int komono;                 /* 0x08 */
    CmdUnlinkKomono(StreamCursor *s)
    {
        komono = (unsigned short)ReadU16(s);
    }
    virtual ~CmdUnlinkKomono();
    virtual int Run(ScriptRunCtx *ctx);
};

struct CmdNumToSecText : ScriptCommand {
    int m_Index;                /* 0x08 */
    int value0;                 /* 0x0c */
    int value1;                 /* 0x10 */
    int unit;                   /* 0x14 */
    CmdNumToSecText(StreamCursor *s)
    {
        m_Index = (unsigned char)ReadU8(s);
        value0 = (unsigned char)ReadU8(s);
        value1 = (unsigned short)ReadU16(s);
        unit = (short)ReadS16(s);
        ASSERT(0 <= m_Index && m_Index < MS_STRINGS_BUF_MAX, DAT_003840b8, 3116);
    }
    virtual ~CmdNumToSecText();
    virtual int Run(ScriptRunCtx *ctx);
};

#endif
