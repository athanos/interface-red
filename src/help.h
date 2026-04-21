//
//
// help.h
//
//

#define MAX_HELP_ENTRY     32768

typedef struct  help_data     HELP_DATA;

struct help_data
{
  time_t          load_time;
  char          * keyword;
  char          * text;
};

extern LIST * help_list;
extern char * motd;
extern char * greeting;

bool  check_help              ( UNIT_DATA *unit, char *helpfile );
void  load_helps              ( void );
