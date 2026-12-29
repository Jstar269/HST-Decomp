/* HUD scene object: owned parts, a row of widgets, gauges and a table of eleven entries. */
#ifndef HST_HUD_SCENE_H
#define HST_HUD_SCENE_H

#define HUD_GAUGE_COUNT 11

struct HudPart;   /* owned child with a virtual destructor */
#ifdef __cplusplus
struct HudWidget { /* child with virtual methods */
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};
#else
struct HudWidget;
#endif
struct HudTop;

typedef struct HudGauge {
    char pad00[0x60];
    unsigned int unk60; /* 0x60 */
    unsigned int unk64; /* 0x64 */
    char pad68[0x78 - 0x68];
    float value;        /* 0x78 */
} HudGauge;

/* The marker over the partner's head (drawn by FUN_000f2bf4). */
typedef struct HudMarker {
    unsigned char hidden;       /* 0x0 */
    unsigned char onScreen;     /* 0x1 */
    char pad02[2];
    void *sprite;               /* 0x4 */
    float x;                    /* 0x8 where it slides along the edge, -1 before that */
} HudMarker;

/* One of the sixteen records of the panel at 0x88. */
#define HUD_REC_COUNT 16

typedef struct HudRec {
    unsigned char unk0; /* 0x00 */
    int unk4;           /* 0x04 */
    int unk8;           /* 0x08 */
    int unkc;           /* 0x0c */
    int unk10;          /* 0x10 */
    int unk14;          /* 0x14 */
    char pad18[8];
    int unk20;          /* 0x20 */
    int unk24;          /* 0x24 */
    int unk28;          /* 0x28 */
    float unk2c;        /* 0x2c */
    int unk30;          /* 0x30 */
    char pad34[0xc];
} HudRec;

#ifdef __cplusplus
struct HudPanel : HudWidget {
    char pad04[0xa0 - 4];
#else
typedef struct HudPanel {
    const void *vptr;
    char pad04[0xa0 - 4];
#endif
    HudRec recs[HUD_REC_COUNT]; /* 0xa0 */
#ifdef __cplusplus
};
#else
} HudPanel;
#endif

typedef struct HudEntry {
    unsigned int unk0; /* 0x0 */
    unsigned int unk4; /* 0x4 */
    unsigned int unk8; /* 0x8 */
} HudEntry;

typedef struct HudScene {
    const void *vptr;             /* 0x00 */
    char pad04[0x3c - 4];
    struct HudPart *unk3c;        /* 0x3c */
    struct HudPart *unk40;        /* 0x40 */
    struct HudPart *unk44;        /* 0x44 */
    int countdown;                /* 0x48 */
    char pad4c[0x54 - 0x4c];
    struct HudTop *top;           /* 0x54 */
    struct HudWidget *unk58;      /* 0x58 */
    struct HudWidget *unk5c;      /* 0x5c */
    struct HudWidget *unk60;      /* 0x60 */
    struct HudWidget *unk64;      /* 0x64 */
    struct HudWidget *unk68;      /* 0x68 */
    struct HudWidget *unk6c;      /* 0x6c */
    struct HudWidget *unk70;      /* 0x70 */
    struct HudWidget *unk74;      /* 0x74 */
    struct HudWidget *unk78;      /* 0x78 */
    unsigned char *unk7c;         /* 0x7c */
    HudMarker *marker;            /* 0x80 */
    struct HudWidget *unk84;      /* 0x84 */
    HudPanel *unk88;              /* 0x88 */
    void *unk8c;                  /* 0x8c */
    void *unk90;                  /* 0x90 */
    void *unk94;                  /* 0x94 */
    void *unk98;                  /* 0x98 */
    HudGauge *gauges[HUD_GAUGE_COUNT]; /* 0x9c */
    HudEntry entries[HUD_GAUGE_COUNT]; /* 0xc8 */
    char pad14c[0x155 - 0x14c];
    unsigned char unk155;         /* 0x155 */
} HudScene;

#endif
