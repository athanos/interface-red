//*****************************************************************************
//
// editor.h
//
// a small online text editor for people to use. Good for editing room
// descriptions, board messages, notes, and other long strings.
//
//*****************************************************************************/



#define EDITOR_MODE_NORMAL        0

void start_text_editor(SOCKET_DATA *sock, char **text, int max_len, int mode);
void text_editor_loop (SOCKET_DATA *sock, char *arg);
