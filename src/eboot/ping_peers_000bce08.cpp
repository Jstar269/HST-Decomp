/* HSTMATCH module=EBOOT.BIN start=0x000bce08 end=0x000bcf88 symbol=FUN_000bce08 lang=c++ */
/* Reconstruction by an AI agent from the disassembly (lane agy1224s6, Claude Opus 5.6; started from the near-miss wip of lane fm6); exact match verified; names and types await human review. */
/* Sends the ping packet to every other active peer, collects the active peers' addresses as the targets still to
   answer and enters the wait state. */
enum { MAX_PEERS = 16 };
enum { STATE_CONNECT = 4, STATE_CREATE = 8, STATE_CLOSED = 10, STATE_WAIT = 11 };
struct Address {
    char mac[6];
};
struct Peer {
    Address address;
    unsigned char active;   /* 0x06 */
};
struct Vec2 {
    float v[2];
};
struct Ping {
    int kind;
    int size;
    Vec2 value;
};
struct Network {
    char pad00[0x38];
    Address address;        /* 0x38 */
};
struct Session {
    char pad00[0x10];
    unsigned short port;    /* 0x010 */
    char pad12[0x28 - 0x12];
    int state;              /* 0x028 */
    char pad2c[0x58 - 0x2c];
    Peer peers[MAX_PEERS];  /* 0x058 */
    char padc8[0x108 - 0xc8];
    Address targets[(0x17c - 0x108) / 6]; /* 0x108 */
    int socket;             /* 0x17c */
    char pad180[0x184 - 0x180];
    void *buffer;           /* 0x184 */
    char pad188[0x190 - 0x188];
    int peer_count;         /* 0x190 */
    int waiting;            /* 0x194 */
    int own_index;          /* 0x198 */
    char pad19c[0x27c - 0x19c];
    Vec2 value;             /* 0x27c */
    void Open();
    void AddTarget(int &count, const Address &from) { targets[count] = from; count++; }
    void SetState(int s);
};
extern "C" {
extern const char DAT_002d53a4[];
extern Network *DAT_00338ac4;
void FUN_00011090(void *buffer, const Ping *ping, int size);
void FUN_000ba3ac(const char *format, int code);
unsigned char FUN_000bda40(Network *network, Address *address, int port, int size, int flags);
int FUN_000bdb14(Session *self, int socket, const Address *to, int port, void *data, int size, int timeout, int block);
}
inline void Session::Open()
{
    socket = FUN_000bda40(DAT_00338ac4, &DAT_00338ac4->address, port, 1444, 0);
}
inline void Session::SetState(int s)
{
    state = s;
    switch (state) {
    case STATE_CONNECT:
    case STATE_CREATE:
        Open();
        break;
    case STATE_CLOSED:
        break;
    }
}

extern "C" void FUN_000bce08(Session *self)
{
    Ping ping;
    ping.kind = 4;
    ping.value = self->value;
    ping.size = sizeof(Ping);
    FUN_00011090(self->buffer, &ping, ping.size);
    for (int i = 0; i < MAX_PEERS; i++) {
        if (self->peers[i].active && i != self->own_index) {
            int code = FUN_000bdb14(self, self->socket, &self->peers[i].address, self->port, self->buffer, ping.size, 0, 1);
            if (code < 0)
                FUN_000ba3ac(DAT_002d53a4, code);
        }
    }
    int count = 0;
    for (int i = 0; i < MAX_PEERS; i++) {
        if (self->peers[i].active)
            self->AddTarget(count, self->peers[i].address);
    }
    self->waiting = self->peer_count;
    self->SetState(STATE_WAIT);
}
