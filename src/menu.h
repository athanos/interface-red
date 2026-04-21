//
//
// menu.h
//
//

typedef struct menu_command_data MENU_COMMAND;
typedef struct menu_data MENU_DATA;

enum {
  MENU_NONE,
  MENU_OLC_ZONE,
  MENU_OLC_ROOM,
  MENU_OLC_EXIT,
  DESC_SHORT_EDITOR,
  DESC_LONG_EDITOR,
  MENU_OLC_EXTRA,
  MENU_OLC_SKILL
};

typedef struct {
  char		* name;
  int		  bit;
  bool		  bSettable;
} FLAG_TABLE;

struct menu_command_data {
  const char	* name;
  void		  (*function)(UNIT_DATA *unit, char *arg);
};

struct menu_data {
  void		* pointer;
  int		  type;
};

extern CMD(ProcessOLCRoomCommand);
extern CMD(ProcessOLCZoneCommand);
extern CMD(ProcessOLCExitCommand);
extern CMD(ProcessOLCExtraCommand);
extern CMD(ProcessOLCSkillCommand);

void MenuExit (SOCKET_DATA *dsock);
bool MenuSwitch(SOCKET_DATA *dsock);
void ShowNewOptions(UNIT_DATA *unit, int max_strings, char *title, const char **flag_table);
MENU_DATA *NewMenu(void);
void DeleteMenu(MENU_DATA *menu);
