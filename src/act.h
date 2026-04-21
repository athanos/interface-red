//
//
// act.h
//
//

/******************************
 * Act Flags                  *
 ******************************/
#define ACT_ALL         (ACT_SELF | ACT_TARGET | ACT_OTHERS)
#define ACT_ALL_CANSEE  (ACT_ALL | ACT_HIDDEN)

enum ActFlags {
  ACT_SELF              = 1 << 0,
  ACT_TARGET            = 1 << 1,
  ACT_OTHERS            = 1 << 2,
  ACT_HIDDEN            = 1 << 3,
  ACT_CANT_SEE          = 1 << 4,
  ACT_FOLLOW            = 1 << 5,
  ACT_LAST              = 1 << 6,
  ACT_WRAP              = 1 << 7,
  ACT_SOCIAL            = 1 << 8,
  ACT_NEW_LINE          = 1 << 9,
  ACT_REPLACE_TAGS      = 1 << 10,
  ACT_CAN_SEE           = 1 << 11
};

enum ActFilters {
  ACT_FILTER_HOSTILE_MOVE       = 1 << 0,
  ACT_FILTER_COMBAT_OTHERS      = 1 << 1,
  ACT_FILTER_COMBAT_SELF        = 1 << 2,
  ACT_FILTER_COMBAT_TARGET      = 1 << 3
};


void Act(UNIT_DATA *unit, int flags, int filters, const void *arg1, const void *arg2, const char *text);
void oSendFormatted(UNIT_DATA *to_unit, UNIT_DATA *unit, int flags, const void *arg1, const void *arg2, const char *text);
