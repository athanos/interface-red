#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <stdio.h>
#include <ctype.h>
#include <unistd.h>
#include <dirent.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>

/* include main header file */
#include "mud.h"

LIST *RoomHash[MAX_ROOM_HASH];

const char *ExitFlag[] = {
	"Closed",
	"Locked",
	"Secret",
	"No Search",
	"Pick Proof",
	NULL
};

const char *DirProper[] = {
	"North", 
	"East", 
	"South", 
	"West", 
	"Northeast", 
	"Southeast", 
	"Southwest", 
	"Northwest", 
	"Up", 
	"Down", 
	NULL 
};

const char *DirNorm[] = {
	"north", 
	"east", 
	"south", 
	"west", 
	"northeast", 
	"southeast", 
	"southwest", 
	"northwest", 
	"up", 
	"down", 
	NULL 
};

const char *DirShort[] = {
	"n", 
	"e", 
	"s", 
	"w", 
	"ne", 
	"se", 
	"sw", 
	"nw", 
	"u", 
	"d", 
	NULL
};

const char DirShortCap[] = {
	'N', 
	'E', 
	'S', 
	'W', 
	'O', 
	'L', 
	'K', 
	'I', 
	'U', 
	'D' 
};

const char *DirTo[] = {
	"to the north", 
	"to the east", 
	"to the south", 
	"to the west", 
	"to the northeast",
	"to the southeast", 
	"to the southwest", 
	"to the northwest", 
	"up", 
	"down", 
	"away", 
	NULL
};

const char *DirFrom[] = {
	"from the south",
	"from the west",
	"from the north",
	"from the east",
	"from the southwest",
	"from the northwest",
	"from the northeast",
	"from the southeast",
	"from below",
	"from above",
	"from out of nowhere", 
	NULL
};

const int DirReverse[] = {
	DIR_SOUTH,
	DIR_WEST,
	DIR_NORTH,
	DIR_EAST,
	DIR_SOUTHWEST,
	DIR_NORTHWEST,
	DIR_NORTHEAST,
	DIR_SOUTHEAST,
	DIR_DOWN,
	DIR_UP,
	DIR_NONE
};

const char *RoomFlags[] =
{
    "Temp",
    "No Teleport",
    "No Mobs",
    "Safe",
    "No Magic",
    "Bank",
    "Flight",
    "No Forage",
    "Stable",
    "Dark",
    "Light",
    "Mailbox",
    "No Blink",
    "No Sanctuary",
    "Alchemy",
    "Forge",
    "Prep",
    NULL
};

bool NoTeleport (UNIT_DATA *unit, ROOM_DATA *room) {
	if(!unit || !room)
		return TRUE;
	if(GetRoomFlag(room, ROOM_FLAG_NO_TELEPORT))
		return TRUE;
	return FALSE;
}

bool GetRoomFlag (ROOM_DATA *room, int flag) {
	if(!room)
		return FALSE;
	return HAS_BIT(room->flags, 1 << flag);
}

void BroadcastRoom (ROOM_DATA *room, const char *text) {
	UNIT_DATA *unit = NULL;
	ITERATOR Iter;
	AttachIterator(&Iter, room->mobs);
	while((unit = (UNIT_DATA *) NextInList(&Iter)))
		text_to_unit(unit, text);
	DetachIterator(&Iter);
	return;
}

ZONE_DATA *GetZoneByRoom(ROOM_DATA *room) {
	if (!room)
		return NULL;
	return room->zone;
}

void ShowMobs (UNIT_DATA *unit, ROOM_DATA * room) {
	UNIT_DATA *target = NULL;
	ITERATOR Iter;
	BUFFER *buf = buffer_new(MAX_BUFFER);
	AttachIterator(&Iter, unit->room->mobs);
	buffer_clear(buf);
	while ((target = (UNIT_DATA *) NextInList(&Iter))) {
		if (unit == target)
			continue;
		bprintf(buf, "^CAdvanturers:\n\r");
		bprintf(buf, "     ^c%s ", target->name);
		if(!target->socket)
		  bprintf(buf, "^r(Link-dead)\n\r");
		else
		  bprintf(buf, "^w\n\r");
	}
	DetachIterator(&Iter);
	text_to_unit(unit, buf->data);
        buffer_free(buf);
}

void ShowExits(UNIT_DATA *unit, ROOM_DATA *room) {
	EXIT_DATA *exit = NULL;
	BUFFER *buf = buffer_new(MAX_BUFFER);
	buffer_clear(buf);
	text_to_unit(unit, "^OObvious Exits:\n\r");
	for(int dir = START_DIRS; dir < MAX_DIRS; dir++) {
		if(!(exit = room->exit[dir]))
			continue;
		if(exit->flags || exit->desc) {
			if(HAS_BIT(exit->flags, 1 << EXIT_FLAG_SECRET)) {
				if(!HAS_BIT(exit->flags, 1 << EXIT_FLAG_CLOSED)) {
					bprintf(buf, "     ^jThere is an open %s %s.\n\r", exit->desc ? exit->desc : "way", DirTo[dir]);
				}
				else
					continue;
			}
			else {
				bprintf(buf, "     ^jThere is %s %s %s.\n\r",
                                        HAS_BIT(exit->temp_flags, 1 << EXIT_FLAG_CLOSED) ?
                                        HAS_BIT(exit->temp_flags, 1 << EXIT_FLAG_LOCKED) ?
                                        "a locked" : "a closed" : "an open", exit->desc ?
                                        exit->desc : "way", DirTo[dir]);
			}
		}
		bprintf(buf,"     ^J[^j%-5s^J]^w", DirProper[dir]);
		if(unit->level > LEVEL_PLAYER)
		  bprintf(buf, " - ^j%s^w", room->exit[dir]->to_room->name);
		text_to_unit(unit, buf->data);
                buffer_clear(buf);
	        text_to_unit(unit, "\n\r");
	}
        buffer_free(buf);
	text_to_unit(unit,"\n\r");
	return;
}

bool ShowDirection (UNIT_DATA *unit, ROOM_DATA *room, char *arg, bool brief) {
	int dir = 0;
	for(dir = START_DIRS; dir < MAX_DIRS; dir++) {
		if(StringPrefix(arg, DirNorm[dir]) || StringEquals(arg, DirShort[dir]))
			break;
	}
	if(dir == MAX_DIRS)
		return FALSE;
	EXIT_DATA *exit = NULL;
	ROOM_DATA *to_room = NULL;
	if (!(exit = room->exit[dir]) ||!(to_room = exit->to_room) || (HAS_BIT(exit->temp_flags, 1 << EXIT_FLAG_SECRET) &&
		HAS_BIT(exit->temp_flags, 1 << EXIT_FLAG_CLOSED))) {
		text_to_unit(unit, "You do not see an exit in that direction.\n\r");
		return TRUE;
	}
	if ((HAS_BIT(exit->temp_flags, 1 << EXIT_FLAG_CLOSED))) {
		text_to_unit(unit, "The %s in that direction is closed.\n\r", exit->desc ? exit->desc : "way");
		return TRUE;
	}
	text_to_unit(unit, "Looking %s you see...\n\r\n\r", DirNorm[dir]);
	ShowRoom(unit, to_room, brief);
	return TRUE;
}

bool ShowExtra (UNIT_DATA *unit, ROOM_DATA *room, char *arg) {
	EXTRA_DATA *extra = NULL;
	ITERATOR Iter;
	if(!SizeOfList(room->extras))
		return FALSE;
	AttachIterator(&Iter, room->extras);
	while ((extra = (EXTRA_DATA *) NextInList(&Iter))) {
		if (!extra->keyword || !extra->desc)
			continue;
		if(StringEquals(arg, extra->keyword)) {
			char buf[MAX_BUFFER];
//			snprintf(buf,MAX_OUTPUT,"%s^n\n\r",extra->desc);
//			Act(unit, ACT_SELF | ACT_TARGET | ACT_WRAP |ACT_REPLACE_TAGS, 0, unit, NULL, buf);
			text_to_unit(unit, "%s\n\r",extra->desc);
			break;
		}
	}
	DetachIterator(&Iter);
	if(!extra)
		return FALSE;
	return TRUE;
}

void ShowRoom(UNIT_DATA *unit, ROOM_DATA *room, bool brief) {
        BUFFER *buf = buffer_new(MAX_BUFFER);
	if(!unit->socket)
		return;
	bprintf(buf,"\n\r^A%s\n\r\n\r", room->name ? room->name : "A Nondiscript Room");
	text_to_unit(unit, buf->data);
	buffer_clear(buf);
	if (!brief) {
		bprintf(buf,"^w%s^w", room->desc ? room->desc : "There is nothing special here.");
		text_to_unit(unit, Justify(buf->data,90,justify_left));
		buffer_clear(buf);
		text_to_unit(unit,"\n\r\n\r");
	}
	ShowExits(unit, room);
	if(room->sign) {
		text_to_unit(unit, "There is a sign here. [READ SIGN]\n\r");
	}
	ShowMobs(unit, room);
	return;
}

void LoadExit(FILE *fp, ROOM_DATA *room) {
	EXIT_DATA *exit = NULL;
	char *word = NULL;
	bool done = FALSE, found = TRUE;
	exit = NewExit(NULL);
	while (!done) {
		if (!found) { READ_ERROR }
		found = FALSE;
		word = ReadWord(fp);
		switch (word[0]) {
			default: READ_ERROR break;
			case 'D':
				IREAD("DIFF", exit->difficulty)
				SREAD("DESC", exit->desc)
				READ("DIR",
					char *dir = ReadWord(fp);
					int d = 0;
					for (d = 0; d < MAX_DIRS; d++)
						if(dir[0] == DirShortCap[d])
							break;
					if(d == MAX_DIRS) {
						log_string("                        Invalid Dir %s found", dir);
						abort();
					}
					if(room->exit[d]) {
						log_string("                        Dir %s is already set", dir);
						abort();
					}
					room->exit[d] = exit;)
				break;
			case 'E':
				READ("END", done = TRUE;)
				break;
			case 'F':
				IREAD("FLAGS", exit->flags)
				break;
			case 'K':
				IREAD("KEY", exit->key)
				break;
			case 'R':
				IREAD("ROOM", exit->temp_room_id);
				break;
			case 'Z':
				SREAD("ZONE", exit->temp_zone_id)
				break;
		}
	}
	return;
}

void SaveRooms (FILE *fp, ZONE_DATA *zone) {
	ROOM_DATA *room = NULL;
	EXIT_DATA *exit = NULL;
	EXTRA_DATA *extra = NULL;
	ITERATOR Iter;
	for (int i = 0; i < MAX_ROOMS; i++) {
		if(!(room = zone->room[i]))
			continue;
		fprintf(fp, "ID %d\n", room->id);
		fprintf(fp, "     MAPID %d\n", room->map_id);
		fprintf(fp, "     Name %s\n", room->name);
		if(room->desc)     fprintf(fp, "     DESC %s\n", room->desc);
		if(room->sector)  fprintf(fp, "     SECTOR %d\n", room->sector);
		if(room->sign)     fprintf(fp, "     SIGN %s~\n", room->sign);
		if(room->flags)    fprintf(fp, "     FLAGS %d\n", room->flags);
		if(room->craft_station) fprintf(fp, "     STATION %d\n", room->craft_station);
		for(int i = 0; i < MAX_DIRS; i++) {
			if(!(exit = room->exit[i]))
				continue;
			fprintf(fp, "     EXIT\n");
			if(exit->to_room->zone != room->zone) fprintf(fp, "          ZONE %s\n", exit->to_room->zone->id);
			fprintf(fp, "          DIR %c\n", DirShortCap[i]);
			fprintf(fp, "          ROOM %d\n", exit->to_room->id);
			if(exit->difficulty != EXIT_DIFFICULTY) fprintf(fp, "          DIFF %d\n", exit->difficulty);
			if(exit->desc) fprintf(fp, "          DESC %s\n", exit->desc);
			if(exit->flags) fprintf(fp, "          FLAGS %d\n", exit->flags);
			if(exit->key) fprintf(fp, "          KEY %d\n", exit->key);
			fprintf(fp, "     END\n");
		}
		AttachIterator(&Iter, room->extras);
		while((extra = (EXTRA_DATA *) NextInList(&Iter))) {
			fprintf(fp, "     EXTRA %s~ %s\n", extra->keyword, extra->desc);
		}
		DetachIterator(&Iter);
		fprintf(fp, "END\n\n");
	}
	fprintf(fp, "EOF\n");
	return;
}

void LoadRooms(FILE *fp, ZONE_DATA *zone) {
	ROOM_DATA *room = NULL;
	char *word = NULL;
	bool done = FALSE, found = TRUE;
	log_string("                Loading rooms");
        for(int i = 0; i < MAX_ROOM_HASH; i++) {
		RoomHash[i] = AllocList();
	}
	while (!done) {
		if (!found) { READ_ERROR }
		found = FALSE;
		word = ReadWord(fp);
		switch (word[0]) {
			default: READ_ERROR break;
			case 'D':
				SREAD("DESC", room->desc)
				break;
			case 'E':
				READ( "EXTRA",
					EXTRA_DATA *extra = NewExtra(NULL);
					extra->keyword = ReadString(fp, '~');
					extra->desc = ReadLine(fp);
					AttachToList(extra, room->extras);)
				READ(FILE_TERMINATOR, done = TRUE;)
				READ( "END",
					if (zone->room[room->id]) {
						log_string("                        Room already exists (%d)", room->id);
						abort();
					}
					zone->room[room->id] = room;
					room->zone = zone;
					AttachToList(room, RoomHash[room->map_id % MAX_ROOM_HASH] );
					room = NULL;)
				READ( "EXIT",
					LoadExit(fp, room); )
				break;
			case 'F':
				IREAD("FLAGS",room->flags)
				break;
			case 'I':
				READ("ID",
					room = NewRoom(NULL);
					room->id = ReadNumber(fp);)
				break;
			case 'M':
				IREAD("MAPID", room->map_id)
				break;
			case 'N':
				SREAD("NAME", room->name)
				break;
			case 'S':
				IREAD("SECTOR", room->sector)
				IREAD("STATION", room->craft_station)
				OLD_SREAD("SIGN", room->sign, '~')
				break;
		}
	}
	return;
}

EXTRA_DATA *NewExtra(EXTRA_DATA *extra) {
	EXTRA_DATA *new_extra = calloc(1, sizeof(*new_extra));
	new_extra->keyword = extra ? NewString(extra->keyword) : NULL;
	new_extra->desc = extra ? NewString(extra->desc) : NULL;
	return new_extra;
}

void DeleteExtra (EXTRA_DATA *extra) {
	if (!extra)
		return;
	free(extra->keyword);
	free(extra->desc);
	free(extra);
	return;
}

EXIT_DATA *NewExit(EXIT_DATA *exit) {
	EXIT_DATA *new_exit = calloc(1, sizeof(*new_exit));
	new_exit->desc = exit ? NewString(exit->desc) : NULL;
	new_exit->to_room = exit ? exit->to_room : NULL;
	new_exit->flags = exit ? exit->flags : 0;
	new_exit->key = exit ? exit->key : 0;
	new_exit->difficulty = exit ? exit->difficulty : EXIT_DIFFICULTY;
	return new_exit;
}

void DeleteExit(EXIT_DATA *exit) {
	if (!exit)
		return;
	free(exit->desc);
	free(exit->temp_zone_id);
	free(exit);
	return;
}

ROOM_DATA *NewRoom(ROOM_DATA *room) {
	ROOM_DATA *new_room = calloc(1, sizeof(*new_room));
	new_room->id = room ? room->id : 0;
	new_room->zone = room ? room->zone : NULL;
	new_room->name = room ? NewString(room->name) : NULL;
	new_room->desc = room ? NewString(room->desc) : NULL;
	new_room->sign = room ? NewString(room->sign) : NULL;
	new_room->map_id = room ? room->map_id : 0;
	new_room->mobs = AllocList();
	new_room->extras = AllocList();
	for (int d = START_DIRS; d < MAX_DIRS; d++) {
		new_room->exit[d] = room ? room->exit[d] ? NewExit(room->exit[d]) : NULL : NULL;
	}
	return new_room;
}

void DeleteRoom (ROOM_DATA *room) {
	if (!room)
		return;
	UNIT_DATA *unit = NULL;
	EXTRA_DATA *extra = NULL;
	ITERATOR Iter;
	AttachIterator(&Iter, room->mobs);
	while ((unit = (UNIT_DATA *) NextInList(&Iter))) {
		if(IsPlayer(unit))
			//MoveChar(unit, room->zone->room[0], DIR_NONE, FALSE, FALSE);
		        unit->room = room->zone->room[0];
		else
			DeleteUnit(unit);
	}
	DetachIterator(&Iter);
	CLEAR_LIST(room->extras, extra, (EXTRA_DATA *), DeleteExtra);
	free(room->name);
	free(room->desc);
	free(room->sign);
	for (int d = START_DIRS; d < MAX_DIRS; d++) {
		if(room->exit[d] && room->exit[d]->to_room && room->exit[d]->to_room->exit[DirReverse[d]]
			&& room->exit[d]->to_room->exit[DirReverse[d]]->to_room == room) {
				DeleteExit(room->exit[d]->to_room->exit[DirReverse[d]]);
				room->exit[d]->to_room->exit[DirReverse[d]] = NULL;
		}
		DeleteExit(room->exit[d]);
	}
	DeleteList(room->mobs);
	free(room);
	return;
}
