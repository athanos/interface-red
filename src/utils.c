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

int next_letter_in(const char *string, char marker) {
  int i = 0;
  for(i = 0; string[i] != '\0'; i++) {
    if(string[i] == marker)
      break;
  }
  return i;
}

int next_space_in(char *string) {
  return next_letter_in(string, ' ');
}

void format_string(char **string, int max_width,
                   unsigned int maxlen, bool indent) {
  char formatted[MAX_BUFFER];
  bool needs_capital = TRUE;
  bool needs_indent  = FALSE; // no indent on the first line, unless
                              // we get the OK from the indent parameter
  int format_i = 0, string_i = 0, col = 0;

  // put in our indent
  if(indent) {
    sprintf(formatted, "   ");
    format_i += 3;
    col      += 3;

    // skip the leading spaces
    while(isspace((*string)[string_i]) && (*string)[string_i] != '\0')
      string_i++;
  }


  for(; (*string)[string_i] != '\0'; string_i++) {

    // we have to put a newline in because
    // the word won't fit on the line
    if(col + next_space_in((*string)+string_i) > max_width-2) {
      formatted[format_i] = '\r'; format_i++;
      formatted[format_i] = '\n'; format_i++;
      col = 0;
    }

    char ch = (*string)[string_i];

    // no spaces on newlines
    if(isspace(ch) && col == 0)
      continue;
    // we will do our own sentance formatting
    else if(needs_capital && isspace(ch))
      continue;
    // delete multiple spaces
    else if(isspace(ch) && format_i > 0 && isspace(formatted[format_i-1]))
      continue;
    // treat newlines as spaces (to separate words on different lines),
    // since we are creating our own newlines
    else if(ch == '\r' || ch == '\n') {
      // we've already spaced
      if(col == 0)
        continue;
      formatted[format_i] = ' ';
      col++;
    }
    // if someone is putting more than 1 sentence delimiter, we
    // need to catch it so we will still capitalize the next word
    else if(strchr("?!.", ch)) {
      needs_capital = TRUE;
      needs_indent  = TRUE;
      formatted[format_i] = ch;
      col++;
    }
    // see if we are the first letter after the end of a sentence
    else if(needs_capital) {
      // check if indenting will make it so we don't
      // have enough room to print the word. If that's the
      // case, then skip down to a new line instead
      if(col + 2 + next_space_in((*string)+string_i) > max_width-2) {
        formatted[format_i] = '\r'; format_i++;
        formatted[format_i] = '\n'; format_i++;
        col = 0;
      }
      // indent two spaces if we're not at the start of a line
      else if(needs_indent && string_i-1 >= 0 && (*string)[string_i-1] != '\n'){
        formatted[format_i] = ' '; format_i++;
        formatted[format_i] = ' '; format_i++;
        col += 2;
      }
      // capitalize the first letter on the new word
      formatted[format_i] = toupper(ch);
      needs_capital = FALSE;
      needs_indent  = FALSE;
      col++;
    }
    else {
      formatted[format_i] = ch;
      col++;
    }

    format_i++;
  }

  // tag a newline onto the end of the string if there isn't one already
  if(format_i > 0 && formatted[format_i-1] != '\n') {
    formatted[format_i++] = '\r';
    formatted[format_i++] = '\n';
  }

  formatted[format_i] = '\0';
  free(*string);
  *string = strdup(formatted);
}

//
// counts how many times ch occurs in string
//
int count_letters(const char *string, const char ch, const int strlen) {

  int i, n;
  for(i = n = 0; i < strlen; i++)
    if(string[i] == ch)
      n++;

  return n;
}

//
// Replace occurances of a with b. return how many occurances were replaced
//
int replace_string(char **string, const char *a, const char *b, bool all) {
  static char buf[MAX_BUFFER * 4];
  char *text = *string;
  int buf_i  = 0, i = 0, found = 0;
  int a_len  = strlen(a), b_len = strlen(b);
  *buf = '\0';

  for(i = 0; text[i] != '\0'; i++) {
    // we've found a match
    if(!strncmp(a, &text[i], a_len)) {
      strcpy(buf+buf_i, b);
      buf_i += b_len;
      i     += a_len - 1;

      found++;
      // print the rest, and exit
      if(!all) {
        strcpy(buf+buf_i, text+i+1);
        buf_i = strlen(buf);
        break;
      }
    }
    else {
      buf[buf_i] = text[i];
      buf_i++;
    }
  }

  buf[buf_i] = '\0';
  free(text);
  *string = strdup(buf);
  return found;
}
