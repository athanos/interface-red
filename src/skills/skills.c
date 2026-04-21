/*
 * This file contains all sorts of utility functions used
 * all sorts of places in the code.
 */
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <dirent.h>
#include <time.h>

/* include main header file */
#include "../mud.h"
#include "skills.h"

LIST *skill_list = NULL;

void AddSkill(UNIT_DATA *unit, int id, int rank) {
  SKILL_DATA *skill = GetSkillByID(id);
  if (!skill)
    return;
  PSKILL_DATA *pskill = GetPSkill(unit, skill);
  int  temp_rank = 0;
//  char *name;
  if (pskill) {
    temp_rank = pskill->rank;
    pskill->name = skill->name;
    if (temp_rank >= 10) {
      return;
    }
    else
      pskill->rank++;
  }
  else {
    pskill = NewPSkill();
    pskill->skill = skill;
    pskill->rank = rank;
  }
  AttachToList(pskill, unit->pskills);
  return;
}

void cmd_skill_add (UNIT_DATA *unit, char *arg){
  int id = GetSkillID(arg);
  AddSkill(unit, id, 1);
  save_player(unit);
}

void RemoveSkill(UNIT_DATA *unit, SKILL_DATA *skill) {
  if (!skill)
    return;
  PSKILL_DATA *pskill = GetPSkill(unit, skill);
  if(!pskill)
    return;
  if(pskill->rank > 0)
    pskill->rank--;
  DetachFromList(pskill,unit->pskills);
  DeletePSkill(pskill);
  return;
}

SKILL_DATA *GetSkillByID(int id) {
  SKILL_DATA *skill = NULL;
  ITERATE_LIST(skill_list, SKILL_DATA, skill,
        if (skill->id == id)
          break; )
  return skill;
}

int GetSkillID(char *arg) {
  SKILL_DATA *skill = NULL;
  int id = 0;
  ITERATE_LIST(skill_list, SKILL_DATA, skill,
	if (!strcasecmp(skill->name, arg))
	  id = skill->id; )
  return id;
}

void LoadSkills() {
  FILE *fp = NULL;
  char *word = NULL;
  bool done = FALSE, found = TRUE;
  int id=0;
  skill_list = AllocList();
  log_string("Loading skill data");
  if(!(fp = fopen("../data/skills.db","r"))) {
    log_string("\t0 loaded");
    return;
  }
  while (!done) {
    if(!found){
      log_string("word %s not found", word);
      fclose(fp);
      abort();
    }
    found = FALSE;
    word = fread_word(fp);
    switch(word[0]) {
      default:
        log_string("word %s not found", word);
        fclose(fp);
        abort();
        break;
      case 'E':
        if (!strcasecmp(word, "EOF")) {done = TRUE; found = TRUE; break;}
        break;
      case 'I':
        READ("ID", id = fread_number(fp);
                AttachToList(LoadSkill(fp, id),skill_list);)
        break;
    }
  }
  fclose(fp);
  log_string("%d skills loaded",SizeOfList(skill_list)-1);
}

SKILL_DATA *LoadSkill (FILE *fp, int id) {
  char *word = NULL;
  bool done = FALSE, found = TRUE;
  SKILL_DATA *skill = NULL;
  skill = NewSkill();
  skill->id = id;
  while(!done) {
    if (!found) {
      log_string("word %s not found", word);
      fclose(fp);
      abort();
    }
    found = FALSE;
    word = fread_word(fp);
    switch (word[0]) {
      default:
        log_string(" switch skill word %s not found", word);
        fclose(fp);
        abort();
        break;
      case 'C':
        IREAD("COST", skill->cost);
        break;
      case 'E':
        READ("END",done = TRUE;)
      case 'N':
        SREAD("NAME", skill->name);
        break;
      case 'S':
        IREAD("SK_TYPE", skill->sk_type);
        IREAD("STAT", skill->stat);
        break;
    }
  }
  return skill;
}

void SaveSkills() {
  FILE *fp = NULL;
  SKILL_DATA *skill = NULL;
  if(!(fp = fopen("../data/skills.db", "w"))) {
    log_string("skills.db failed to load");
    return;
  }
  ITERATE_LIST(skill_list, SKILL_DATA, skill,
        fprintf(fp, "ID %d\n", skill->id);
        SaveSkill(fp,skill);
        fprintf(fp, "END\n\n");)
  fprintf(fp, "EOF\n");
  fclose(fp);
  return;
}

void SaveSkill(FILE *fp, SKILL_DATA *skill) {
  if (!skill)
    return;
  if (skill->name)
    fprintf(fp,"        NAME            %s\n",skill->name);
  if (skill->sk_type)
    fprintf(fp,"        SK_TYPE         %d\n",skill->sk_type);
  if (skill->stat)
    fprintf(fp,"        STAT            %d\n",skill->stat);
  if (skill->cost)
    fprintf(fp,"        COST            %d\n",skill->cost);
  return;
}

SKILL_DATA *NewSkill() {
  SKILL_DATA *skill = malloc(sizeof(*skill));
  return skill;
}

void DeleteSkill(SKILL_DATA *skill) {
  if(!skill)
    return;
  free(skill->name);
  free(skill);
  return;
}

PSKILL_DATA *NewPSkill () {
  PSKILL_DATA *pskill = malloc(sizeof(*pskill));
  return pskill;
}

void DeletePSkill (PSKILL_DATA *pskill) {
  if (!pskill)
    return;
  free(pskill);
  return;
}

PSKILL_DATA *GetPSkill (UNIT_DATA *unit, SKILL_DATA *skill) {
  if (!skill)
    return NULL;
  PSKILL_DATA *pskill = NULL;
  ITERATE_LIST(unit->pskills, PSKILL_DATA, pskill,
        if(pskill->skill == skill)
          break;)
  return pskill;
}

void set_rockerboy_skills (UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS, 2);
  AddSkill(unit, SKILL_BRAWLING, 6);
  AddSkill(unit, SKILL_CONCENTRATION, 2);
  AddSkill(unit, SKILL_CONVERSATION, 2);
  AddSkill(unit, SKILL_EDUCATION, 2);
  AddSkill(unit, SKILL_EVASION, 6);
  AddSkill(unit, SKILL_FIRST_AID, 6);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION, 6);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG, 2);
  AddSkill(unit, SKILL_LOCAL_EXPERT, 4);
  AddSkill(unit, SKILL_PERCEPTION, 2);
  AddSkill(unit, SKILL_PERSUASION, 6);
  AddSkill(unit, SKILL_STEALTH, 2);
  AddSkill(unit, SKILL_COMPOSITION, 6);
  AddSkill(unit, SKILL_HANDGUN, 6);
  AddSkill(unit, SKILL_MELEE_WEAPON, 6);
  AddSkill(unit, SKILL_PERSONAL_GROOMING, 4);
  AddSkill(unit, SKILL_PLAY_INSTRUMENT, 6);
  AddSkill(unit, SKILL_STREETWISE, 6);
  AddSkill(unit, SKILL_WARDROBE_STYLE, 4);
}

void set_solo_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS, 2);
  AddSkill(unit, SKILL_BRAWLING, 2);
  AddSkill(unit, SKILL_CONCENTRATION, 2);
  AddSkill(unit, SKILL_CONVERSATION, 2);
  AddSkill(unit, SKILL_EDUCATION, 2);
  AddSkill(unit, SKILL_EVASION, 6);
  AddSkill(unit, SKILL_FIRST_AID, 6);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION, 2);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG, 2);
  AddSkill(unit, SKILL_LOCAL_EXPERT, 2);
  AddSkill(unit, SKILL_PERCEPTION, 6);
  AddSkill(unit, SKILL_PERSUASION, 2);
  AddSkill(unit, SKILL_STEALTH, 2);
  AddSkill(unit, SKILL_AUTOFIRE, 6);
  AddSkill(unit, SKILL_HANDGUN, 6);
  AddSkill(unit, SKILL_INTERROGATION, 6);
  AddSkill(unit, SKILL_MELEE_WEAPON, 6);
  AddSkill(unit, SKILL_RESIST_TORTURE_DRUGS, 6);
  AddSkill(unit, SKILL_SHOULDER_ARMS, 6);
  AddSkill(unit, SKILL_TACTICS, 6);
}

void set_netrunner_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS, 2);
  AddSkill(unit, SKILL_BRAWLING, 2);
  AddSkill(unit, SKILL_CONCENTRATION, 2);
  AddSkill(unit, SKILL_CONVERSATION, 2);
  AddSkill(unit, SKILL_EDUCATION, 6);
  AddSkill(unit, SKILL_EVASION, 6);
  AddSkill(unit, SKILL_FIRST_AID, 2);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION, 2);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG, 2);
  AddSkill(unit, SKILL_LOCAL_EXPERT, 2);
  AddSkill(unit, SKILL_PERCEPTION, 2);
  AddSkill(unit, SKILL_PERSUASION, 2);
  AddSkill(unit, SKILL_STEALTH, 6);
  AddSkill(unit, SKILL_BASIC_TECH, 6);
  AddSkill(unit, SKILL_CONCEAL_REVEAL_OBJECT, 6);
  AddSkill(unit, SKILL_CRYPTOGRAPHY, 6);
  AddSkill(unit, SKILL_CYBERTECH, 6);
  AddSkill(unit, SKILL_ELECTRONICS_SECURITY_TECH, 6);
  AddSkill(unit, SKILL_HANDGUN, 6);
  AddSkill(unit, SKILL_LIBRARY_SEARCH, 6);
}

void set_tech_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS, 		2);
  AddSkill(unit, SKILL_BRAWLING, 		2);
  AddSkill(unit, SKILL_CONCENTRATION, 		2);
  AddSkill(unit, SKILL_CONVERSATION, 		2);
  AddSkill(unit, SKILL_EDUCATION, 		6);
  AddSkill(unit, SKILL_EVASION, 		6);
  AddSkill(unit, SKILL_FIRST_AID, 		6);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION, 	2);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG, 	2);
  AddSkill(unit, SKILL_LOCAL_EXPERT, 		2);
  AddSkill(unit, SKILL_PERCEPTION, 		2);
  AddSkill(unit, SKILL_PERSUASION, 		2);
  AddSkill(unit, SKILL_STEALTH, 		2);
  AddSkill(unit, SKILL_BASIC_TECH, 		6);
  AddSkill(unit, SKILL_CYBERTECH, 		6);
  AddSkill(unit, SKILL_ELECTRONICS_SECURITY_TECH,6);
  AddSkill(unit, SKILL_LAND_VEHICLE_TECH, 	6);
  AddSkill(unit, SKILL_SHOULDER_ARMS, 		6);
  AddSkill(unit, SKILL_SCIENCE, 		6);
  AddSkill(unit, SKILL_WEAPONSTECH, 		6);
}

void set_medtech_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS, 			2);
  AddSkill(unit, SKILL_BRAWLING, 			2);
  AddSkill(unit, SKILL_CONCENTRATION, 			2);
  AddSkill(unit, SKILL_CONVERSATION, 			6);
  AddSkill(unit, SKILL_EDUCATION, 			6);
  AddSkill(unit, SKILL_EVASION, 			6);
  AddSkill(unit, SKILL_FIRST_AID, 			2);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION, 		6);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG, 		2);
  AddSkill(unit, SKILL_LOCAL_EXPERT, 			2);
  AddSkill(unit, SKILL_PERCEPTION, 			2);
  AddSkill(unit, SKILL_PERSUASION, 			2);
  AddSkill(unit, SKILL_STEALTH, 			2);
  AddSkill(unit, SKILL_BASIC_TECH, 			6);
  AddSkill(unit, SKILL_CYBERTECH, 			4);
  AddSkill(unit, SKILL_DEDUCTION, 			6);
  AddSkill(unit, SKILL_PARAMEDIC, 			6);
  AddSkill(unit, SKILL_RESIST_TORTURE_DRUGS, 		4);
  AddSkill(unit, SKILL_SCIENCE, 			6);
  AddSkill(unit, SKILL_SHOULDER_ARMS, 			6);
}

void set_media_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS,                       2);
  AddSkill(unit, SKILL_BRAWLING,                        2);
  AddSkill(unit, SKILL_CONCENTRATION,                   2);
  AddSkill(unit, SKILL_CONVERSATION,                    6);
  AddSkill(unit, SKILL_EDUCATION,                       2);
  AddSkill(unit, SKILL_EVASION,                         6);
  AddSkill(unit, SKILL_FIRST_AID,                       2);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION,                6);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG,            2);
  AddSkill(unit, SKILL_LOCAL_EXPERT,                    6);
  AddSkill(unit, SKILL_PERCEPTION,                      6);
  AddSkill(unit, SKILL_PERSUASION,                      6);
  AddSkill(unit, SKILL_STEALTH,                         2);
  AddSkill(unit, SKILL_BRIBERY,	                        6);
  AddSkill(unit, SKILL_COMPOSITION,                     6);
  AddSkill(unit, SKILL_DEDUCTION,                       6);
  AddSkill(unit, SKILL_HANDGUN,                         6);
  AddSkill(unit, SKILL_LIBRARY_SEARCH,                  4);
  AddSkill(unit, SKILL_LIP_READING,                     4);
  AddSkill(unit, SKILL_PHOTOGRAPHY_FILM,                4);
}

void set_lawman_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS,                       2);
  AddSkill(unit, SKILL_BRAWLING,                        6);
  AddSkill(unit, SKILL_CONCENTRATION,                   2);
  AddSkill(unit, SKILL_CONVERSATION,                    6);
  AddSkill(unit, SKILL_EDUCATION,                       2);
  AddSkill(unit, SKILL_EVASION,                         6);
  AddSkill(unit, SKILL_FIRST_AID,                       2);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION,                2);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG,            2);
  AddSkill(unit, SKILL_LOCAL_EXPERT,                    2);
  AddSkill(unit, SKILL_PERCEPTION,                      2);
  AddSkill(unit, SKILL_PERSUASION,                      2);
  AddSkill(unit, SKILL_STEALTH,                         2);
  AddSkill(unit, SKILL_AUTOFIRE,                        6);
  AddSkill(unit, SKILL_CRIMINOLOGY,                     6);
  AddSkill(unit, SKILL_DEDUCTION,                       6);
  AddSkill(unit, SKILL_HANDGUN,                         6);
  AddSkill(unit, SKILL_INTERROGATION,                   6);
  AddSkill(unit, SKILL_SHOULDER_ARMS,                   6);
  AddSkill(unit, SKILL_TRACKING,                        6);
}

void set_exec_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS,                       2);
  AddSkill(unit, SKILL_BRAWLING,                        2);
  AddSkill(unit, SKILL_CONCENTRATION,                   2);
  AddSkill(unit, SKILL_CONVERSATION,                    6);
  AddSkill(unit, SKILL_EDUCATION,                       6);
  AddSkill(unit, SKILL_EVASION,                         6);
  AddSkill(unit, SKILL_FIRST_AID,                       2);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION,                6);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG,            2);
  AddSkill(unit, SKILL_LOCAL_EXPERT,                    2);
  AddSkill(unit, SKILL_PERCEPTION,                      2);
  AddSkill(unit, SKILL_PERSUASION,                      6);
  AddSkill(unit, SKILL_STEALTH,                         2);
  AddSkill(unit, SKILL_ACCOUNTING,                      6);
  AddSkill(unit, SKILL_BUREAUCRACY,                     6);
  AddSkill(unit, SKILL_BUSINESS,                        6);
  AddSkill(unit, SKILL_DEDUCTION,                       6);
  AddSkill(unit, SKILL_HANDGUN,                         6);
  AddSkill(unit, SKILL_LIP_READING,                     6);
  AddSkill(unit, SKILL_PERSONAL_GROOMING,               4);
}

void set_fixer_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS,                       2);
  AddSkill(unit, SKILL_BRAWLING,                        2);
  AddSkill(unit, SKILL_CONCENTRATION,                   2);
  AddSkill(unit, SKILL_CONVERSATION,                    6);
  AddSkill(unit, SKILL_EDUCATION,                       2);
  AddSkill(unit, SKILL_EVASION,                         6);
  AddSkill(unit, SKILL_FIRST_AID,                       2);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION,                6);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG,            4);
  AddSkill(unit, SKILL_LOCAL_EXPERT,                    6);
  AddSkill(unit, SKILL_PERCEPTION,                      2);
  AddSkill(unit, SKILL_PERSUASION,                      4);
  AddSkill(unit, SKILL_STEALTH,                         2);
  AddSkill(unit, SKILL_BRIBERY,                         6);
  AddSkill(unit, SKILL_BUSINESS,                        6);
  AddSkill(unit, SKILL_FORGERY,                         6);
  AddSkill(unit, SKILL_HANDGUN,                         6);
  AddSkill(unit, SKILL_PICK_LOCK,                       4);
  AddSkill(unit, SKILL_STREETWISE,                      6);
  AddSkill(unit, SKILL_TRADING,                         6);
}

void set_nomad_skills(UNIT_DATA *unit) {
  AddSkill(unit, SKILL_ATHLETICS,                       2);
  AddSkill(unit, SKILL_BRAWLING,                        6);
  AddSkill(unit, SKILL_CONCENTRATION,                   2);
  AddSkill(unit, SKILL_CONVERSATION,                    2);
  AddSkill(unit, SKILL_EDUCATION,                       2);
  AddSkill(unit, SKILL_EVASION,                         6);
  AddSkill(unit, SKILL_FIRST_AID,                       6);
  AddSkill(unit, SKILL_HUMAN_PERCEPTION,                2);
  AddSkill(unit, SKILL_LANGUAGE_STREETSLANG,            2);
  AddSkill(unit, SKILL_LOCAL_EXPERT,                    2);
  AddSkill(unit, SKILL_PERCEPTION,                      4);
  AddSkill(unit, SKILL_PERSUASION,                      2);
  AddSkill(unit, SKILL_STEALTH,                         6);
  AddSkill(unit, SKILL_ANIMAL_HANDLING,                 6);
  AddSkill(unit, SKILL_DRIVE_LAND_VEHICLE,              6);
  AddSkill(unit, SKILL_HANDGUN,                         6);
  AddSkill(unit, SKILL_MELEE_WEAPON,                    6);
  AddSkill(unit, SKILL_TRACKING,                        6);
  AddSkill(unit, SKILL_TRADING,                         6);
  AddSkill(unit, SKILL_WILDERNESS_SURVIVAL,             6);
}
