/* Per-slot option rows of the lobby record: 24 four-bit option values in 12 bytes, read and written by option number. */
#ifndef HST_LOBBY_OPTION_RECORD_H
#define HST_LOBBY_OPTION_RECORD_H

#define LOBBY_OPTION_ROW_COUNT 8        /* rows named here; the real count is not known */

struct LobbyOptionRow {
    unsigned char v0:4, v1:4, v2:4, v3:4, v4:4, v5:4, v6:4, v7:4,
                  v8:4, v9:4, v10:4, v11:4, v12:4, v13:4, v14:4, v15:4,
                  v16:4, v17:4, v18:4, v19:4, v20:4, v21:4, v22:4, v23:4;
};                                      /* size 0x0c */

struct LobbyOptionRows {
    LobbyOptionRow row[LOBBY_OPTION_ROW_COUNT];
    LobbyOptionRow &operator[](int i) { return row[i]; }
};

struct LobbyOptionRecord {
    char pad0000[0x8d00];
    LobbyOptionRows rows;               /* 0x8d00 */
};

#endif
