//
//
// skills.h
//
//

// skill types
#define SK_TYPE_AWARENESS     1
#define SK_TYPE_BODY          2
#define SK_TYPE_CONTROL       3
#define SK_TYPE_EDUCATION     4
#define SK_TYPE_FIGHTING      5
#define SK_TYPE_PERFORMANCE   6
#define SK_TYPE_RANGED        7
#define SK_TYPE_SOCIAL        8
#define SK_TYPE_TECHNIQUE     9
#define MAX_SK_TYPES	      10

// skill defines
#define SKILL_CONCENTRATION			1
#define SKILL_CONCEAL_REVEAL_OBJECT		2
#define SKILL_LIP_READING			3
#define SKILL_PERCEPTION			4
#define SKILL_TRACKING				5
#define SKILL_ATHLETICS				6
#define SKILL_CONTORTIONIST			7
#define SKILL_DANCE				8
#define SKILL_ENDURANCE				9
#define SKILL_RESIST_TORTURE_DRUGS		10
#define SKILL_STEALTH				11
#define SKILL_DRIVE_LAND_VEHICLE		12
#define SKILL_PILOT_AIR_VEHICLE			13
#define SKILL_PILOT_SEA_VEHICLE			14
#define SKILL_RIDING				15
#define SKILL_ACCOUNTING			16
#define SKILL_ANIMAL_HANDLING			17
#define SKILL_BUREAUCRACY			18
#define SKILL_BUSINESS				19
#define SKILL_COMPOSITION			20
#define SKILL_CRIMINOLOGY			21
#define SKILL_CRYPTOGRAPHY			22
#define SKILL_DEDUCTION				23
#define SKILL_EDUCATION				24
#define SKILL_GAMBLE				25
#define SKILL_LANGUAGE_STREETSLANG		26
#define SKILL_LANGUAGE_ENGLISH			27
#define SKILL_LANGUAGE_SPANISH			28
#define SKILL_LANGUAGE_FRENCH			29
#define SKILL_LANGUAGE_CHINESE			30
#define SKILL_LANGUAGE_GERMAN			31
#define SKILL_LANGUAGE_ITALIAN			32
#define SKILL_LANGUAGE_RUSSIAN			33
#define SKILL_LANGUAGE_ARABIC			34
#define SKILL_LANGUAGE_HINDI			35
#define SKILL_LANGUAGE_JAPANESE			36
#define SKILL_LIBRARY_SEARCH			37
#define SKILL_LOCAL_EXPERT			38
#define SKILL_SCIENCE				39
#define SKILL_TACTICS				40
#define SKILL_WILDERNESS_SURVIVAL		41
#define SKILL_BRAWLING				42
#define SKILL_EVASION				43
#define SKILL_MARTIAL_ARTS			44
#define SKILL_MELEE_WEAPON			45
#define SKILL_ACTING				46
#define SKILL_PLAY_INSTRUMENT			47
#define SKILL_ARCHERY				48
#define SKILL_AUTOFIRE				49
#define SKILL_HANDGUN				50
#define SKILL_HEAVY_WEAPONS			51
#define SKILL_SHOULDER_ARMS			52
#define SKILL_BRIBERY				53
#define SKILL_CONVERSATION			54
#define SKILL_HUMAN_PERCEPTION			55
#define SKILL_INTERROGATION			56
#define SKILL_PERSUASION			57
#define SKILL_PERSONAL_GROOMING			58
#define SKILL_STREETWISE			59
#define SKILL_TRADING				60
#define SKILL_WARDROBE_STYLE			61
#define SKILL_AIR_VEHICLE_TECH			62
#define SKILL_BASIC_TECH			63
#define SKILL_CYBERTECH				64
#define SKILL_DEMOLITIONS			65
#define SKILL_ELECTRONICS_SECURITY_TECH		66
#define SKILL_FIRST_AID				67
#define SKILL_FORGERY				68
#define SKILL_LAND_VEHICLE_TECH			69
#define SKILL_PAINT_DRAW_SCULPT			70
#define SKILL_PARAMEDIC				71
#define SKILL_PHOTOGRAPHY_FILM			72
#define SKILL_PICK_LOCK				73
#define SKILL_PICK_POCKET			74
#define SKILL_SEA_VEHICLE_TECH			75
#define SKILL_WEAPONSTECH			76
#define MAX_SKILLS				77

typedef struct  skill_data    SKILL_DATA;
typedef struct  pskill_data   PSKILL_DATA;

struct skill_data {
  int           id;
  char          *name;
  int           sk_type;
  int           stat;
  int           cost;
};

struct pskill_data {
  SKILL_DATA    *skill;
  char          *name;
  int           rank;
};

extern LIST     *skill_list;

SKILL_DATA *GetSkill (UNIT_DATA *unit, SKILL_DATA *skill);
SKILL_DATA *NewSkill ( void );
void DeletSkill (SKILL_DATA *skill);
void AddSkill(UNIT_DATA *unit, int id, int rank);
void RemoveSkill(UNIT_DATA *unit, SKILL_DATA *skill);
SKILL_DATA *GetSkillByID(int id);
void LoadSkills(void);
SKILL_DATA *LoadSkill (FILE *fp, int id);
void SaveSkills(void);
void SaveSkill(FILE *fp, SKILL_DATA *skill);
PSKILL_DATA *NewPSkill (void);
void DeletePSkill (PSKILL_DATA *pskill);
PSKILL_DATA *GetPSkill (UNIT_DATA *unit, SKILL_DATA *skill);
void set_rockerboy_skills (UNIT_DATA *unit);
void set_solo_skills (UNIT_DATA *unit);
void set_netrunner_skills (UNIT_DATA *unit);
void set_tech_skills (UNIT_DATA *unit);
void set_medtech_skills (UNIT_DATA *unit);
void set_media_skills (UNIT_DATA *unit);
void set_lawman_skills (UNIT_DATA *unit);
void set_exec_skills (UNIT_DATA *unit);
void set_fixer_skills (UNIT_DATA *unit);
void set_nomad_skills (UNIT_DATA *unit);
int GetSkillID(char *arg);
void cmd_skill_add (UNIT_DATA *unit, char *arg);
