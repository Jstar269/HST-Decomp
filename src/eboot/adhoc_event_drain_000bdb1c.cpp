/* HSTMATCH module=EBOOT.BIN start=0x000bdb1c end=0x000be79c symbol=FUN_000bdb1c lang=c++ data=0x002d5510 rodata=0x002c0020 helpers=FUN_000ba3ac@0x000ba3ac-0x000ba3d8,__ct__16ChildEventRecordFv@0x000be79c-0x000be7b4 */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* Handles what the matching callback and the menus queued since the last frame: events seen as a child, events seen as the parent, and requests to change the state. Each queue is copied under the semaphore and emptied first. */
#pragma exceptions off

#include "hst/child_event.h"

#define MEMBER_MAX 16
#define MAC_SIZE 6
#define MAX_PAYLOAD 1444

/* Matching events. */
#define EVENT_HELLO 1
#define EVENT_REQUEST 2
#define EVENT_LEAVE 3
#define EVENT_DENY 4
#define EVENT_CANCEL 5
#define EVENT_ACCEPT 6
#define EVENT_ESTABLISHED 7
#define EVENT_TIMEOUT 8
#define EVENT_ERROR 9
#define EVENT_BYE 10

/* States of the service. */
#define STATE_STARTED 2
#define STATE_STOPPED 3
#define STATE_PARENT 4
#define STATE_JOINING 6
#define STATE_IDLE 7
#define STATE_CHILD 8
#define STATE_PLAYING 10
#define STATE_CLOSING 11

/* Requests in the control queue. */
#define CONTROL_ERROR 0
#define CONTROL_START 1
#define CONTROL_STOP 2
#define CONTROL_NONE 3
#define CONTROL_CLOSE 4

struct Tag {};

struct Control {
    int kind;
    int value;
};

template <class T> struct Iter {
    T *p;
    Iter(T *q) : p(q) {}
    Iter &operator++() { ++p; return *this; }
    T &operator*() const { return *p; }
};
template <class T> inline bool operator==(const Iter<T> &a, const Iter<T> &b) { return a.p == b.p; }
template <class T> inline bool operator!=(const Iter<T> &a, const Iter<T> &b) { return !(a == b); }

struct V_000bea00 {
    ChildEventRecord **data;
    unsigned size;
    ~V_000bea00();
};
struct EventStorage : V_000bea00 {
    ~EventStorage() {}
};
struct EventVector : EventStorage {
    ~EventVector() {}
    Iter<ChildEventRecord *> begin() const { return Iter<ChildEventRecord *>(data); }
    Iter<ChildEventRecord *> end() { return Iter<ChildEventRecord *>(data + size); }
};

struct V_000beaac {
    Control **data;
    unsigned size;
    ~V_000beaac();
};
struct ControlStorage : V_000beaac {
    ~ControlStorage() {}
};
struct ControlVector : ControlStorage {
    ~ControlVector() {}
    Iter<Control *> begin() const { return Iter<Control *>(data); }
    Iter<Control *> end() { return Iter<Control *>(data + size); }
};

struct Member {
    ChildEventName mac;                 /* 0x00 */
    unsigned char used;                 /* 0x06 */
};

struct Session;

struct Matching {
    char pad000[0x10];
    int port;                           /* 0x010 */
    char pad014[4];
    int pool_size;                      /* 0x018 */
    char pad01c[0xc];
    int state;                          /* 0x028 */
    char pad02c[8];
    void *sema;                         /* 0x034 */
    char local_mac[MAC_SIZE];           /* 0x038 */
    ChildEventName parent_mac;          /* 0x03e */
    ControlVector *controls;            /* 0x044 */
    EventVector *parent_events;         /* 0x048 */
    EventVector *child_events;          /* 0x04c */
    char pad050[8];
    Member member[MEMBER_MAX];          /* 0x058 */
    int leave_reason[MEMBER_MAX];       /* 0x0c8 */
    char pad108[0x168 - 0x108];
    unsigned char playing;              /* 0x168 */
    char pad169[0x17c - 0x169];
    int session_ok;                     /* 0x17c */
    char pad180[0x190 - 0x180];
    int member_count;                   /* 0x190 */
    char pad194[0x26c - 0x194];
    Session *session;                   /* 0x26c */
    char pad270[0x284 - 0x270];
    void (*on_leave)(const ChildEventName *);   /* 0x284 */
};

extern Matching *DAT_00338ac4;
extern int DAT_00338ac8;                /* last error */
extern int DAT_002d4ab0;                /* last control request */
extern const char DAT_002d4f1c[], DAT_002d4f4c[], DAT_002d4f74[], DAT_002d4f98[], DAT_002d4fc0[], DAT_002d52e4[], DAT_002d52fc[];

extern "C" {
static void FUN_000ba3ac(...)
{
}
void *FUN_00000bcc(unsigned);
Session *FUN_00126524(void *);
int FUN_001265f8(Session *, const char *, unsigned short, int, int);
int FUN_0001100c(const void *, const void *, int);
void *FUN_000104b0(int);
void *FUN_00011090(void *, const void *, int);
void FUN_002b7928(void *, int, int);
void FUN_002b7910(void *, int);
int FUN_002b7d88(char *);
int FUN_002b7da8(int);
int FUN_002b7dc0();
void FUN_000bbc1c(Matching *, const ChildEventName *, int, const void *);
void FUN_000bb468(Matching *, const ChildEventName *, int, const void *);
void FUN_000bb888(Matching *, const ChildEventName *, int, const void *, int);
void FUN_000bc800(Matching *);
}

static inline unsigned char StartSession(Matching *net, const char *mac, int port, int size, int flag)
{
    void *p = FUN_00000bcc(0x20);
    if (p)
        p = FUN_00126524(p);
    net->session = (Session *)p;
    return FUN_001265f8(net->session, mac, port, size, flag);
}

static inline void SetState(Matching *self, int state)
{
    self->state = state;
    switch (self->state) {
    case STATE_PARENT:
    case STATE_CHILD:
        self->session_ok = StartSession(DAT_00338ac4, DAT_00338ac4->local_mac, (unsigned short)self->port, MAX_PAYLOAD, 0);
        break;
    case STATE_PLAYING:
        break;
    }
}

static inline bool DeleteMember(Matching *self, const void *mac, int reason)
{
    for (int i = 0; i < MEMBER_MAX; i++) {
        if (self->member[i].used && FUN_0001100c(&self->member[i].mac, mac, MAC_SIZE) == 0) {
            self->member[i].used = 0;
            self->leave_reason[i] = reason;
            FUN_000ba3ac(DAT_002d52e4);
            return true;
        }
    }
    FUN_000ba3ac(DAT_002d52fc);
    return false;
}

static inline void TakeEvents(Matching *self, EventVector *&events, ChildEventRecord *copy)
{
    int i = 0;
    for (Iter<ChildEventRecord *> it = events->begin(); it != events->end(); ++it, i++) {
        copy[i].unk04 = (*it)->unk04;
        copy[i].unk08 = (*it)->unk08;
        copy[i].name = (*it)->name;
        copy[i].dataLen = (*it)->dataLen;
        if ((*it)->data) {
            copy[i].data = FUN_000104b0(copy[i].dataLen);
            FUN_00011090(copy[i].data, (*it)->data, copy[i].dataLen);
        }
        if (*it) {
            delete *it;
            *it = 0;
        }
    }
    if (events) {
        delete events;
        events = 0;
    }
}

extern "C" void FUN_000bdb1c(Matching *self)
{
    int child_count = 0;
    ChildEventRecord *events = 0;
    if (self->child_events) {
        FUN_002b7928(self->sema, 1, 0);
        child_count = self->child_events->size;
        events = new ChildEventRecord[child_count];
        TakeEvents(self, self->child_events, events);
        FUN_002b7910(self->sema, 1);
    }
    for (int i = 0; i < child_count; i++) {
        int event = events[i].unk08;
        switch (event) {
        case EVENT_HELLO:
            FUN_000bbc1c(self, &events[i].name, events[i].dataLen, events[i].data);
            break;
        case EVENT_ACCEPT:
            FUN_000ba3ac("SCE_NET_ADHOC_MATCHING_EVENT_ACCEPT\n");
            break;
        case EVENT_LEAVE:
        case EVENT_TIMEOUT:
        case EVENT_BYE: {
            bool left = true;
            if (self->state == STATE_JOINING) {
                SetState(self, STATE_IDLE);
            } else if (self->state == STATE_CHILD || self->state == STATE_CLOSING) {
                if (events[i].dataLen == MAC_SIZE)
                    left = DeleteMember(self, events[i].data, event);
                else
                    left = DeleteMember(self, &events[i].name, event);
            }
            if (left)
                self->member_count--;
            break;
        }
        case EVENT_DENY:
            FUN_000ba3ac("SCE_NET_ADHOC_MATCHING_EVENT_DENY\n");
            SetState(self, STATE_IDLE);
            break;
        case EVENT_ESTABLISHED:
            self->parent_mac = events[i].name;
            SetState(self, STATE_CHILD);
            break;
        case 0:
        case EVENT_REQUEST:
        case EVENT_CANCEL:
        case EVENT_ERROR:
            break;
        }
    }
    if (events) {
        delete[] events;
        events = 0;
    }

    int parent_count = 0;
    if (self->parent_events) {
        FUN_002b7928(self->sema, 1, 0);
        parent_count = self->parent_events->size;
        events = new ChildEventRecord[parent_count];
        TakeEvents(self, self->parent_events, events);
        FUN_002b7910(self->sema, 1);
    }
    for (int i = 0; i < parent_count; i++) {
        int event = events[i].unk08;
        switch (event) {
        case EVENT_REQUEST:
            FUN_000ba3ac("SCE_NET_ADHOC_MATCHING_EVENT_REQUEST\n");
            FUN_000bb468(self, &events[i].name, events[i].dataLen, events[i].data);
            break;
        case EVENT_ESTABLISHED:
            FUN_000ba3ac("SCE_NET_ADHOC_MATCHING_EVENT_ESTABLISHED\n");
            FUN_000bb888(self, &events[i].name, events[i].dataLen, events[i].data, -1);
            self->member_count++;
            FUN_000bc800(self);
            break;
        case EVENT_LEAVE:
        case EVENT_TIMEOUT:
        case EVENT_BYE: {
            bool left = true;
            if (self->state == STATE_PARENT || self->state == STATE_CLOSING)
                left = DeleteMember(self, &events[i].name, event);
            if (left) {
                self->member_count--;
                FUN_000bc800(self);
            }
            if (self->on_leave)
                self->on_leave(&events[i].name);
            break;
        }
        case EVENT_CANCEL:
            if (self->on_leave)
                self->on_leave(&events[i].name);
            break;
        case 0:
        case EVENT_HELLO:
        case EVENT_DENY:
        case EVENT_ACCEPT:
        case EVENT_ERROR:
            break;
        }
    }
    if (events)
        delete[] events;

    if (self->controls) {
        FUN_002b7928(self->sema, 1, 0);
        for (Iter<Control *> it = self->controls->begin(); it != self->controls->end(); ++it) {
            int ret;
            switch ((*it)->kind) {
            case CONTROL_START:
                SetState(self, STATE_STARTED);
                ret = FUN_002b7d88(self->local_mac);
                if (ret != 0) {
                    FUN_000ba3ac(DAT_002d4f1c, ret);
                } else {
                    ret = FUN_002b7da8(self->pool_size);
                    if (ret < 0)
                        FUN_000ba3ac(DAT_002d4f4c, ret);
                    else
                        FUN_000ba3ac(DAT_002d4f74);
                }
                break;
            case CONTROL_STOP:
                if (self->playing)
                    SetState(self, STATE_PLAYING);
                else
                    SetState(self, STATE_STOPPED);
                ret = FUN_002b7dc0();
                if (ret < 0)
                    FUN_000ba3ac(DAT_002d4f98, ret);
                else
                    FUN_000ba3ac(DAT_002d4fc0);
                break;
            case CONTROL_NONE:
                break;
            case CONTROL_CLOSE:
                SetState(self, STATE_CLOSING);
                break;
            case CONTROL_ERROR:
                DAT_00338ac8 = (*it)->value;
                break;
            }
            DAT_002d4ab0 = (*it)->kind;
            if (*it) {
                delete *it;
                *it = 0;
            }
        }
        if (self->controls) {
            delete self->controls;
            self->controls = 0;
        }
        FUN_002b7910(self->sema, 1);
    }
}
