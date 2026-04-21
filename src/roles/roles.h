//
//
// roles.h
//
//

/* Role Defines */
#define ROLE_NONE       0
#define ROLE_ROCKERBOY  1
#define ROLE_SOLO       2
#define ROLE_NETRUNNER  3
#define ROLE_TECH       4
#define ROLE_MEDTECH    5
#define ROLE_MEDIA      6
#define ROLE_EXEC       7
#define ROLE_LAWMAN     8
#define ROLE_FIXER      9
#define ROLE_NOMAD      10
#define MAX_ROLES       11

typedef struct  role_data     ROLE_DATA;

struct role_data {
  int            id;
  char          *name;
  char          *desc;
};

extern ROLE_DATA *RoleTable[MAX_ROLES];
void LoadRoles(void);
ROLE_DATA *NewRole(void);
void DeleteRole(ROLE_DATA *role);

