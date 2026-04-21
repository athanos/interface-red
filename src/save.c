#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* main header file */
#include "mud.h"
#include "skills/skills.h"

void save_pfile           ( UNIT_DATA *unit );
void save_profile         ( UNIT_DATA *unit );

void save_player(UNIT_DATA *unit)
{
  if (!unit) return;

  save_pfile(unit);      /* saves the actual player data */
  save_profile(unit);    /* saves the players profile    */
}

void save_pfile(UNIT_DATA *unit)
{
  char pName[MAX_BUFFER];
  char pfile[MAX_BUFFER];
  FILE *fp;
  int size, i;

  pName[0] = toupper(unit->name[0]);
  size = strlen(unit->name);
  for (i = 1; i < size && i < MAX_BUFFER - 1; i++)
    pName[i] = tolower(unit->name[i]);
  pName[i] = '\0';

  /* open the pfile so we can write to it */
  snprintf(pfile, MAX_BUFFER, "../players/%s.pfile", pName);
  if ((fp = fopen(pfile, "w")) == NULL)
  {
    bug("Unable to write to %s's pfile", unit->name);
    return;
  }

  fprintf( fp, "NAME %s\n", unit->name);
  fprintf( fp, "LEVEL %d\n", unit->level);
  fprintf( fp, "PASSWORD %s\n", unit->password);
  fprintf( fp, "ROOM %d %s\n", unit->room->id, unit->room->zone->id);
  fprintf( fp, "GENDER %d\n", unit->gender);
  fprintf( fp, "ROLE %d\n", unit->role);

  fprintf( fp, "STAT_BASE");
    for(i=1; i < MAX_STATS; i++) {
      fprintf( fp, " %d", unit->stat_base[i]);
    }
    fprintf( fp, "\n");
  fprintf( fp, "STAT_CURR");
    for(i=1; i < MAX_STATS; i++) {
      fprintf( fp, " %d", unit->stat_curr[i]);
    }
    fprintf( fp, "\n");

  PSKILL_DATA *pskill = NULL;
  ITERATE_LIST(unit->pskills, PSKILL_DATA, pskill,
	fprintf(fp, "PSKILL %d %s~ %d\n", pskill->skill->id, pskill->skill->name, pskill->rank);)
  /* dump the players data into the file */
//  fprintf(fp, "Name            %s~\n", unit->name);
//  fprintf(fp, "Level           %d\n",  unit->level);
//  fprintf(fp, "Password        %s~\n", unit->password);

  /* terminate the file */
  fprintf(fp, "%s\n", FILE_TERMINATOR);
  fclose(fp);
}

UNIT_DATA *load_player(char *player)
{
  FILE *fp;
  UNIT_DATA *unit = NULL;
  char pfile[MAX_BUFFER];
  char pName[MAX_BUFFER];
  char *word;
  bool done = FALSE, found;
  int i, size;

  pName[0] = toupper(player[0]);
  size = strlen(player);
  for (i = 1; i < size && i < MAX_BUFFER - 1; i++)
    pName[i] = tolower(player[i]);
  pName[i] = '\0';

  /* open the pfile so we can write to it */
  snprintf(pfile, MAX_BUFFER, "../players/%s.pfile", pName);     
  if ((fp = fopen(pfile, "r")) == NULL)
    return NULL;

  /* create new unit data */
  if (StackSize(unit_free) <= 0)
  {
    if ((unit = malloc(sizeof(*unit))) == NULL)
    {
      bug("Load_player: Cannot allocate memory.");
      abort();
    }
  }
  else
  {
    unit = (UNIT_DATA *) PopStack(unit_free);
  }
  clear_unit(unit);

  /* load data */
  word = fread_word(fp);
  while (!done)
  {
    found = FALSE;
    switch (word[0])
    {
      case 'E':
        if (!strcasecmp(word, "EOF")) {done = TRUE; found = TRUE; break;}
        break;
      case 'G':
	IREAD( "GENDER", unit->gender);
	break;
      case 'L':
        IREAD( "LEVEL",     unit->level     );
        break;
      case 'N':
        SREAD( "NAME",      unit->name      );
        break;
      case 'P':
        SREAD( "PASSWORD",  unit->password  );
	READ("PSKILL",
		PSKILL_DATA *pskill = NewPSkill();
		pskill->skill = GetSkillByID(fread_number(fp));
		pskill->name = fread_string(fp);
		pskill->rank = fread_number(fp);
		AttachToList(pskill, unit->pskills);)
        break;
      case 'R':
	READ( "ROOM",
		ZONE_DATA *zone = NULL;
                int room_id = ReadNumber(fp);
                char *zone_name = ReadLine(fp);
                if((zone = GetZone(zone_name)))
                  unit->room = zone->room[room_id];
                else {
                  zone = GetZone("arcanum");
                  unit->room = zone->room[0];
                }
                free(zone_name);)
	IREAD( "ROLE", unit->role);
	break;
      case 'S':
	READ( "STAT_BASE",
		for (i=1; i < MAX_STATS; i++) {
		  unit->stat_base[i] = ReadNumber(fp);
		})
	READ( "STAT_CURR",
                for (i=1; i < MAX_STATS; i++) {
                  unit->stat_curr[i] = ReadNumber(fp);
                })
	break;
    }
    if (!found)
    {
      bug("Load_player: unexpected '%s' in %s's pfile.", word, player);
      free_unit(unit);
      return NULL;
    }

    /* read one more */
    if (!done) word = fread_word(fp);
  }

  fclose(fp);
  return unit;
}

/*
 * This function loads a players profile, and stores
 * it in a unit_data... DO NOT USE THIS DATA FOR
 * ANYTHING BUT CHECKING PASSWORDS OR SIMILAR.
 */
UNIT_DATA *load_profile(char *player)
{
  FILE *fp;
  UNIT_DATA *unit = NULL;
  char pfile[MAX_BUFFER];
  char pName[MAX_BUFFER];
  char *word;
  bool done = FALSE, found;
  int i, size;

  pName[0] = toupper(player[0]);
  size = strlen(player);
  for (i = 1; i < size && i < MAX_BUFFER - 1; i++)
    pName[i] = tolower(player[i]);
  pName[i] = '\0';

  /* open the pfile so we can write to it */
  snprintf(pfile, MAX_BUFFER, "../players/%s.profile", pName);
  if ((fp = fopen(pfile, "r")) == NULL)
    return NULL;

  /* create new unit data */
  if (StackSize(unit_free) <= 0)
  {
    if ((unit = malloc(sizeof(*unit))) == NULL)
    {
      bug("Load_profile: Cannot allocate memory.");
      abort();
    }
  }
  else
  {
    unit = (UNIT_DATA *) PopStack(unit_free);
  }
  clear_unit(unit);

  /* load data */
  word = fread_word(fp);
  while (!done)
  {
    found = FALSE;
    switch (word[0])
    {
      case 'E':
        if (!strcasecmp(word, "EOF")) {done = TRUE; found = TRUE; break;}
        break;
      case 'N':
        SREAD( "NAME",      unit->name      );
        break;
      case 'P':
        SREAD( "PASSWORD",  unit->password  );
        break;
    }
    if (!found)
    {
      bug("Load_player: unexpected '%s' in %s's pfile.", word, player);
      free_unit(unit);
      return NULL;
    }

    /* read one more */
    if (!done) word = fread_word(fp);
  }

  fclose(fp);
  return unit;
}


/*
 * This file stores only data vital to load
 * the character, and check for things like
 * password and other such data.
 */
void save_profile(UNIT_DATA *unit)
{
  char pfile[MAX_BUFFER];
  char pName[MAX_BUFFER];
  FILE *fp;
  int size, i;
  
  pName[0] = toupper(unit->name[0]);
  size = strlen(unit->name);
  for (i = 1; i < size && i < MAX_BUFFER - 1; i++)
    pName[i] = tolower(unit->name[i]);
  pName[i] = '\0';
  
  /* open the pfile so we can write to it */
  snprintf(pfile, MAX_BUFFER, "../players/%s.profile", pName);
  if ((fp = fopen(pfile, "w")) == NULL)
  {
    bug("Unable to write to %s's pfile", unit->name);
    return;
  }

  /* dump the players data into the file */
  fprintf(fp, "NAME           %s\n", unit->name);
  fprintf(fp, "PASSWORD       %s\n", unit->password);

  /* terminate the file */
  fprintf(fp, "%s\n", FILE_TERMINATOR);
  fclose(fp);
}
