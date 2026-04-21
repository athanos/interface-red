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

LIST *zone_list = NULL;
int GotoID = 1;

ZONE_DATA *GetZone (const char *id) {
	ZONE_DATA	*zone = NULL;
	ITERATOR	Iter;
	int			goto_id = atoi(id);
	//log_string("goto_id assigned");
	AttachIterator(&Iter, zone_list);
	//log_string("iterator attched to zone_list");
	while((zone = (ZONE_DATA *) NextInList(&Iter))) {
	  if(!zone->id) {
		//log_string("zone->id not found");
		continue;
	  }
	  if(goto_id == zone->goto_id) {
		//log_string("goto_id assigned = %d", zone->goto_id);
		break;
	  }
	  if(StringEquals(id,zone->id)) {
		//log_string("string equals ");
		break;
	  }
	}
	DetachIterator(&Iter);
	if(!zone)
		//log_string("zone is null");
	log_string("zone goto_id is %d",zone->goto_id);
	return zone;
}

ZONE_DATA *CreateZoneInstance (const char *id) {
	ZONE_DATA *original_zone = NULL;
	if(!(original_zone = GetZone(id))) {
		log_string("CreateZoneInstance: Zone '%s' not found.", id);
		return NULL;
	}
	ZONE_DATA *new_zone = NULL;
	char buf[MAX_BUFFER];
	for(;;) {
		snprintf(buf,MAX_BUFFER,"%s_%d",original_zone->id, rand_number(2,9999999));
		if(!GetZone(buf))
			break;
	}
	new_zone = NewZone();
	new_zone->type = ZONE_INSTANCE;
	new_zone->id = strdup(buf);
	new_zone->name = strdup(original_zone->name);
	new_zone->alias = strdup(original_zone->alias);
	for(int i = 0; original_zone->room[i]; i++)
		new_zone->room[i] = NewRoom(original_zone->room[i]);
	return new_zone;
}

void SaveInfo (FILE *fp, ZONE_DATA *zone) {
	fprintf(fp,"NAME %s\n", zone->name);
	fprintf(fp,"ID %s\n", zone->id);
	if(zone->type) fprintf(fp,"TYPE %d\n", zone->type);
	if(zone->alias) fprintf(fp,"ALIAS %s\n",zone->alias);
	fprintf(fp,"\nEPF\n");
	return;
}

void SaveZone (ZONE_DATA *zone) {
	FILE *fp = NULL;
	char buf[256];
	struct stat st = {0};
	zone->changed = FALSE;
	snprintf(buf, 256, "../zones/%s", zone->filename);
	if(stat(buf,&st) == -1) {
		mkdir(buf, 0700);
		snprintf(buf,256,"../backup/zones/%s", zone->filename);
		mkdir(buf,0700);
	}
	static const char *files[] = {"info", "rooms",NULL};
	static void (*functions[] )(FILE *fp, ZONE_DATA *zone) = { SaveInfo, SaveRooms, NULL};
	for(int i = 0; files[i]; i++) {
		snprintf(buf,MAX_BUFFER,"cp ../zones/%s/%s ../backup/zones/%s/%s",
				zone->filename, files[i], zone->filename, files[i]);
		if(system(buf)==-1) log_string("SaveZone: system call to backup %s failed.", files[i]);
	}
	for(int i = 0; files[i]; i++) {
		if(!functions[i])
			continue;
		snprintf(buf,256,"../zones/%s/%s",zone->filename, files[i]);
		if(!(fp = fopen(buf,"w")))
			abort();
		functions[i](fp, zone);
		fclose(fp);
	}
	return;
}

ZONE_DATA *LoadZone(const char *filename) {
	FILE *fp = NULL;
	char *word = NULL;
	bool done=FALSE, found=TRUE;
	char buf[MAX_BUFFER];
	snprintf(buf,MAX_BUFFER,"../zones/%s/info", filename);
	if(!(fp = fopen(buf,"r"))) {
		log_string("        %s not found.",buf);
		return NULL;
	}
	ZONE_DATA *zone = NewZone();
	zone->filename = strdup(filename);
	while (!done) {
		if(!found) {READ_ERROR}
		found = FALSE;
		word = fread_word(fp);
		switch (word[0]) {
			default: READ_ERROR break;
			case 'A':
				SREAD("ALIAS", zone->alias);
				break;
			case 'E':
				READ(FILE_TERMINATOR, done = TRUE;)
				break;
			case 'I':
				SREAD("ID", zone->id)
				break;
			case 'N':
				SREAD("NAME",zone->name)
				break;
			case 'T':
				IREAD("TYPE",zone->type)
				break;
		}
	}
	fclose(fp);
	snprintf(buf,MAX_BUFFER,"../zones/%s/rooms", filename);
	if ((fp = fopen(buf,"r"))) {
		  LoadRooms(fp, zone);
		  fclose(fp);
	}
	for(int i = 0; i < MAX_ROOMS; i++) {
		if(zone->room[i])
			zone->max_room = i;
	}
	return zone;
}

void LinkExits () {
	ZONE_DATA *zone = NULL;
	ROOM_DATA *room = NULL;
	EXIT_DATA *exit = NULL;
	ITERATOR Iter;
	log_string("Linking Exits");
	AttachIterator(&Iter, zone_list);
	while((zone = (ZONE_DATA *) NextInList(&Iter))) {
		for(int i = 0; i < MAX_ROOMS; i++) {
			if(!(room = zone->room[i]))
				continue;
			for(int d = START_DIRS; d < MAX_DIRS; d++) {
				if(!(exit = room->exit[d]))
					continue;
				if(exit->temp_zone_id) {
					ZONE_DATA *link_zone = GetZone(exit->temp_zone_id);
					if(!link_zone) {
						log_string("        Zone %s not found. (%s %d)", exit->temp_zone_id, zone->id, room->id);
						abort();
					}
					exit->to_room = link_zone->room[exit->temp_room_id];
				}
				else
					exit->to_room = zone->room[exit->temp_room_id];
				exit->temp_flags = exit->flags;
			}
		}
	}
	DetachIterator(&Iter);
	return;
}

void LoadZones() {
	DIR *dir = NULL;
	ZONE_DATA *zone = NULL;
	zone_list = AllocList();
	log_string("Loading Zones...");
	if(!(dir = opendir("../zones/"))) {
		log_string("        Cannot open directory ../zones/");
		abort();
	}
	for(struct dirent *file = readdir(dir); file; file = readdir(dir)) {
		log_string("        found directory %s",file->d_name);
		if(file->d_type != DT_DIR)
			continue;
		if(StringPrefix(".",file->d_name))
			continue;
		if(!(zone = LoadZone(file->d_name)))
			continue;
		AttachToList(zone, zone_list);
	}
	closedir(dir);
	log_string("        %d zone%s loaded.",SizeOfList(zone_list),SizeOfList(zone_list) == 1 ? "" : "s");
	LinkExits();
	return;
}

ZONE_DATA *NewZone() {
	ZONE_DATA *zone = calloc(1, sizeof(*zone));
	zone->type = ZONE_NORMAL;
	zone->goto_id = GotoID++;
	AttachToList(zone, zone_list);
	return zone;
}

void DeleteZone (ZONE_DATA *zone) {
	if(!zone)
		return;
	DetachFromList(zone, zone_list);
	free(zone->name);
	free(zone->filename);
	free(zone->alias);
	free(zone->id);
	for(int i = 0; i < MAX_ROOMS; i++) {
		DeleteRoom(zone->room[i]);
	}
	free(zone);
	return;
}
