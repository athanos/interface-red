//
//
// move.h
//
//


void AttachUnitToRoom (UNIT_DATA *unit, ROOM_DATA *room);
void DetachUnitFromRoom (UNIT_DATA *unit);
void move(UNIT_DATA *unit, ROOM_DATA *room, int dir);
void  cmd_north               ( UNIT_DATA *unit, char *arg );
void  cmd_south               ( UNIT_DATA *unit, char *arg );
void  cmd_east                ( UNIT_DATA *unit, char *arg );
void  cmd_west                ( UNIT_DATA *unit, char *arg );
void  cmd_northeast           ( UNIT_DATA *unit, char *arg );
void  cmd_northwest           ( UNIT_DATA *unit, char *arg );
void  cmd_southeast           ( UNIT_DATA *unit, char *arg );
void  cmd_southwest           ( UNIT_DATA *unit, char *arg );
void  cmd_up                  ( UNIT_DATA *unit, char *arg );
void  cmd_down                ( UNIT_DATA *unit, char *arg );
