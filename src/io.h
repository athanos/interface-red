//
//
// io.h
//
//


#define Log log_string

extern  time_t          current_time;

void    log_string            ( const char *txt, ... );
void    bug                   ( const char *txt, ... );
time_t  last_modified         ( char *helpfile );
char   *read_help_entry       ( const char *helpfile );     /* pointer         */
char   *fread_line            ( FILE *fp );                 /* pointer         */
char   *fread_string          ( FILE *fp );                 /* allocated data  */
char   *fread_word            ( FILE *fp );                 /* pointer         */
int     fread_number          ( FILE *fp );                 /* just an integer */

char *ReadWord( FILE *fp );
char *ReadString( FILE *fp, const char end_char );
char *ReadLine( FILE *fp );
int ReadNumber( FILE *fp );
long long ReadLong( FILE *fp );
float ReadFloat( FILE *fp );
