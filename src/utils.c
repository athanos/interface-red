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
#include "mud.h"
#include "help.h"
#include "roles/roles.h"
#include "skills/skills.h"

bool IsPlayer(UNIT_DATA *unit) {
  if(!unit || !unit->socket)
    return FALSE;
  return TRUE;
}

bool CanSee(UNIT_DATA *unit, UNIT_DATA *target) {
  return TRUE;
}

char *GetUnitName(UNIT_DATA *unit, UNIT_DATA *target, bool bArticle) {
  if (!unit || !target)
    return NULL;
  static char name[MAX_BUFFER];
  const char *article = "";
  snprintf(name,MAX_BUFFER,"%s%s", article, target->name);
  return name;
}

/*
 * Check to see if a given name is
 * legal, returning FALSE if it
 * fails our high standards...
 */
bool check_name(const char *name)
{
  int size, i;

  if ((size = strlen(name)) < 3 || size > 12)
    return FALSE;

  for (i = 0 ;i < size; i++)
    if (!isalpha(name[i])) return FALSE;

  return TRUE;
}

bool ShowUnit(UNIT_DATA *unit, UNIT_DATA *target, bool brief) {
  if(!target)
    return FALSE;
  else if(IsPlayer(target))
    ShowPlayer(unit, target);
  return TRUE;
}

void ShowPlayer(UNIT_DATA *unit, UNIT_DATA *target) {
  const char *heshe = HeShe[target->gender];
  bool non_binary = target->gender == GENDER_NONBINARY;
  text_to_unit(unit, "%s\r\n", GetUnitName(unit, target, TRUE));
  text_to_unit(unit, "%s %s looking good.", heshe, non_binary ? "are" : "is");
  return;
}

char *GetUnitGender(UNIT_DATA *unit) {
  char *name = NULL;
  if (unit->gender == GENDER_MALE)
    name = "Male";
  if (unit->gender == GENDER_FEMALE)
    name = "Female";
  if (unit->gender == GENDER_NONBINARY)
    name = "Nonbinary";
  return name;
}

void clear_unit(UNIT_DATA *unit)
{
  memset(unit, 0, sizeof(*unit));

  unit->name         =  NULL;
  unit->password     =  NULL;
  unit->level        =  LEVEL_PLAYER;
  unit->events       =  AllocList();
  unit->gender	     =  0;
  unit->role         =  0;
  for(int i = 1; i < MAX_STATS; i++) {
    unit->stat_base[i] = 0;
    unit->stat_curr[i] = 0;
  }
  unit->pskills	     = AllocList();
}

void free_unit(UNIT_DATA *unit)
{
  EVENT_DATA *pEvent;
  ITERATOR Iter;

  DetachFromList(unit, unit_list);

  if (unit->socket) unit->socket->unit = NULL;

  AttachIterator(&Iter, unit->events);
  while ((pEvent = (EVENT_DATA *) NextInList(&Iter)) != NULL)
    dequeue_event(pEvent);
  DetachIterator(&Iter);
  FreeList(unit->events);

  /* free allocated memory */
  free(unit->name);
  free(unit->password);
//  free(unit->room->zone->id);
  DESTROY_LIST(unit->pskills, PSKILL_DATA, DeletePSkill)
  

  PushStack(unit, unit_free);
}

void communicate(UNIT_DATA *unit, char *txt, int range)
{
  UNIT_DATA *xunit;
  ITERATOR Iter;
  char buf[MAX_BUFFER];
  char message[MAX_BUFFER];

  switch(range)
  {
    default:
      bug("Communicate: Bad Range %d.", range);
      return;
    case COMM_LOCAL:  /* everyone is in the same room for now... */
      snprintf(message, MAX_BUFFER, "%s says '%s'.\n\r", unit->name, txt);
      snprintf(buf, MAX_BUFFER, "You say '%s'.\n\r", txt);
      text_to_unit(unit, buf);
      AttachIterator(&Iter, unit_list);
      while ((xunit = (UNIT_DATA *) NextInList(&Iter)) != NULL)
      {
        if (xunit == unit) continue;
        text_to_unit(xunit, message);
      }
      DetachIterator(&Iter);
      break;
    case COMM_LOG:
      snprintf(message, MAX_BUFFER, "[LOG: %s]\n\r", txt);
      AttachIterator(&Iter, unit_list);
      while ((xunit = (UNIT_DATA *) NextInList(&Iter)) != NULL)
      {
        if (!IS_ADMIN(xunit)) continue;
        text_to_unit(xunit, message);
      }
      DetachIterator(&Iter);
      break;
  }
}

/*
 * Loading of help files, areas, etc, at boot time.
 */
void load_muddata(bool fCopyOver)
{  
  load_helps();
  LoadSkills();
  LoadZones();
  LoadRoles();
  /* copyover */
  if (fCopyOver)
    copyover_recover();
}

char *get_time()
{
  static char buf[16];
  char *strtime;
  int i;

  strtime = ctime(&current_time);
  for (i = 0; i < 15; i++)   
    buf[i] = strtime[i + 4];
  buf[15] = '\0';

  return buf;
}

/* Recover from a copyover - load players */
void copyover_recover()
{     
  UNIT_DATA *unit;
  SOCKET_DATA *dsock;
  FILE *fp;
  char name [100];
  char host[MAX_BUFFER];
  int desc;
      
  log_string("Copyover recovery initiated");
   
  if ((fp = fopen(COPYOVER_FILE, "r")) == NULL)
  {  
    log_string("Copyover file not found. Exitting.");
    exit (1);
  }
      
  /* In case something crashes - doesn't prevent reading */
  unlink(COPYOVER_FILE);
    
  for (;;)
  {  
    fscanf(fp, "%d %s %s\n", &desc, name, host);
    if (desc == -1)
      break;

    dsock = malloc(sizeof(*dsock));
    clear_socket(dsock, desc);
  
    dsock->hostname     =  strdup(host);
    AttachToList(dsock, sock_list);
 
    /* load player data */
    if ((unit = load_player(name)) != NULL)
    {
      /* attach to socket */
      unit->socket     =  dsock;
      dsock->unit    =  unit;
  
      /* attach to unit list */
      AttachToList(unit, unit_list);

      /* initialize events on the player */
      init_events_player(unit);
    }
    else /* ah bugger */
    {
      close_socket(dsock, FALSE);
      continue;
    }
   
    /* Write something, and check if it goes error-free */
    if (!text_to_socket(dsock, "\n\r <*>  And before you know it, everything has changed  <*>\n\r"))
    { 
      close_socket(dsock, FALSE);
      continue;
    }
  
    /* make sure the socket can be used */
    dsock->bust_prompt    =  TRUE;
    dsock->lookup_status  =  TSTATE_DONE;
    dsock->state          =  STATE_PLAYING;

    /* negotiate compression */
    text_to_buffer(dsock, (char *) compress_will2);
    text_to_buffer(dsock, (char *) compress_will);
  }
  fclose(fp);
}     

UNIT_DATA *check_reconnect(char *player)
{
  UNIT_DATA *unit;
  ITERATOR Iter;

  AttachIterator(&Iter, unit_list);
  while ((unit = (UNIT_DATA *) NextInList(&Iter)) != NULL)
  {
    if (!strcasecmp(unit->name, player))
    {
      if (unit->socket)
        close_socket(unit->socket, TRUE);

      break;
    }
  }
  DetachIterator(&Iter);

  return unit;
}

//int rand_number(int min, int max) {
//  if(min > max) {
//    log_string("ERROR: rand_number passed a min higher than its max.");
//    return 0;
//  }

//  return min + rand() % (max-min + 1);
//}

void DeleteUnit(UNIT_DATA *unit) {
  if(!unit)
    return;
  free_unit(unit);
  return;
}
