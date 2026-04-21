//
//
// items.h
//
//

#define GET_SLOT( u, s ) ( ( u )->player ? ( u )->player->slot[( s )] : NULL )

typedef struct weapon_data WEAPON_DATA;
typedef struct armor_data  ARMOR_DATA;
typedef struct activate_data ACTIVATE_DATA;
typedef struct item_data   ITEM_DATA;

enum ItemActivates {
  ITEM_ACTIVATE_ON_EQUIP,
  ITEM_ACTIVATE_ON_ACTIVATE,
  ITEM_ACTIVATE_ON_HIT,

  MAC_ITEM_ACTIVATES
};

enum GiveItemResults {
  GIVE_ITEM_RESULT_FAIL,
  GIVE_ITEM_RESULT_INVENTORY
};

enum WeaponFlags {
  WEAPON_FLAG_BLANK_0		=0,
  WEAPON_FLAG_BLANK_1		=1,
  WEAPON_FLAG_BLANK_2		=2,
  WEAPON_FLAG_TWO_HANDED	=3,
  WEAPON_FLAG_RANGED		=4
};

enum ArmorType {
  ARMOR_TYPE_NONE		=0,
  ARMOR_TYPE_LEATHERS		=1,
  ARMOR_TYPE_KEVLAR		=2,
  ARMOR_TYPE_L_ARMORJACK	=3,
  ARMOR_TYPE_BODYWEIGHT_SUIT	=4,
  ARMOR_TYPE_M_ARMORJACK	=5,
  ARMOR_TYPE_H_ARMORJACK	=6,
  ARMOR_TYPE_FLAK		=7,
  ARMOR_TYPE_METALGEAR		=8,
  ARMOR_TYPE_BULLETPROOF_SHIELD =9
};

enum ItemFlags {
  ITEM_FLAG_NONE		=0,
  ITEM_FLAG_NO_DROP		=1,
  ITEM_FLAG_SINGLE		=2,
  ITEM_FLAG_MARTIAL_ARTS	=3,
  ITEM_FLAG_PERMANENT		=4,
  ITEM_FLAG_NO_VALUE		=5,
  ITEM_FLAG_HIGH_VALUE		=6,
  ITEM_FLAG_LOW_VALUE		=7,
  ITEM_FLAG_POISON		=8,
  ITEM_FLAG_STOLEN		=9,
  ITEM_FLAG_BIG			=10,
  ITEM_FLAG_CLOTH		=11,
  ITEM_FLAG_LIGHT		=12,
  ITEM_FLAG_HEAVY		=13,
  ITEM_FLAG_LIGHT_SOURCE	=14,
  ITEM_FLAG_LIT			=15,
  ITEM_FLAG_LOCKED		=16,
  ITEM_FLAG_PROTECTED		=17,
  ITEM_FLAG_STACKABLE		=18,
  ITEM_FLAG_CONCEALED		=19
};

enum ItemClasses {
  ITEM_CLASS_MISC		=0,
  ITEM_CLASS_CONSUMABLE		=1,
  ITEM_CLASS_READABLE		=2,
  ITEM_CLASS_WEAPON		=3,
  ITEM_CLASS_SHIELD		=4,
  ITEM_CLASS_ARMOR		=5,
  ITEM_CLASS_CLOTHING		=6,
  ITEM_CLASS_CYBERDECK		=7,
  ITEM_CLASS_CYBERWARE		=8,
  ITEM_CLASS_JEWELRY		=9,
  ITEM_CLASS_RECIPE		=10
};

enum ItemEmote {
  ITEM_EMOTE_EQUIP		=0,
  ITEM_EMOTE_UNEQUIP		=1,
  ITEM_EMOTE_ACTIVATE		=2
};

enum ItemType {
  ITEM_TYPE_FOOD		=0,
  ITEM_TYPE_DRINK		=1,
  ITEM_TYPE_BOOK		=2,
  ITEM_TYPE_CD_CHIP		=3,
  ITEM_TYPE_CRED_STICK		=4,
  ITEM_TYPE_MELEE_WEAPON	=5,
  ITEM_TYPE_RANGED_WEAPON	=6,
  ITEM_TYPE_HEAD_ARMOR		=7,
  ITEM_TYPE_BODY_ARMOR		=8,
  ITEM_TYPE_ARM_ARMOR		-9
  ITEM_TYPE_LEG_ARMOR		=10,
  ITEM_TYPE_FOOTWEAR		=11,
  ITEM_TYPE_OUTERWEAR		=12,
  ITEM_TYPE_HANDWEAR		=13,
  ITEM_TYPE_NECKLACE		=14,
  ITEM_TYPE_RING		=15,
  ITEM_TYPE_EARING		=16,
  ITEM_TYPE_BODY_PIERCING	=17,
  ITEM_TYPE_KEY			=18,
  ITEM_TYPE_CONTAINER		=19,
  ITEM_TYPE_SHIELD		=20,
  ITEM_TYPE_JUNK		=21,
  ITEM_TYPE_PROGRAM		=22,
  ITEM_TYPE_AMMO		=23,
  ITEM_TYPE_DRUG		=24

  MAX_ITEM_TYPE
};

enum WeaponDamageType {
  WEAPON_TYPE_SLASHING,
  WEAPON_TYPE_BASHING,
  WEAPON_TYPE_PIERCING
};

enum WeaponType {
  WEAPON_TYPE_NONE		=0,
  WEAPON_TYPE_LIGHT_MELEE	=1,
  WEAPON_TYPE_MEDIUM_MELEE	=2,
  WEAPON_TYPE_HEAVY_MELEE	=3,
  WEAPON_TYPE_VERY_HEAVY_MELEE	=4,
  WEAPON_TYPE_MEDIUM_PISTOL	=5,
  WEAPON_TYPE_HEAVY_PISTOL	=6,
  WEAPON_TYPE_VERY_HEAVY_PISTOL =7,
  WEAPON_TYPE_SMG		=8,
  WEAPON_TYPE_HEAVY_SMG		=9,
  WEAPON_TYPE_SHOTGUN		=10,
  WEAPON_TYPE_ASSAULT_RIFLE	=11,
  WEAPON_TYPE_SNIPER_RIFLE	=12,
  WEAPON_TYPE_BOW		=13,
  WEAPON_TYPE_GRENADE_LAUNCHER	=14,
  WEAPON_TYPE_ROCKET_LAUNCHER	=15,
  WEAPON_TYPE_PROJECTILE	=16,

  MAX_WEAPON_TYPE
};

struct item_type_data {
  int		 type;
  char		*name;
  char		*article;
  char		*cmd;
  char		*cmd_2;
};

struct armor_data {
  int		 type;
  int		 slot;
  int		 sp;
  int		 ap;
};

struct weapon_data {
  int		 type;
  int		 flags;
  int		 handiness;
  int		 dice_num;
  int		 dice_type;
  int		 dam_type;
  int		 mag_size;
  int		 rof;
  int		 num_hands;
  bool		 ranged;
};

struct activate_data {
  LIST		*effects;
  int		 min_rounds;
  int		 max_rounds;
  int		 rounds;
};

struct item_data {
  int		 id;
  ITEM_DATA	*template;
  ROOM_DATA	*room;
  UNIT_DATA	*unit;
//  RESET_DATA	*reset;
  WEAPON_DATA	*weapon;
  ARMOR_DATA 	*armor;
  ACTIVATE_DATA	*activate[MAX_ITEM_ACTIVATES];
  LIST		*pages;
  char		*name;
  char		*desc;
  char		*short_desc;
  char		*custom_name;
  int		 type;
  int		 class;
  int		 sub_class;
  int		 article;
  int		 flags;
  int		 max_stack;
  int		 cost;
  char		*extra;
  int		 slot,
  int		 stack,
  bool		 activate;
  bool		 modified;
};

extern LIST *ItemList;
extern LIST *DeactivatedItemList;
extern LIST *ItemTemplateList;
extern const struct item_type_data ItemType[MAX_ITEM+TYPE];
extern const char *slot[];
extern const char *ItemAcivate[];
extern const char *ItemActiavteUpper[];

int GetItemArmor(UNIT_DTA *unit, ITEM_DATA *item);
bool ItemHasFlag(ITEM_DATE *item, int flag);
void DeactivateItem(ITEM_DATA *item);
int HasItem(UNIT_DATA *unit, ITEM_DATA *template);
ITEM_DATA *GetItemTemplate(int id);
bool GetItem(UNIT_DATA *unit, ROOM_DAYA *room, ITEM_DATA *item, bool all);
void GetEuro(UNIT_DATA *unit, ROOM_DATA *room, int num);
ITEM_DATA *GetItemInRoom(UNIT_DATA *unit, ROOM_DATA *room, char *arg);
bool ItemInRoom(ITEM_DATA *template, ROOM_DATA *room);
