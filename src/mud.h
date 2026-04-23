/*
 * This is the main headerfile
 */

#ifndef MUD_H
#define MUD_H

#include <zlib.h>
#include <pthread.h>
#include <arpa/telnet.h>

#include "list.h"
#include "stack.h"
#include "justify.h"
#include "io.h"

/************************
 * Standard definitions *
 ************************/

/* define TRUE and FALSE */
#ifndef FALSE
#define FALSE   0
#endif
#ifndef TRUE
#define TRUE    1
#endif

#define eTHIN   0
#define eBOLD   1

/* A few globals */
#define PULSES_PER_SECOND     4                   /* must divide 1000 : 4, 5 or 8 works */
#define MAX_BUFFER         32768                   /* seems like a decent amount         */
#define MAX_OUTPUT         32768                   /* well shoot me if it isn't enough   */
#define MUDPORT            1801                   /* just set whatever port you want    */
#define FILE_TERMINATOR    "EOF"                  /* end of file marker                 */
#define COPYOVER_FILE      "../txt/copyover.dat"  /* tempfile to store copyover data    */
#define EXE_FILE           "../src/ir"     /* the name of the mud binary         */

#define MAX_KEY_HASH       1024
#define MAX_STRING_LENGTH  8192
#define MAX_INPUT_LENGTH   1024
#define MSL MAX_STRING_LENGTH
#define MIL MAX_INPUT_LENGTH

#define CLEAR_SCREEN "\033c"

/* Connection states */
#define STATE_CLOSED		0
#define STATE_NEW_NAME         	1
#define STATE_NEW_PASSWORD     	2
#define STATE_VERIFY_PASSWORD  	3
#define STATE_ASK_PASSWORD     	4
#define STATE_ASK_GENDER       	5
#define STATE_ASK_ROLE		6
#define STATE_CONFIRM_ROLE	7
#define STATE_PLAYING          	8
#define STATE_TEXT_EDITOR       9

#define STATE_INTO_GAME		20

/* Thread states - please do not change the order of these states    */
#define TSTATE_LOOKUP          0  /* Socket is in host_lookup        */
#define TSTATE_DONE            1  /* The lookup is done.             */
#define TSTATE_WAIT            2  /* Closed while in thread.         */
#define TSTATE_CLOSED          3  /* Closed, ready to be recycled.   */

/* player levels */
#define LEVEL_GUEST	       0
#define LEVEL_PLAYER           1
#define LEVEL_BUILDER          2
#define LEVEL_ADMIN            3
#define LEVEL_GOD              4

/* Communication Ranges */
#define COMM_LOCAL             0  /* same room only                  */
#define COMM_LOG              10  /* admins only                     */

/* Gender Defines */
#define GENDER_NONE		0
#define GENDER_MALE		1
#define GENDER_FEMALE		2
#define GENDER_NONBINARY	3

#define MAX_GENDERS		4

// Max Stats taken from stats/stats.h
#define MAX_STATS               16

/* Zone Defines */
#define MAX_ROOMS               1000
#define EXIT_DIFFICULTY         50
enum ZoneType {
  ZONE_NORMAL           = 0,
  ZONE_TEMPLATE         = 1,
  ZONE_INSTANCE         = 2,
};

/* Room Defines */
enum RoomFlags {
  ROOM_FLAG_TEMP                        = 0,
  ROOM_FLAG_NO_TELEPORT = 1,
  ROOM_FLAG_NO_MOB              = 2,
  ROOM_FLAG_SAFE                        = 3,
  ROOM_FLAG_NO_MAGIC            = 4,
  ROOM_FLAG_BANK                        = 5,
  ROOM_FLAG_FLIGHT              = 6,
  ROOM_FLAG_NO_FORAGE           = 7,
  ROOM_FLAG_STABLE              = 8,
  ROOM_FLAG_DARK                        = 9,
  ROOM_FLAG_LIGHT                       = 10,
  ROOM_FLAG_MAILBOX             = 11,
  ROOM_FLAG_NO_BLINK            = 12,
  ROOM_FLAG_NO_SANCTUARY        = 13,
  ROOM_FLAG_ALCHEMY             = 14,
  ROOM_FLAG_FORGE                       = 15,
  ROOM_FLAG_PERP                        = 16,
};

enum Directions {
  DIR_NORTH                     = 0,
  DIR_EAST                      = 1,
  DIR_SOUTH                     = 2,
  DIR_WEST                      = 3,
  DIR_NORTHEAST         = 4,
  DIR_SOUTHEAST         = 5,
  DIR_SOUTHWEST         = 6,
  DIR_NORTHWEST         = 7,
  DIR_UP                        = 8,
  DIR_DOWN                      = 9,
};

#define START_DIRS      DIR_NORTH
#define MAX_DIRS        10
#define DIR_NONE        10

enum ExitFlag {
  EXIT_FLAG_CLOSED              = 0,
  EXIT_FLAG_LOCKED              = 1,
  EXIT_FLAG_SECRET              = 2,
  EXIT_FLAG_NO_SEARCH   = 3,
  EXIT_FLAG_PICK_PROOF  = 4,
};

#define MAX_ROOM_HASH 512

enum Articles {
  ARTICLE_A     = 0,
  ARTICLE_AN    = 1,
  ARTICLE_THE   = 2,
  ARTICLE_NONE  = 3,
  MAX_ARTICLE   = 4
};

enum EquipmentSlots {
  SLOT_NONE			=-1,
  SLOT_MAINHAND			=0,
  SLOT_OFFHAND			=1,
  SLOT_HEAD			=2,
  SLOT_BODY			=3,
  SLOT_ARMS			=4,
  SLOT_LEGS			=5,
  SLOT_FEET			=6,
  SLOT_BACK			=7,
  SLOT_NECK			=8,
  SLOT_FINGER_R			=9,
  SLOT_FINGER_L			=10,
  SLOT_BELT			=11,
  SLOT_HOLSTER_MAINHAND		=12,
  SLOT_HOLSTER_OFFHAND		=13,
  SLOT_TATTOO			=14,
  SLOT_END			=15,

  SLOT_INVENTORY		=16,
  SLOT_VAULT			=17,
  SLOT_KEY_RING			=18,

  SLOT_START			=0
};

/* define simple types */
//typedef  unsigned char     bool;
typedef  short int         sh_int;
typedef  long              bitvector_t;

/******************************
 * End of standard definitons *
 ******************************/

/***********************
 * Defintion of Macros *
 ***********************/

#define LOWER(c)        ((c) >= 'A' && (c) <= 'Z' ? (c)+'a'-'A' : (c))
#define UPPER(c)        ((c) >= 'a' && (c) <= 'z' ? (c)+'A'-'a' : (c))
#define UMIN(a, b)		((a) < (b) ? (a) : (b))
#define UMAX(a, b)              ((a) > (b) ? (a) : (b))

#define IS_ADMIN(dMob)          ((dMob->level) > LEVEL_PLAYER ? TRUE : FALSE)
#define READ_ERROR Log( "     word %s not found.", word ); fclose( fp ); abort();
#define READ_ERROR_RETURN( ptr ) Log( "     word %s not found.", word ); fclose( fp ); return ptr;

#define READ( sKey, content )\
if ( StringEquals( word, sKey ) )\
{\
        content\
        found = TRUE;\
        break;\
}

#define SREAD( sKey, sPtr )\
if ( StringEquals( sKey, word ) )\
{ \
        sPtr = ReadLine( fp ); \
        found = TRUE;\
        break; \
} \

#define IREAD( sKey, sPtr )\
if ( StringEquals( sKey, word ) )\
{ \
        sPtr = ReadNumber( fp ); \
        found = TRUE;\
        break; \
} \

#define LLREAD( sKey, sPtr )\
if ( StringEquals( sKey, word ) )\
{ \
        sPtr = ReadLong( fp ); \
        found = TRUE;\
        break; \
} \

#define FREAD( sKey, sPtr )\
if ( StringEquals( sKey, word ) )\
{ \
        sPtr = ReadFloat( fp ); \
        found = TRUE;\
        break; \
} \

#define OLD_SREAD( sKey, sPtr, end_char ) \
if ( StringEquals( sKey, word ) )\
{ \
        sPtr = ReadString( fp, end_char ); \
        found = TRUE;\
        break; \
} \

#define RESTRING(var, val) \
{ \
  free(var); \
  var = NewString(val); \
}


#define CMD(command) void cmd ## command(UNIT_DATA *unit, char *arg)

/***********************
 * End of Macros       *
 ***********************/

/******************************
 * Bit flag Support           *
 ******************************/
#define IS_SET(flag, bit)       ((flag) & (bit))
#define SET_BIT(var, bit)       ((var) |= (bit))
#define REMOVE_BIT(var, bit)    ((var) &= ~(bit))
#define TOGGLE_BIT(var, bit)    ((var) ^= (bit))
#define HAS_BIT( var, bit )     ((( var ) & ( bit )) != 0 )

/******************************
 * New structures             *
 ******************************/

/* type defintions */
typedef struct  socket_data   SOCKET_DATA;
typedef struct  buffer_type   BUFFER;
typedef struct  unit_data     UNIT_DATA;
//typedef struct player_data PLAYER_DATA;
typedef struct  lookup_data   LOOKUP_DATA;
typedef struct  event_data    EVENT_DATA;
typedef struct  zone_data     ZONE_DATA;
typedef struct  extra_data    EXTRA_DATA;
typedef struct  room_data     ROOM_DATA;
typedef struct  exit_data     EXIT_DATA;
typedef struct  race_data     RACE_DATA;

/* the actual structures */
struct socket_data
{
  UNIT_DATA     * unit;
  LIST          * events;
  char          * hostname;
  char            inbuf[MAX_BUFFER];
  char            outbuf[MAX_OUTPUT];
  char            next_command[MAX_BUFFER];
  bool            bust_prompt;
  sh_int          lookup_status;
  sh_int          state;
  sh_int          control;
  sh_int          top_output;
  unsigned char   compressing;                 /* MCCP support */
  z_stream      * out_compress;                /* MCCP support */
  unsigned char * out_compress_buf;            /* MCCP support */
  int		  word_wrap;

  bool		  in_text_edit;
  BUFFER	* text_editor;
  char		**text_pointer;
  int		  max_text_len;
  int		  editor_mode;
  int		  indent;
  sh_int	  old_state;
};

struct unit_data
{
  SOCKET_DATA   * socket;
  ROOM_DATA	* room;
  LIST          * events;
  LIST		* pskills;
  char          * name;
  char          * password;
  int             level;
  int		  gender;
  int		  role;
  int		  stat_base[MAX_STATS];
  int		  stat_curr[MAX_STATS];
//  PLAYER_DATA *player;
//  MOB_DATA    *mob;
//  SPELL_DATA	*cast;
//  LIST	*inventory;
//  LIST	*spells;
//  LIST	*emotes;
//  LIST	*pets;
//  LIST	*skills;

//  char	*desc;
//  char	*short_desc;
//  char	*hand_type;
//  int		 gender;
//  int		 article;
//  int		 gold;
//  int		 flags;
//  int		 stat[MAX_STATS];
//  int		 armor_racting;
//  int		 mana;
//  time_t	 cast_time;
};

/*
struct player_data {
  ITEM_DATA	*slot[SLOT_END];
  ROOM_DATA	*walkto;
  ROOM_DATA	*remember[MAX_REMEMBER];
  LIST		*titles;
  LIST		*macros;
  LIST		*key_ring;
  LIST		*vault;
  LIST		*stable;
  LIST		*recipes;
  char		*surname;
  char		*short_desc;
  char		*long_desc;
  char		*prompt;
  char		*backpack;
  char		*custom_race;
  char		*next[MAX_BUFFER];
  unsigned char  handiness;
  int		 guild;
  int		 guild_rank;
  int		 reputation;
  int		 xp;
  int		 skill_points;
};
*/

struct lookup_data
{
  SOCKET_DATA    * sock;   /* the socket we wish to do a hostlookup on */
  char           * buf;     /* the buffer it should be stored in        */
};

struct typCmd
{
  char      * cmd_name;
  void     (* cmd_funct)(UNIT_DATA *unit, char *arg);
  sh_int      level;
};

struct buffer_type
{
  char   * data;        /* The data                      */
  int      len;         /* The current len of the buffer */
  int      size;        /* The allocated size of data    */
};

struct zone_data {
  ROOM_DATA             *room[MAX_ROOMS];
  char                  *id;
  char                  *name;
  char                  *filename;
  char                  *alias;
  int                    goto_id;
  int                    type;
  int                    max_room;
  bool                   changed;
};

struct extra_data {
  char          *keyword;
  char          *desc;
};

struct exit_data {
  ROOM_DATA             *to_room;
  char                  *desc;
  char                  *temp_zone_id;
  int                    temp_room_id;
  int                    flags;
  int                    temp_flags;
  int                    key;
  int                    difficulty;
};

struct room_data {
  ZONE_DATA                     *zone;
  EXIT_DATA                     *exit[MAX_DIRS];
  LIST                          *mobs;
  LIST                          *extras;
  char                          *name;
  char                          *desc;
  char                          *sign;
  int                            craft_station;
  int                            id;
  int                            sector;
  int                            flags;
  int                            hidden_mobs;
  int                            players;
  int                            map_id;

  //TRACK Funcionality
  //ROOM_DATA           *next_path;
  //ROOM_DATA           *previous_path;
};

/* here we include external structure headers */
#include "event.h"

/******************************
 * End of new structures      *
 ******************************/

/***************************
 * Global Variables        *
 ***************************/

extern  STACK       *   sock_free;       /* the socket free list               */
extern  LIST        *   sock_list;       /* the linked list of active sockets  */
extern  STACK       *   unit_free;     /* the unit free list               */
extern  LIST        *   unit_list;     /* the unit list of active units  */
extern  const struct    typCmd tabCmd[];  /* the command table                  */
extern  bool            shut_down;        /* used for shutdown                  */
extern  int             control;          /* boot control socket thingy         */

extern int log_index;
extern LIST     *zone_list;
extern int       GotoID;
extern LIST *RoomHash[MAX_ROOM_HASH];
extern const char *ExitFlag[];
extern const char *DirProper[];
extern const char *DirNorm[];
extern const char *DirShort[];
extern const char DirShortCap[];
extern const char *DirTo[];
extern const char *DirFrom[];
extern const int  DirReverse[];
extern const char *RoomFlags[];
extern LIST     *player_list;

/*************************** 
 * End of Global Variables *
 ***************************/

/***********************
 *    MCCP support     *
 ***********************/

extern const unsigned char compress_will[];
extern const unsigned char compress_will2[];

#define TELOPT_COMPRESS       85
#define TELOPT_COMPRESS2      86
#define COMPRESS_BUF_SIZE   8192

/***********************
 * End of MCCP support *
 ***********************/

/***********************************
 * Prototype function declerations *
 ***********************************/

/* more compact */
#define Log log_string


#define  buffer_new(size)             __buffer_new     ( size)
#define  buffer_strcat(buffer,text)   __buffer_strcat  ( buffer, text )

char  *crypt                  ( const char *key, const char *salt );

/*
 * socket.c
 */
int   init_socket             ( void );
bool  new_socket              ( int sock );
void  close_socket            ( SOCKET_DATA *sock, bool reconnect );
bool  read_from_socket        ( SOCKET_DATA *sock );
bool  text_to_socket          ( SOCKET_DATA *sock, const char *txt);  /* sends the output directly */
void  text_to_buffer          ( SOCKET_DATA *sock, const char *txt, ... );  /* buffers the output        */
void  text_to_unit          ( UNIT_DATA *unit, const char *txt, ... );   /* buffers the output        */
void  next_cmd_from_buffer    ( SOCKET_DATA *sock );
bool  flush_output            ( SOCKET_DATA *sock );
void  handle_new_connections  ( SOCKET_DATA *sock, char *arg );
void  clear_socket            ( SOCKET_DATA *sock_new, int sock );
void  recycle_sockets         ( void );
void *lookup_address          ( void *arg );
void  send_to_socket        ( SOCKET_DATA *dsock, const char *format, ...) __attribute__ ((format (printf, 2, 3)));

/* 
 * strings.c
 */
char   *one_arg               ( char *fStr, char *bStr );
char   *strdup                ( const char *s );
int     strcasecmp            ( const char *s1, const char *s2 );
bool    is_prefix             ( const char *aStr, const char *bStr );
char   *capitalize            ( char *txt );
BUFFER *__buffer_new          ( int size );
void    __buffer_strcat       ( BUFFER *buffer, const char *text );
void    buffer_free           ( BUFFER *buffer );
void    buffer_clear          ( BUFFER *buffer );
int     bprintf               ( BUFFER *buffer, char *fmt, ... );
const char *GetSpaces(int length);
char *Ordinal(int num);
char *Proper(const char *text);
char StringColorStrip(char *text);
char *CommaStyle(long long number);
char *NewString(char *old_string);
char *FormattedWordWrap(SOCKET_DATA *dsock, const char *string, int start, int length);
char *WordWrap(SOCKET_DATA *dsock, const char *string);
char *NumberedWordWrap(SOCKET_DATA *dsock, const char *string);
bool StringEquals(const char *first_string, const char *second_string);
bool StringPrefix(const char *apPart, const char *apWhole);
bool StringSplitEquals(char *aStr, char *bStr);
const char *OneArgDot(const char *fStr, char *bStr);
char *TwoArgs(char *from, char *arg1, char *arg2);
char *ThreeArgs(char *from, char *arg1, char *arg2, char *arg3);
char *OneArgChar(char *fStr, char *bStr, char ch);
char *VerboseNumber(int number);
extern const char *himher[];
extern const char *heshe[];
extern const char *hisher[];
extern const char *HeShe[];
extern const char *HisHer[];
bool compares(const char *aStr, const char *bStr);
const char *buffer_string     ( BUFFER *buffer );


/*
 * utils.c
 */
bool  check_name              ( const char *name );
void  clear_unit            ( UNIT_DATA *unit );
void  free_unit             ( UNIT_DATA *unit );
void  communicate             ( UNIT_DATA *unit, char *txt, int range );
void  load_muddata            ( bool fCopyOver );
char *get_time                ( void );
void  copyover_recover        ( void );
UNIT_DATA  *check_reconnect         ( char *player );
bool IsPlayer(UNIT_DATA *unit);
void DeleteUnit(UNIT_DATA *unit);
bool CanSee(UNIT_DATA *unit, UNIT_DATA *target);
char *GetUnitName(UNIT_DATA *unit, UNIT_DATA *target, bool bArticle);
bool ShowUnit(UNIT_DATA *unit, UNIT_DATA *target, bool brief);
void ShowPlayer(UNIT_DATA *unit, UNIT_DATA *target);
char *GetUnitGender(UNIT_DATA *unit);
void format_string        (char **ptr_string, int max_width, unsigned int maxlen, bool indent);
int  count_letters        (const char *string, const char ch, const int strlen);
int  replace_string       (char **string, const char *a, const char *b, bool all);

/*
 * dice.c
 */
int   rand_number(int min, int max);
long  randneg                 (long start, long end);
long  percent                 (void);
int dice(int howmany, int type);

/*
 * mccp.c
 */
bool  compressStart           ( SOCKET_DATA *sock, unsigned char teleopt );
bool  compressEnd             ( SOCKET_DATA *sock, unsigned char teleopt, bool forced );

/*
 * save.c
 */
void  save_player             ( UNIT_DATA *unit );
UNIT_DATA  *load_player             ( char *player );
UNIT_DATA  *load_profile            ( char *player );

/*
 * color.c
 */
int substitute_color(char *input, char *output, int colors);

/*
 * zones.c
 */
ZONE_DATA *GetZone(const char *id);
ZONE_DATA *CreateZoneInstance(const char *id);
void SaveZone (ZONE_DATA *zone);
void LoadZones ( void );
ZONE_DATA *NewZone( void );
void DeleteZone (ZONE_DATA *zone);

/*
 * rooms.c
 */
bool NoTeleport (UNIT_DATA *unit, ROOM_DATA *room);
bool GetRoomFlag (ROOM_DATA *room, int flag);
void BroadcastRoom(ROOM_DATA *room, const char *text);
ZONE_DATA *GetZoneByRoom(ROOM_DATA *room);
bool ShowDirection(UNIT_DATA *unit, ROOM_DATA *room, char *arg, bool brief);
bool ShowExtra(UNIT_DATA *unit, ROOM_DATA *room, char *arg);
void ShowExits(UNIT_DATA *unit, ROOM_DATA *room);
void ShowRoom(UNIT_DATA *unit, ROOM_DATA *room, bool brief);
void SaveRooms(FILE *fp, ZONE_DATA *zone);
void LoadRooms(FILE *fp, ZONE_DATA *zone);

EXTRA_DATA *NewExtra(EXTRA_DATA *extra);
void DeleteExtra(EXTRA_DATA *extra);
EXIT_DATA *NewExit(EXIT_DATA *exit);
void DeleteExit(EXIT_DATA *exit);
ROOM_DATA *NewRoom(ROOM_DATA *room);
void DeleteRoom(ROOM_DATA *room);

/*******************************
 * End of prototype declartion *
 *******************************/

#endif  /* MUD_H */
