/*
 * This file handles non-fighting player actions.
 */
#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* include main header file */
#include "mud.h"
#include "action_safe.h"
#include "help.h"
#include "move.h"

void cmd_say(UNIT_DATA *unit, char *arg)
{
  if (arg[0] == '\0')
  {
    text_to_unit(unit, "Say what?\n\r");
    return;
  }
  communicate(unit, arg, COMM_LOCAL);
}

void cmd_quit(UNIT_DATA *unit, char *arg)
{
  char buf[MAX_BUFFER];
  save_player(unit);
  /* log the attempt */
  snprintf(buf, MAX_BUFFER, "%s has left the game.", unit->name);
  log_string(buf);

  save_player(unit);
  DetachUnitFromRoom(unit);
  unit->socket->unit = NULL;
  free_unit(unit);
  close_socket(unit->socket, FALSE);
}

void cmd_shutdown(UNIT_DATA *unit, char *arg)
{
  shut_down = TRUE;
}

void cmd_commands(UNIT_DATA *unit, char *arg)
{
  BUFFER *buf = buffer_new(MAX_BUFFER);
  int i, col = 0;

  bprintf(buf, "    - - - - ----==== The full command list ====---- - - - -\n\n\r");
  for (i = 0; tabCmd[i].cmd_name[0] != '\0'; i++)
  {
    if (unit->level < tabCmd[i].level) continue;

    bprintf(buf, " %-16.16s", tabCmd[i].cmd_name);
    if (!(++col % 4)) bprintf(buf, "\n\r");
  }
  if (col % 4) bprintf(buf, "\n\r");
  text_to_unit(unit, buf->data);
  buffer_free(buf);
}

void cmd_who(UNIT_DATA *unit, char *arg)
{
  UNIT_DATA *xunit;
  SOCKET_DATA *sock;
  ITERATOR Iter;
  BUFFER *buf = buffer_new(MAX_BUFFER);

  bprintf(buf, " - - - - ----==== Who's Online ====---- - - - -\n\r");

  AttachIterator(&Iter, sock_list);
  while ((sock = (SOCKET_DATA *) NextInList(&Iter)) != NULL)
  {
    if (sock->state != STATE_PLAYING) continue;
    if ((xunit = sock->unit) == NULL) continue;

    bprintf(buf, " %-12s   %s\n\r", xunit->name, sock->hostname);
  }
  DetachIterator(&Iter);

  bprintf(buf, " - - - - ----======================---- - - - -\n\r");
  text_to_unit(unit, buf->data);

  buffer_free(buf);
}

void cmd_help(UNIT_DATA *unit, char *arg)
{
  if (arg[0] == '\0')
  {
    HELP_DATA *pHelp;
    ITERATOR Iter;
    BUFFER *buf = buffer_new(MAX_BUFFER);
    int col = 0;

    bprintf(buf, "      - - - - - ----====//// HELP FILES  \\\\\\\\====---- - - - - -\n\n\r");

    AttachIterator(&Iter, help_list);
    while ((pHelp = (HELP_DATA *) NextInList(&Iter)) != NULL)
    {
      bprintf(buf, " %-19.18s", pHelp->keyword);
      if (!(++col % 4)) bprintf(buf, "\n\r");
    }
    DetachIterator(&Iter);

    if (col % 4) bprintf(buf, "\n\r");
    bprintf(buf, "\n\r Syntax: help <topic>\n\r");
    text_to_unit(unit, buf->data);
    buffer_free(buf);

    return;
  }

  if (!check_help(unit, arg))
    text_to_unit(unit, "Sorry, no such helpfile.\n\r");
}

void cmd_compress(UNIT_DATA *unit, char *arg)
{
  /* no socket, no compression */
  if (!unit->socket)
    return;

  /* enable compression */
  if (!unit->socket->out_compress)
  {
    text_to_unit(unit, "Trying compression.\n\r");
    text_to_buffer(unit->socket, (char *) compress_will2);
    text_to_buffer(unit->socket, (char *) compress_will);
  }
  else /* disable compression */
  {
    if (!compressEnd(unit->socket, unit->socket->compressing, FALSE))
    {
      text_to_unit(unit, "Failed.\n\r");
      return;
    }
    text_to_unit(unit, "Compression disabled.\n\r");
  }
}

void cmd_save(UNIT_DATA *unit, char *arg)
{
  save_player(unit);
  text_to_unit(unit, "Saved.\n\r");
}

void cmd_copyover(UNIT_DATA *unit, char *arg)
{ 
  FILE *fp;
  ITERATOR Iter;
  SOCKET_DATA *sock;
  char buf[MAX_BUFFER];
  
  if ((fp = fopen(COPYOVER_FILE, "w")) == NULL)
  {
    text_to_unit(unit, "Copyover file not writeable, aborted.\n\r");
    return;
  }

  strncpy(buf, "\n\r <*>            The world starts spinning             <*>\n\r", MAX_BUFFER);

  /* For each playing descriptor, save its state */
  AttachIterator(&Iter, sock_list);
  log_string("iterator attached from copyover");
  while ((sock = (SOCKET_DATA *) NextInList(&Iter)) != NULL)
  {
    compressEnd(sock, sock->compressing, FALSE);

    if (sock->state != STATE_PLAYING)
    {
      text_to_socket(sock, "\n\rSorry, we are rebooting. Come back in a few minutes.\n\r");
      close_socket(sock, FALSE);
    }
    else
    {
      fprintf(fp, "%d %s %s\n",
        sock->control, sock->unit->name, sock->hostname);

      /* save the player */
      save_player(sock->unit);

      text_to_socket(sock, buf);
    }
  }
  DetachIterator(&Iter);
  log_string("iterator detached from copyover");
  fprintf (fp, "-1\n");
  fclose (fp);

  /* close any pending sockets */
  recycle_sockets();
  log_string("sockets recycled");
  /*
   * feel free to add any additional arguments between the 2nd and 3rd,
   * that is "SocketMud" and buf, but leave the last three in that order,
   * to ensure that the main() function can parse the input correctly.
   */
  snprintf(buf, MAX_BUFFER, "%d", control);
  execl(EXE_FILE, "ir", buf, "copyover", (char *) NULL);

  /* Failed - sucessful exec will not return */
  text_to_unit(unit, "Copyover FAILED!\n\r");
}

void cmd_linkdead(UNIT_DATA *unit, char *arg)
{
  UNIT_DATA *xunit;
  ITERATOR Iter;
  char buf[MAX_BUFFER];
  bool found = FALSE;

  AttachIterator(&Iter, unit_list);
  while ((xunit = (UNIT_DATA *) NextInList(&Iter)) != NULL)
  {
    if (!xunit->socket)
    {
      snprintf(buf, MAX_BUFFER, "%s is linkdead.\n\r", xunit->name);
      text_to_unit(unit, buf);
      found = TRUE;
    }
  }
  DetachIterator(&Iter);

  if (!found)
    text_to_unit(unit, "Noone is currently linkdead.\n\r");
}

void cmd_look(UNIT_DATA *unit, char *arg) {
  bool brief = FALSE;

  if(arg[0] == 0) {
    ShowRoom(unit, unit->room, brief);
    return;
  }
  else if (ShowDirection(unit, unit->room, arg, TRUE)) return;
  else if (ShowExtra(unit, unit->room, arg)) return;
  else
    text_to_unit(unit, "You do not see %s here.\n\r", arg);

  return;
}

