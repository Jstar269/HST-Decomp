/* Service object owned by the global holder that the PsmfPlayerMaterial player constructs. */
#ifndef HST_PLAYER_SERVICE_H
#define HST_PLAYER_SERVICE_H

/* Embedded sub-object: vtable, then a handle that is -1 when unused. */
typedef struct ServiceSock {
    unsigned int vtable;    /* 0x00 */
    char pad04[16];
    int handle;             /* 0x14 */
    char pad18[4];
} ServiceSock;

/* The argument block of the call that logs "ERROR: scePsmfPlayerCreate()" (0x0028f5e4): the locked volatile
   memory, its size and a thread priority. */
typedef struct PsmfCreateData {
    void *buffer;
    unsigned size;
    int priority;
} PsmfCreateData;

typedef struct PlayerService {
    char pad00[4];
    PsmfCreateData create;  /* 0x04 */
    char pad10[0x18];
    unsigned char ready;    /* 0x28: set once the service is running */
    unsigned char unk29;    /* 0x29 */
    unsigned char unk2a;    /* 0x2a */
    char pad2b;
    void *unk2c;            /* 0x2c */
    void *unk30;            /* 0x30 */
    ServiceSock a;          /* 0x34 */
    ServiceSock b;          /* 0x50 */
    ServiceSock c;          /* 0x6c */
    int pipe;               /* 0x88: handle the stop request is sent through */
    int req_cmd;            /* 0x8c: start of the 0x48-byte request block */
    int req_arg;            /* 0x90 */
    unsigned char req_flag; /* 0x94 */
    char pad95[0xd4 - 0x95];
    void *unkd4[2];          /* 0xd4: two buffers of unkdc bytes each */
    int unkdc;              /* 0xdc */
    int unke0;              /* 0xe0 */
    void *unke4;            /* 0xe4 */
    int unke8;              /* 0xe8 */
    char padec[0x1ec - 0xec];
    unsigned char loadModules;
    char pad1ed[3];
} PlayerService;

typedef struct ServiceHolder {
    PlayerService *service; /* 0x0 */
} ServiceHolder;

enum { PLAYER_SERVICE_SIZE = 0x1f0, SERVICE_REQUEST_SIZE = 0x48 };

#endif
