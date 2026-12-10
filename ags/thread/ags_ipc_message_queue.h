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

#ifndef __AGS_IPC_MESSAGE_QUEUE_H__
#define __AGS_IPC_MESSAGE_QUEUE_H__

#include <glib.h>
#include <glib-object.h>

#include <gio/gio.h>

#include <libxml/tree.h>

#include <ags/thread/ags_message_queue.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_MESSAGE_QUEUE                (ags_ipc_message_queue_get_type())
#define AGS_IPC_MESSAGE_QUEUE(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_MESSAGE_QUEUE, AgsIPCMessageQueue))
#define AGS_IPC_MESSAGE_QUEUE_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST(class, AGS_TYPE_IPC_MESSAGE_QUEUE, AgsIPCMessageQueue))
#define AGS_IS_IPC_MESSAGE_QUEUE(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_MESSAGE_QUEUE))
#define AGS_IS_IPC_MESSAGE_QUEUE_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_MESSAGE_QUEUE))
#define AGS_IPC_MESSAGE_QUEUE_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS(obj, AGS_TYPE_IPC_MESSAGE_QUEUE, AgsIPCMessageQueueClass))

typedef struct _AgsIPCMessageQueue AgsIPCMessageQueue;
typedef struct _AgsIPCMessageQueueClass AgsIPCMessageQueueClass;

struct _AgsIPCMessageQueue
{
  AgsMessageQueue message_queue;
};

struct _AgsIPCMessageQueueClass
{
  AgsMessageQueueClass message_queue;
};

GType ags_ipc_message_queue_get_type();

/* instance */
AgsIPCMessageQueue* ags_ipc_message_queue_new(gchar *sender_namespace);

G_END_DECLS

#endif /*__AGS_IPC_MESSAGE_QUEUE_H__*/
