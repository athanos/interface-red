#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <dirent.h>
#include <time.h>

/* include main header file */
#include "mud.h"
#include "inform.h"
#include "roles/roles.h"
#include "skills/skills.h"
#include "stats/stats.h"

void cmd_score(UNIT_DATA *unit, char *arg) {
  text_to_unit(unit, "\033c");
  text_to_unit(unit, "^r╔══════════════════════════════════════════════════════════════════════════════╗\r\n");
  text_to_unit(unit, "^r║ ^WBIOGRAPHICAL INFO                                                            ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣦⡀     ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⡀    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿ ^CNAME ^r⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿ ^CROLE ^r⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿ ^J%-30s ^r⣿⣿⣿ ^J%-30s ^r⣿^v⣿    ^r║\r\n",
	unit->name, RoleTable[unit->role]->name);
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿ ^CGENDER ^r⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿ ^J%-10s ^r⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n",
        GetUnitGender(unit));
  text_to_unit(unit, "^r║    ^r⠈⠻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^v   ⠈⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛    ^r║\r\n");
  text_to_unit(unit, "^r║ ^WSTATS                                                                        ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣄     ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⠛⣿⠛⠛⠛⠛⠛⣿^v⡀    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿ ^CINT ^r⣿ ^CREF  ^r⣿ ^CDEX  ^r⣿ ^CTECH ^r⣿ ^CCOOL ^r⣿ ^CWILL ");
  text_to_unit(unit,                               "^r⣿ ^CLUCK ^r⣿ ^CMOVE ^r⣿ ^CBODY ^r⣿ ^CEMP^r ⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿⣿⣿⠛⠛⠛⠛⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿ ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿⣿⣿",
	unit->stat_curr[STAT_INTELLIGENCE], unit->stat_curr[STAT_REFLEXES], unit->stat_curr[STAT_DEXTERITY],
        unit->stat_curr[STAT_TECHNIQUE], unit->stat_curr[STAT_COOL], unit->stat_curr[STAT_WILLPOWER]);
  text_to_unit(unit,                               " ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿⣿⣿ ^J%2d ^r⣿^v⣿    ^r║\r\n",
	unit->stat_curr[STAT_LUCK], unit->stat_curr[STAT_MOVEMENT], unit->stat_curr[STAT_BODY], unit->stat_curr[STAT_EMPATHY]);
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿ ^CHUMANITY ^r⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿   ^J%3d    ^r⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n",
	unit->stat_curr[STAT_HUMANITY]);
  text_to_unit(unit, "^r║    ^r⠈⠻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^v   ⠈⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛    ^r║\r\n");
  text_to_unit(unit, "^r║ ^WVITALS                                                                       ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣶⣄     ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⣿⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿^v⡀    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⣿⣿ ^CHP BASE/CURRENT ^r⣿⣿⣿⣿⣿⣿ ^CSERIOUSLY WOUNDED ^r⣿⣿⣿⣿⣿⣿ ^CDEATH SAVE ^r⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⣿⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^r⣿⣿⣿    ^j%3d ^r/ ^J%3d    ^r⣿⣿⣿⣿⣿⣿        ^J%4d       ^r⣿⣿⣿⣿⣿⣿      ^J%2d    ^r⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n",
	unit->stat_base[STAT_HIT_POINTS], unit->stat_curr[STAT_HIT_POINTS], unit->stat_base[STAT_WOUND_THRESH], unit->stat_base[STAT_DEATH_SAVE]);
  text_to_unit(unit, "^r║    ^r⠈⠻⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿^v⣿    ^r║\r\n");
  text_to_unit(unit, "^r║    ^v   ⠈⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛⠛    ^r║\r\n");
  text_to_unit(unit, "^r║                                                                              ^r║\r\n");
  text_to_unit(unit, "^r╚══════════════════════════════════════════════════════════════════════════════╝\n\r");

}
