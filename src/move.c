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
#include "move.h"

void AttachUnitToRoom (UNIT_DATA *unit, ROOM_DATA *room) {
  if (unit->room) {
    DetachUnitFromRoom(unit);
  }
  unit->room = room;
  AttachToList(unit, unit->room->mobs);
  if (IsPlayer(unit)) {
    unit->room->players++;
  }
  return;
}

void DetachUnitFromRoom(UNIT_DATA *unit) {
  if (!unit->room)
    return;
  if(IsPlayer(unit))
    unit->room->players--;
  DetachFromList(unit, unit->room->mobs);
  unit->room = NULL;
  return;
}

void move(UNIT_DATA *unit, ROOM_DATA *room, int dir) {
  char buf[MAX_BUFFER];
  EXIT_DATA *exit = NULL;
  UNIT_DATA *target = NULL;
  ITERATOR Iter;

  if(!room) {
    if(!unit->room) {
      return;
    }
    if(HAS_BIT(unit->room->exit[dir]->temp_flags, 1 << EXIT_FLAG_CLOSED)) {
      if(HAS_BIT(unit->room->exit[dir]->temp_flags, 1 << EXIT_FLAG_SECRET)) {
	text_to_unit(unit, "No exit found\n\r");
      }
      else {
	text_to_unit(unit, "The %s %s is closed.\r\n", unit->room->exit[dir]->desc ? unit->room->exit[dir]->desc : "way", DirTo[dir]);
      }
      return;
    }
    text_to_unit(unit, "You cannot move that way.\n\r");
  }

  AttachIterator(&Iter, unit->room->mobs);
  while((target = (UNIT_DATA *) NextInList(&Iter))) {
    if(target == unit) {
      continue;
    }
    text_to_unit(target, "%s leaves %s.\n\r", unit->name, DirTo[dir]);
  }


  DetachUnitFromRoom(unit);
  AttachUnitToRoom(unit, room);

  AttachIterator(&Iter, room->mobs);
  while((target = (UNIT_DATA *) NextInList(&Iter))) {
    if(target == unit) {
      continue;
    }
    text_to_unit(target, "%s enters %s.\n\r", unit->name, DirFrom[dir]);
  }
  DetachIterator(&Iter);
  ShowRoom(unit, unit->room, FALSE);
  return;
}

void cmd_north(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_NORTH]) {
    text_to_unit(unit, "There is no exit to the north\n\r");
    return;
  }

  room = unit->room->exit[DIR_NORTH]->to_room;
  move(unit, room, DIR_NORTH);
}

void cmd_south(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_SOUTH]) {
    text_to_unit(unit, "There is no exit to the south\n\r");
    return;
  }

  room = unit->room->exit[DIR_SOUTH]->to_room;
  move(unit, room, DIR_SOUTH);
}

void cmd_east(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_EAST]) {
    text_to_unit(unit, "There is no exit to the east\n\r");
    return;
  }

  room = unit->room->exit[DIR_EAST]->to_room;
  move(unit, room, DIR_EAST);
}

void cmd_west(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_WEST]) {
    text_to_unit(unit, "There is no exit to the west\n\r");
    return;
  }

  room = unit->room->exit[DIR_WEST]->to_room;
  move(unit, room, DIR_WEST);
}

void cmd_northwest(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_NORTHWEST]) {
    text_to_unit(unit, "There is no exit to the northwest\n\r");
    return;
  }

  room = unit->room->exit[DIR_NORTHWEST]->to_room;
  move(unit, room, DIR_NORTHWEST);
}

void cmd_northeast(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_NORTHEAST]) {
    text_to_unit(unit, "There is no exit to the northeast\n\r");
    return;
  }

  room = unit->room->exit[DIR_NORTHEAST]->to_room;
  move(unit, room, DIR_NORTHEAST);
}

void cmd_southwest(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_SOUTHWEST]) {
    text_to_unit(unit, "There is no exit to the southwest\n\r");
    return;
  }

  room = unit->room->exit[DIR_SOUTHWEST]->to_room;
  move(unit, room, DIR_SOUTHWEST);
}

void cmd_southeast(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_SOUTHEAST]) {
    text_to_unit(unit, "There is no exit to the southeast\n\r");
    return;
  }

  room = unit->room->exit[DIR_SOUTHEAST]->to_room;
  move(unit, room, DIR_SOUTHEAST);
}

void cmd_up(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_UP]) {
    text_to_unit(unit, "There is no exit up\n\r");
    return;
  }

  room = unit->room->exit[DIR_UP]->to_room;
  move(unit, room, DIR_UP);
}

void cmd_down(UNIT_DATA *unit, char *arg) {
  ROOM_DATA *room = NULL;
  int x = 0;

  if(!unit->room->exit[DIR_DOWN]) {
    text_to_unit(unit, "There is no exit down\n\r");
    return;
  }

  room = unit->room->exit[DIR_DOWN]->to_room;
  move(unit, room, DIR_DOWN);
}

