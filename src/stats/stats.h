//
//
// stats.h
//
//

/* Stat Defines */
#define STAT_NONE               0
#define STAT_INTELLIGENCE       1
#define STAT_REFLEXES           2
#define STAT_DEXTERITY          3
#define STAT_TECHNIQUE          4
#define STAT_COOL               5
#define STAT_WILLPOWER          6
#define STAT_LUCK               7
#define STAT_MOVEMENT           8
#define STAT_BODY               9
#define STAT_EMPATHY            10
#define STAT_HIT_POINTS         11
#define STAT_WOUND_THRESH       12
#define STAT_DEATH_SAVE         13
#define STAT_HUMANITY           14
#define STAT_REPUTATION         15
//#define MAX_STATS               16

typedef struct  stat_data     STAT_DATA;
typedef struct  role_stat_data ROLE_STAT_DATA;

struct stat_data {
  int            id;
  char          *name;
  char          *abbrev;
};

struct role_stat_data {
  int   die_roll;
  int   intelligence;
  int   reflexes;
  int   dexterity;
  int   technique;
  int   cool;
  int   willpower;
  int   luck;
  int   movement;
  int   body;
  int   empathy;
};

extern const struct stat_data stat_table[];
extern const struct role_stat_data rockerboy_stat_table[];
extern const struct role_stat_data solo_stat_table[];
extern const struct role_stat_data netrunner_stat_table[];
extern const struct role_stat_data tech_stat_table[];
extern const struct role_stat_data medtech_stat_table[];
extern const struct role_stat_data media_stat_table[];
extern const struct role_stat_data lawman_stat_table[];
extern const struct role_stat_data exec_stat_table[];
extern const struct role_stat_data fixer_stat_table[];
extern const struct role_stat_data nomad_stat_table[];
void set_initial_stats(UNIT_DATA *unit);
void calculate_stats(UNIT_DATA *unit);

