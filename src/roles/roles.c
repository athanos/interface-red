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
#include "roles.h"

ROLE_DATA *RoleTable[MAX_ROLES];

void LoadRoles(void) {
  FILE *fp = NULL;
  char *word = NULL;
  bool done = FALSE, found = TRUE;
  int id = 0;
  for(int i = 0; i < MAX_ROLES; i++) {
    RoleTable[i] = NULL;
  }
  log_string("Loading Roles...");
  if(!(fp = fopen("../data/roles.db", "r"))) {
    log_string("     0 loaded.");
    return;
  }
  while (!done) {
    if (!found) {READ_ERROR}
    found = FALSE;
    word = ReadWord(fp);
    switch(word[0]) {
      default:
	READ_ERROR
	break;
      case 'D':
	SREAD("DESC", RoleTable[id]->desc)
	break;
      case 'E':
	READ(FILE_TERMINATOR, done = TRUE;)
	READ("END",id = 0;)
	break;
      case 'I':
	READ("ID",
		id = ReadNumber(fp);
		if(id < 0 || id >=MAX_ROLES) {
		  log_string("     ID %d invalid", id);
		  abort();
		}
		if(RoleTable[id]) {
		  log_string("     ID %d is a duplicate", id);
		  abort();
		}
		RoleTable[id] = NewRole(); )
	break;
      case 'N':
	SREAD("NAME", RoleTable[id]->name);
	break;
    }
  }
  fclose(fp);
  log_string("     %d Loaded", MAX_ROLES - 1);
  return;
}

ROLE_DATA *NewRole (void) {
  ROLE_DATA *role = calloc(1,sizeof(*role));
  return role;
}

void DeleteRole(ROLE_DATA *role) {
  if(!role)
    return;
  free(role->name);
  free(role->desc);
  free(role);
}
