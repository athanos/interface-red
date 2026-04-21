#include <sys/types.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* include main header file */
#include "mud.h"

/* event_game_tick is just to show how to make global events
 * which can be used to update the game.
 */
bool event_game_tick(EVENT_DATA *event)
{
  ITERATOR Iter;
  UNIT_DATA *unit;

  /* send a tick message to everyone */
  AttachIterator(&Iter, unit_list);
  while ((unit = (UNIT_DATA *) NextInList(&Iter)) != NULL)
  {
//    text_to_unit(unit, "Tick!\n\r");
  }
  DetachIterator(&Iter);

  /* enqueue another game tick in 10 minutes */
  event = alloc_event();
  event->fun = &event_game_tick;
  event->type = EVENT_GAME_TICK;
  add_event_game(event, 10 * 60 * PULSES_PER_SECOND);

  return FALSE;
}

bool event_unit_save(EVENT_DATA *event)
{
  UNIT_DATA *unit;

  /* Check to see if there is an owner of this event.
   * If there is no owner, we return TRUE, because
   * it's the safest - and post a bug message.
   */
  if ((unit = event->owner.unit) == NULL)
  {
    bug("event_unit_save: no owner.");
    return TRUE;
  }

  /* save the actual player file */
  save_player(unit);

  /* enqueue a new event to save the pfile in 2 minutes */
  event = alloc_event();
  event->fun = &event_unit_save;
  event->type = EVENT_MOBILE_SAVE;
  add_event_unit(event, unit, 2 * 60 * PULSES_PER_SECOND);

  return FALSE;
}

bool event_socket_idle(EVENT_DATA *event)
{
  SOCKET_DATA *Sock;

  /* Check to see if there is an owner of this event.
   * If there is no owner, we return TRUE, because
   * it's the safest - and post a bug message.
   */
  if ((Sock = event->owner.Sock) == NULL)
  {
    bug("event_socket_idle: no owner.");
    return TRUE;
  }

  /* tell the socket that it has idled out, and close it */
  text_to_socket(Sock, "You have idled out...\n\n\r");
  close_socket(Sock, FALSE);

  /* since we closed the socket, all events owned
   * by that socket has been dequeued, and we need
   * to return TRUE, so the caller knows this.
   */
  return TRUE;
}
