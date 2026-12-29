/* Data-pack object: a mode, a placement transform and tables of named data entries. */
#ifndef HST_DATA_PACK_H
#define HST_DATA_PACK_H

/* What a caller hands to the mode set-up (0x4c bytes): the thumbnails, the save key and the texts of the dialog. */
typedef struct PackThumbs {
  void *data[4];
} PackThumbs;

typedef struct PackThumbSizes {
  int size[4];
} PackThumbSizes;

typedef struct PackKey {
  int words[4];
} PackKey;

typedef struct PackNames {
  const char *game;    /* directory name of the game */
  const char *save;    /* save name */
  const char *title;
  const char *saveTitle;
} PackNames;

typedef struct PackDetail {
  const char *text;
  int parentalLevel;
  int unk48;
} PackDetail;

typedef struct PackConfig {
  PackThumbs thumbs;     /* 0x00 */
  PackThumbSizes sizes;  /* 0x10 */
  PackKey key;           /* 0x20 */
  PackNames names;       /* 0x30 */
  PackDetail detail;     /* 0x40 */
} PackConfig;

/* Parameter block of the system's savedata dialog (0x600 bytes). */
typedef struct SaveMsFree {
  int words[5];
} SaveMsFree;

typedef struct SaveMsData {
  char gameName[16];     /* 0x00 */
  char saveName[20];     /* 0x10 */
  char pad24[0x40 - 0x24];
} SaveMsData;

typedef struct SaveUtilityData {
  int words[7];
} SaveUtilityData;

/* Request and result of the "list the files" layout. */
typedef struct SaveFileList {
  int maxSecure;         /* 0x00 */
  char pad04[0x18 - 4];
  void *secure;          /* 0x18 */
  char pad1c[0x24 - 0x1c];
} SaveFileList;

typedef struct SaveSizeEntry {
  long long size;        /* 0x00 */
  char name[16];         /* 0x08 */
} SaveSizeEntry;

/* Request and result of the "how much room is needed" layout. */
typedef struct SaveSizeInfo {
  int numSecure;         /* 0x00 */
  int numNormal;         /* 0x04 */
  SaveSizeEntry *secure; /* 0x08 */
  char pad0c[0x3c - 0xc];
} SaveSizeInfo;

typedef struct SaveParam {
  int size;              /* 0x000 */
  int language;          /* 0x004 */
  int buttonSwap;        /* 0x008 */
  int graphicsThread;    /* 0x00c priorities */
  int accessThread;      /* 0x010 */
  int fontThread;        /* 0x014 */
  int soundThread;       /* 0x018 */
  int result;            /* 0x01c */
  int reserved[4];       /* 0x020 */
  int mode;              /* 0x030 */
  int bind;              /* 0x034 */
  int overwrite;         /* 0x038 */
  char gameName[16];     /* 0x03c */
  char saveName[20];     /* 0x04c */
  const char *nameList;  /* 0x060 */
  char fileName[16];     /* 0x064 */
  void *data;            /* 0x074 */
  int dataCapacity;      /* 0x078 */
  int dataSize;          /* 0x07c */
  char pad080[0x5d0 - 0x80];
  SaveMsFree *msFree;    /* 0x5d0 */
  SaveMsData *msData;    /* 0x5d4 */
  SaveUtilityData *utilityData; /* 0x5d8 */
  char key[16];          /* 0x5dc */
  int secureVersion;     /* 0x5ec */
  int multiStatus;       /* 0x5f0 */
  void *idList;          /* 0x5f4 */
  SaveFileList *fileList; /* 0x5f8 */
  SaveSizeInfo *sizeInfo; /* 0x5fc */
} SaveParam;

/* One named entry (0x50 bytes); the payload sits in data or in owned, the other is 0. */
typedef struct DataEntry {
  char name[64];  /* 0x00 */
  void *data;     /* 0x40 */
  void *owned;    /* 0x44 */
  int size;       /* 0x48 */
  int unk4c;      /* 0x4c */
} DataEntry;

#ifdef __cplusplus
/* Storage of an array of entries; its destructor is a function of the game. */
struct DataEntryStore {
  DataEntry *data;  /* 0x00 */
  unsigned size;    /* 0x04 */
  unsigned cap;     /* 0x08 */
  ~DataEntryStore();
};

/* Growable array of entries. */
struct DataEntryVec : DataEntryStore {
  DataEntry &operator[](unsigned i) { return data[i]; }
};

/* Growable array of items to be written. */
struct PackItemStore {
  DataEntry *data;  /* 0x00 */
  unsigned count;   /* 0x04 */
  int cap;          /* 0x08 */
  ~PackItemStore();
};
struct PackItemVec : PackItemStore {
  DataEntry &operator[](unsigned i) { return data[i]; }
};
#else
typedef struct DataEntryVec {
  DataEntry *data;  /* 0x00 */
  unsigned size;    /* 0x04 */
  unsigned cap;     /* 0x08 */
} DataEntryVec;

typedef struct PackItemVec {
  DataEntry *data;  /* 0x00 */
  unsigned count;   /* 0x04 */
  int cap;          /* 0x08 */
} PackItemVec;
#endif

typedef struct DataPack {
  const void *vtable;        /* 0x00 */
  char pad04[0x3c - 4];
  int mode;                  /* 0x3c selects the layout set up by the mode switch */
  int unk40;                 /* 0x40 */
  unsigned char unk44;        /* 0x44 1 for the lower modes, else 0 */
  char pad45[3];
  PackConfig tf;             /* 0x48 */
  SaveParam param;           /* 0x94 */
  int unk694;                /* 0x694 */
  SaveMsFree msFree;         /* 0x698 */
  SaveMsData msData;         /* 0x6ac */
  SaveUtilityData utilityData; /* 0x6ec */
  SaveFileList fileList;     /* 0x708 */
  void *table72c;            /* 0x72c count * 0x50 bytes */
  SaveSizeInfo sizeInfo;     /* 0x730 */
  SaveSizeEntry *table76c;           /* 0x76c count * 0x18 bytes */
  DataEntryVec entries;      /* 0x770 */
  PackItemVec items;         /* 0x77c */
  int unk788;                /* 0x788 */
  int unk78c;                /* 0x78c */
} DataPack;

#endif
