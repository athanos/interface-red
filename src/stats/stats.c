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
#include "stats.h"
#include "../roles/roles.h"
#include "../skills/skills.h"

//Stat Table
const struct stat_data stat_table[] = {
// (stat num, stat name, stat_abbrev)
  {STAT_NONE,		"None",			"None"},
  {STAT_INTELLIGENCE,	"Intelligence",		"INT"},
  {STAT_WILLPOWER,	"Willpower",		"WILL"},
  {STAT_COOL,		"Cool",			"COOL"},
  {STAT_EMPATHY,	"Empathy",		"EMO"},
  {STAT_TECHNIQUE,	"Technique",		"TECH"},
  {STAT_REFLEXES,	"Reflexes",		"REF"},
  {STAT_LUCK,		"Luck",			"LUCK"},
  {STAT_BODY,		"Body",			"BODY"},
  {STAT_DEXTERITY,	"Dexterity",		"DEX"},
  {STAT_MOVEMENT,	"Movement",		"MOVE"},
  {STAT_HIT_POINTS,	"Hit Points",		"HP"},
  {STAT_WOUND_THRESH,	"Wound Threshold",	"WT"},
  {STAT_DEATH_SAVE,	"Death Save",		"DS"},
  {STAT_HUMANITY,	"Humanity",		"HUM"},
  {STAT_REPUTATION,	"Reputation",		"REP"},
  { 0 }
};

const struct role_stat_data rockerboy_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,7,6,6,5,6,8,7,7,3,8},
  { 2,3,7,7,7,7,6,7,7,5,8},
  { 3,4,5,7,7,6,6,7,7,5,8},
  { 4,4,5,7,7,6,8,7,6,3,8},
  { 5,3,7,7,7,6,8,6,5,4,7},
  { 6,5,6,7,5,7,8,5,7,3,7},
  { 7,5,6,6,7,7,8,7,6,3,6},
  { 8,5,7,7,5,6,6,6,6,4,8},
  { 9,2,5,5,6,7,8,7,5,5,7},
  {10,4,5,6,5,8,8,7,6,4,7},
  { 0 }
};

const struct role_stat_data solo_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,6,7,7,3,8,6,5,5,6,5},
  { 2,7,8,6,3,6,6,7,5,6,6},
  { 3,5,8,7,4,7,7,6,7,8,5},
  { 4,5,8,6,4,6,7,6,5,7,6},
  { 5,6,6,7,5,7,6,7,6,8,4},
  { 6,7,7,6,5,7,6,6,7,7,5},
  { 7,7,7,6,5,6,7,7,6,6,6},
  { 8,7,8,7,5,6,6,5,6,8,4},
  { 9,7,7,6,4,6,6,6,5,6,5},
  {10,6,6,8,5,6,6,5,6,6,5},
  { 0 }
};

const struct role_stat_data netrunner_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,5,8,7,7,7,4,8,7,7,4},
  { 2,5,6,7,5,8,3,8,7,5,5},
  { 3,5,6,8,6,6,4,7,6,7,4},
  { 4,5,7,7,7,7,5,8,6,5,5},
  { 5,5,8,8,5,7,3,7,5,5,6},
  { 6,6,6,6,7,8,4,7,7,7,6},
  { 7,6,6,6,7,6,5,7,7,7,6},
  { 8,5,7,8,6,8,4,8,5,7,4},
  { 9,7,6,7,7,6,3,6,5,6,5},
  {10,7,8,6,6,6,4,7,7,5,6},
  { 0 }
};

const struct role_stat_data tech_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,6,7,7,8,4,4,5,5,7,6},
  { 2,7,6,6,7,5,3,7,7,5,5},
  { 3,8,6,5,7,5,4,7,7,5,7},
  { 4,7,8,7,8,4,4,6,5,6,7},
  { 5,6,6,7,6,4,3,7,7,6,6},
  { 6,8,7,5,6,3,3,7,6,6,7},
  { 7,8,6,7,8,4,4,7,6,7,6},
  { 8,8,8,7,8,5,4,6,5,6,6},
  { 9,6,6,7,8,4,4,5,7,7,7},
  {10,8,8,5,6,4,4,6,5,6,6},
  { 0 }
};

const struct role_stat_data medtech_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,7,5,6,7,5,3,8,5,5,7},
  { 2,6,7,7,7,4,4,6,7,7,7},
  { 3,6,5,5,8,5,3,8,5,7,8},
  { 4,8,7,6,8,3,5,6,6,5,7},
  { 5,6,7,5,7,5,5,8,7,6,8},
  { 6,8,5,5,8,5,5,6,6,5,6},
  { 7,8,6,5,8,5,4,8,5,7,7},
  { 8,6,5,7,7,3,5,8,5,5,8},
  { 9,6,6,7,7,5,4,6,6,5,6},
  {10,8,7,6,6,3,4,8,7,6,7},
  { 0 }
};

const struct role_stat_data media_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,6,6,5,5,8,7,5,7,5,7},
  { 2,8,7,7,3,6,6,6,5,6,8},
  { 3,6,7,7,5,6,8,5,5,5,7},
  { 4,6,5,7,5,6,7,5,5,6,6},
  { 5,6,6,7,4,8,7,6,7,5,8},
  { 6,7,5,5,4,8,7,6,7,5,8},
  { 7,8,5,6,3,7,6,6,5,6,7},
  { 8,6,5,6,5,6,8,6,6,7,8},
  { 9,7,7,5,4,6,7,6,5,6,7},
  {10,7,6,6,3,7,6,7,6,7,6},
  { 0 }
};

const struct role_stat_data lawman_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,5,6,7,5,7,8,5,6,5,6},
  { 2,6,6,6,5,6,8,5,7,5,5},
  { 3,5,7,7,7,6,7,5,5,7,6},
  { 4,6,6,7,6,6,8,5,7,7,6},
  { 5,6,6,7,6,7,7,6,5,5,6},
  { 6,7,6,5,5,7,8,5,6,7,4},
  { 7,7,8,7,5,6,8,7,6,5,4},
  { 8,5,6,6,5,6,8,5,7,6,4},
  { 9,7,7,5,5,7,7,6,5,5,6},
  {10,6,6,5,6,8,7,5,7,6,6},
  { 0 }
};

const struct role_stat_data exec_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,8,5,7,4,6,5,8,5,5,8},
  { 2,8,5,5,5,6,7,8,7,5,7},
  { 3,6,6,6,4,5,6,8,6,3,8},
  { 4,7,7,5,5,7,6,7,7,5,8},
  { 5,8,6,6,3,6,5,8,7,5,6},
  { 6,8,7,5,5,6,7,7,5,3,6},
  { 7,6,6,7,5,8,7,6,7,4,6},
  { 8,6,7,7,3,7,5,7,5,5,7},
  { 9,7,6,7,5,7,5,7,6,5,5},
  {10,7,7,5,5,8,6,6,7,4,7},
  { 0 }
};

const struct role_stat_data fixer_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,8,5,7,4,6,5,8,5,5,8},
  { 2,8,5,5,5,6,7,8,7,5,7},
  { 3,6,6,6,4,5,6,8,6,3,8},
  { 4,7,7,5,5,7,6,7,7,5,8},
  { 5,8,6,6,3,6,5,8,7,5,6},
  { 6,8,7,5,5,6,7,7,5,3,6},
  { 7,8,6,6,5,6,5,6,7,5,8},
  { 8,6,6,7,4,7,6,7,7,4,7},
  { 9,8,7,7,5,5,5,7,6,5,7},
  {10,6,5,6,5,5,6,8,6,4,7},
  { 0 }
};

const struct role_stat_data nomad_stat_table [] = {
  //die roll, int, ref, dex, tech, cool, will, luck, move, body, emp
  { 0,0,0,0,0,0,0,0,0,0,0},
  { 1,6,6,8,3,6,7,6,6,6,4},
  { 2,5,7,6,5,8,8,8,7,5,4},
  { 3,5,8,6,3,8,7,6,5,6,5},
  { 4,5,8,7,4,8,6,7,7,7,5},
  { 5,6,6,6,3,6,7,6,7,7,4},
  { 6,7,6,8,4,6,7,6,5,6,5},
  { 7,6,7,8,4,6,6,7,5,7,5},
  { 8,5,7,8,3,8,6,7,5,5,5},
  { 9,6,7,6,4,8,6,6,6,6,6},
  {10,5,6,7,4,7,8,7,7,7,4},
  { 0 }
};

void set_initial_stats(UNIT_DATA *unit) {
  int i;
  if(unit->role == ROLE_ROCKERBOY) {
    unit->stat_base[1]  = rockerboy_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = rockerboy_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = rockerboy_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = rockerboy_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = rockerboy_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = rockerboy_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = rockerboy_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = rockerboy_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = rockerboy_stat_table[dice(1,10)].body;
    unit->stat_base[10] = rockerboy_stat_table[dice(1,10)].empathy;
    set_rockerboy_skills(unit);
  }
  else if(unit->role == ROLE_SOLO) {
    unit->stat_base[1]  = solo_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = solo_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = solo_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = solo_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = solo_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = solo_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = solo_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = solo_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = solo_stat_table[dice(1,10)].body;
    unit->stat_base[10] = solo_stat_table[dice(1,10)].empathy;
    set_solo_skills(unit);
  }
  else if(unit->role == ROLE_NETRUNNER) {
    unit->stat_base[1]  = netrunner_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = netrunner_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = netrunner_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = netrunner_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = netrunner_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = netrunner_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = netrunner_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = netrunner_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = netrunner_stat_table[dice(1,10)].body;
    unit->stat_base[10] = netrunner_stat_table[dice(1,10)].empathy;
    set_netrunner_skills(unit);
  }
  else if(unit->role == ROLE_TECH) {
    unit->stat_base[1]  = tech_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = tech_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = tech_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = tech_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = tech_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = tech_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = tech_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = tech_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = tech_stat_table[dice(1,10)].body;
    unit->stat_base[10] = tech_stat_table[dice(1,10)].empathy;
    set_tech_skills(unit);
  }
  else if(unit->role == ROLE_MEDTECH) {
    unit->stat_base[1]  = medtech_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = medtech_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = medtech_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = medtech_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = medtech_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = medtech_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = medtech_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = medtech_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = medtech_stat_table[dice(1,10)].body;
    unit->stat_base[10] = medtech_stat_table[dice(1,10)].empathy;
    set_medtech_skills(unit);
  }
  else if(unit->role == ROLE_MEDIA) {
    unit->stat_base[1]  = media_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = media_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = media_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = media_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = media_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = media_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = media_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = media_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = media_stat_table[dice(1,10)].body;
    unit->stat_base[10] = media_stat_table[dice(1,10)].empathy;
    set_media_skills(unit);
  }
  else if(unit->role == ROLE_LAWMAN) {
    unit->stat_base[1]  = lawman_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = lawman_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = lawman_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = lawman_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = lawman_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = lawman_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = lawman_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = lawman_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = lawman_stat_table[dice(1,10)].body;
    unit->stat_base[10] = lawman_stat_table[dice(1,10)].empathy;
    set_lawman_skills(unit);
  }
  else if(unit->role == ROLE_EXEC) {
    unit->stat_base[1]  = exec_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = exec_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = exec_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = exec_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = exec_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = exec_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = exec_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = exec_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = exec_stat_table[dice(1,10)].body;
    unit->stat_base[10] = exec_stat_table[dice(1,10)].empathy;
    set_exec_skills(unit);
  }
  else if(unit->role == ROLE_FIXER) {
    unit->stat_base[1]  = fixer_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = fixer_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = fixer_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = fixer_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = fixer_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = fixer_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = fixer_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = fixer_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = fixer_stat_table[dice(1,10)].body;
    unit->stat_base[10] = fixer_stat_table[dice(1,10)].empathy;
    set_fixer_skills(unit);
  }
  else if(unit->role == ROLE_NOMAD) {
    unit->stat_base[1]  = nomad_stat_table[dice(1,10)].intelligence;
    unit->stat_base[2]  = nomad_stat_table[dice(1,10)].reflexes;
    unit->stat_base[3]  = nomad_stat_table[dice(1,10)].dexterity;
    unit->stat_base[4]  = nomad_stat_table[dice(1,10)].technique;
    unit->stat_base[5]  = nomad_stat_table[dice(1,10)].cool;
    unit->stat_base[6]  = nomad_stat_table[dice(1,10)].willpower;
    unit->stat_base[7]  = nomad_stat_table[dice(1,10)].luck;
    unit->stat_base[8]  = nomad_stat_table[dice(1,10)].movement;
    unit->stat_base[9]  = nomad_stat_table[dice(1,10)].body;
    unit->stat_base[10] = nomad_stat_table[dice(1,10)].empathy;
    set_nomad_skills(unit);
  }
  else {
    for(i=1; i < 11; i++) {
      unit->stat_base[i] = 6;
    }
  }
  for(i=1;i<11;i++) {
    unit->stat_curr[i] = unit->stat_base[i];
  }
  unit->stat_base[STAT_HIT_POINTS] = 10 + (5*((unit->stat_base[STAT_BODY] + unit->stat_base[STAT_WILLPOWER])/2));
  unit->stat_curr[STAT_HIT_POINTS] = unit->stat_base[STAT_HIT_POINTS];
  unit->stat_base[STAT_HUMANITY] = 10 * unit->stat_base[STAT_EMPATHY];
  unit->stat_curr[STAT_HUMANITY] = unit->stat_base[STAT_HUMANITY];
  unit->stat_base[STAT_WOUND_THRESH] = unit->stat_base[STAT_HIT_POINTS] / 2;
  unit->stat_curr[STAT_WOUND_THRESH] = unit->stat_base[STAT_WOUND_THRESH];
  unit->stat_base[STAT_DEATH_SAVE] = unit->stat_base[STAT_BODY];
  unit->stat_curr[STAT_DEATH_SAVE] = unit->stat_base[STAT_BODY];
  return;
}

void calculate_stats(UNIT_DATA *unit) {
  unit->stat_base[STAT_HIT_POINTS] = 10 + (5*((unit->stat_base[STAT_BODY] + unit->stat_base[STAT_WILLPOWER])/2));
  unit->stat_curr[STAT_HIT_POINTS] = unit->stat_base[STAT_HIT_POINTS];
  unit->stat_base[STAT_HUMANITY] = 10 * unit->stat_base[STAT_EMPATHY];
  unit->stat_curr[STAT_HUMANITY] = unit->stat_base[STAT_HUMANITY];
  unit->stat_base[STAT_WOUND_THRESH] = unit->stat_base[STAT_HIT_POINTS] / 2;
  unit->stat_curr[STAT_WOUND_THRESH] = unit->stat_base[STAT_WOUND_THRESH];
  unit->stat_base[STAT_DEATH_SAVE] = unit->stat_base[STAT_BODY];
  unit->stat_curr[STAT_DEATH_SAVE] = unit->stat_base[STAT_BODY];
  return;
}
