/* HSTMATCH module=hstp_trans_main.prx start=0x000042cc end=0x0000430c symbol=FUN_000042cc lang=c++ */
/* Clone of src/eboot/message_text_000042cc.cpp (hstclone.py tag kit1224): addresses substituted; exact match verified; names and types await human review. */
/* Reconstruction by an AI agent from the disassembly; exact match verified; names and types await human review. */
/* The text of the message member at +4. The empty exception specification makes the compiler add the landing pad that
   calls __unexpected. */
struct MessageHolder {
    void *vtable;              /* 0x0 */
    char *text;                /* 0x4 first word of the message object */
    void *count;               /* 0x8 */
};

extern "C" const char *FUN_00002ae8(const void *message);

extern "C" const char *FUN_000042cc(const MessageHolder *self) throw()
{
    return FUN_00002ae8(&self->text);
}
