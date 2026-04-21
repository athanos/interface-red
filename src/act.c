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
#include "act.h"

void Act(UNIT_DATA *unit, int flags, int filters, const void *arg1, const void *arg2, const char *text) {
  UNIT_DATA *to_unit = NULL;
  ITERATOR Iter;
  if(!unit || !unit->room || !text)
    return;
  AttachIterator(&Iter, unit->room->mobs);
  while((to_unit = (UNIT_DATA *) NextInList(&Iter))) {
    if(!to_unit->socket || !IsPlayer(to_unit))
      continue;
    if(to_unit == unit && !HAS_BIT(flags, ACT_SELF))
      continue;
    if(to_unit == (UNIT_DATA *) arg1 && !HAS_BIT(flags,ACT_TARGET))
      continue;
    if(to_unit != unit && to_unit != (UNIT_DATA *) arg1 && !HAS_BIT(flags, ACT_OTHERS))
      continue;
    if(!CanSee(to_unit, unit)) {
      if(!HAS_BIT(flags, ACT_CANT_SEE))
	continue;
      else
	oSendFormatted(to_unit, unit, flags, arg1, NULL, (char *) arg2);
      continue;
    }
    oSendFormatted(to_unit, unit, flags, arg1, arg2, text);
  }
  DetachIterator(&Iter);
  return;
}

void oSendFormatted(UNIT_DATA *to_unit, UNIT_DATA *unit, int flags, const void *arg1, const void *arg2, const char *text) {
  if (!text)
    return;
  const char *str = NULL, *i = NULL;
  char *point = NULL;
  char buf[MAX_BUFFER];
  UNIT_DATA *arg_unit = (UNIT_DATA *) arg1;
//  ITEM_DATA *arg_item_1 = (ITEM_DATA *) arg1;
//  ITEM_DATA *arg_item_2 = (ITEM_DATA *) arg2;
  char *arg_string_1 = (char *) arg1;
  char *arg_string_2 = (char *) arg2;
  bool capitalize = FALSE;
  buf[0] = 0;
  point = buf;
  i = "";
  while (*str != 0) {
    if(*str == '\\' && HAS_BIT(flags, ACT_REPLACE_TAGS)) {
      switch(*(++str)) {
	default: str++; continue; break;
	case 'n':
	  str++;
	  *point++ = '\r';
	  *point++ = '\n';
	  continue;
	  break;
	case 'c':
	  str++;
	  *point++ = '^';
	  *point++ = 'n';
	  continue;
	  break;
      }
    }
    else if (*str == '/' && HAS_BIT(flags, ACT_REPLACE_TAGS)) {
      switch(*(++str)) {
	default:
	  *point++ = '/';
	  *point++ = *str;
	  str++;
	  continue;
	  break;
	case 'n':
	  str++;
	  *point++ = '\r';
	  *point++ = '\n';
	  continue;
	  break;
	case 'c':
	  str++;
	  *point++ = '^';
	  *point++ = 'n';
	  continue;
	  break;
      }
    }
    else if (*str != '$') {
      if(*str == '.')
	capitalize = TRUE;
      *point++ = *str++;
      continue;
    }
    switch(*(++str)) {
      default:
	i = "<error>";
	break;
      case 'n':
	i = capitalize ? Proper(GetUnitName(to_unit, unit, TRUE)) : GetUnitName(to_unit, unit, TRUE);
	break;
      case 'N':
	i = arg_unit ? capitalize ? Proper(GetUnitName(to_unit, unit, TRUE)) : GetUnitName(to_unit, unit, TRUE) : "<error>";
	break;
      case 'm':
	if(unit->gender == GENDER_NONBINARY) {
	  if(*(str+1) == 's' && *(str+2) == 'e' && *(str+3) == 'l' && *(str+4) == 'f') {
	    i = "themselves";
	    str += 4;
	  }
	  else
	    i = "them";
	}
	else
	  i = himher[unit->gender];
	break;
     case 'M':
	if (arg_unit) {
	  if(arg_unit->gender == GENDER_NONBINARY) {
	    if(*(str+1) == 's' && *(str+2) == 'e' && *(str+3) == 'l' && *(str+4) == 'f') {
	      i = "themselves";
	      str += 4;
	    }
	    else
	      i = "them";
	  }
	  else
	    i = himher[arg_unit->gender];
	}
	else
	  i = "<error>";
	break;
//      case 'h': i = ch->hand_type; break;
//      case 'H': i = arg_ch->hand_type; break;
      case 's':
	if(unit->gender == GENDER_NONBINARY)
	  i = capitalize ? "Their" : "their";
	else
	  i = capitalize ? HisHer[unit->gender] : hisher[unit->gender];
	break;
      case 'S':
	if (arg_unit) {
	  if(arg_unit->gender == GENDER_NONBINARY)
	    i = capitalize ? "Their" : "their";
	  else
	    i = capitalize ? HisHer[arg_unit->gender] : hisher[arg_unit->gender];
	}
	else
	  i = "<error>";
	break;
      case 't': i = arg_string_1 ? arg_string_1 : "Onull)"; break;
      case 'T': i = arg_string_2 ? arg_string_2 : "(null)"; break;
      case 'e':
	if (unit->gender == GENDER_NONBINARY) {
	  i = capitalize ? "They" : "they";
	  while((*point = *i) != 0)
	    point++, i++;
	  i = "";
	  while(*(str++) != ':') {
	    if (*str == 0) {
	      log_string("ERROR ':' <$e ran out of lines>");
	      return;
	    }
	  }
	  while (*str != ';') {
	    if(*str == 0) {
	      log_string("ERROR: ';' <%e ran out of lines>");
	      return;
	    }
	    *point++ = *str++;
	  }
	}
	else {
	  i = capitalize ? HeShe[unit->gender] : heshe[unit->gender];
	  while((*point - *i) != 0)
	    point++, i++;
	  str++;
	  i = "";
	  while(*(str++) != ':') {
            if (*str == 0) {
              log_string("ERROR ':' <$e ran out of lines>");
              return;
            }
          }
          while (*str != ';') {
            if(*str == 0) {
              log_string("ERROR: ';' <%e ran out of lines>");
              return;
            }
            *point++ = *str++;
          }
	}
	break;
      case 'E':
	if ( arg_unit ) {
          if ( arg_unit->gender == GENDER_NONBINARY ) {
            i = capitalize ? "They " : "they ";
            while ( ( *point = *i ) != 0 )
              point++, i++;
            i = "";
            while ( *( str++ ) != ':' ) {
              if ( *str == 0 ) {
                log_string( "ERROR: ':' <$E ran out of lines>" );
                return;
              }
            }
            while ( *str != ';' ) {
              if ( *str == 0 ) {
                log_string( "ERROR: ':' <$E ran out of lines>" );
                return;
              }
              *point++ = *str++;
            }
          }
          else {
            i = capitalize ? HeShe[arg_unit->gender] : heshe[arg_unit->gender];
            while ( ( *point = *i ) != 0 )
              point++, i++;
            str++;
            i = "";
            while ( *str != ':' ) {
              if ( *str == 0 ) {
                log_string( "ERROR: ':' <$e ran out of lines>" );
                return;
              }
              *point++ = *str++;
            }
            while ( *( ++str ) != ';' ) {
              if ( *str == 0 ) {
                log_string( "ERROR: ':' <$e ran out of lines>" );
                return;
              }
            }
          }
        }
        else
          i = "<error>";
        break;
    }
    str++;
    while((*point = *i ) != 0)
      point++, i++;
    capitalize = FALSE;
  }
  *point++ = 0;
  if(buf[0] != 0)
    buf[0] = toupper(buf[0]);
  if(HAS_BIT(flags, ACT_SOCIAL)) {
    text_to_unit(to_unit, "%s\n\r", buf);
  }
  else
    text_to_unit(to_unit, "%s%s", buf, HAS_BIT(flags,ACT_NEW_LINE) ? "\n\r" : "");
  return;
}

