/* GSequencer - Advanced GTK Sequencer
 * Copyright (C) 2005-2026 Joël Krähemann
 *
 * This file is part of GSequencer.
 *
 * GSequencer is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * GSequencer is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GSequencer.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef __AGS_IPC_MESSAGE_H__
#define __AGS_IPC_MESSAGE_H__

#include <glib.h>
#include <glib-object.h>

#include <gio/gio.h>

#include <ags/thread/ags_ipc_connection.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_MESSAGE                (ags_ipc_message_get_type ())
#define AGS_IPC_MESSAGE(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_MESSAGE, AgsIPCMessage))
#define AGS_IPC_MESSAGE_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST((class), AGS_TYPE_IPC_MESSAGE, AgsIPCMessageClass))
#define AGS_IS_IPC_MESSAGE(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_MESSAGE))
#define AGS_IS_IPC_MESSAGE_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_MESSAGE))
#define AGS_IPC_MESSAGE_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS ((obj), AGS_TYPE_IPC_MESSAGE, AgsIPCMessageClass))

#define AGS_IPC_MESSAGE_GET_OBJ_MUTEX(obj) (&(((AgsIPCMessage *) obj)->obj_mutex))

typedef struct _AgsIPCMessage AgsIPCMessage;
typedef struct _AgsIPCMessageClass AgsIPCMessageClass;

struct _AgsIPCMessage
{
  GObject gobject;

  guint flags;
  
  GRecMutex obj_mutex;

  AgsIPCConnection *ipc_connection;
  
  gint32 tv_sec;
  gint32 tv_fraction;
  gboolean immediately;

  guint message_size;

  guchar *message;
};

struct _AgsIPCMessageClass
{
  GObjectClass gobject;
};

GType ags_ipc_message_get_type(void);

gint ags_ipc_message_sort_func(gconstpointer a,
			       gconstpointer b);

/* instance */
AgsIPCMessage* ags_ipc_message_new();

G_END_DECLS

#endif /*__AGS_IPC_MESSAGE_H__*/
