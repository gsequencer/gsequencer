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

#include <ags/thread/ags_ipc_message_queue.h>

#include <ags/config.h>

#include <gio/gio.h>

#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <ags/i18n.h>

static void ags_ipc_message_queue_class_init(AgsIPCMessageQueueClass *ipc_message_queue);
static void ags_ipc_message_queue_init(AgsIPCMessageQueue *ipc_message_queue);
static void ags_ipc_message_queue_dispose(GObject *gobject);
static void ags_ipc_message_queue_finalize(GObject *gobject);


/**
 * SECTION:ags_ipc_message_queue
 * @short_description: the IPC message queue
 * @title: AgsIPCMessageQueue
 * @section_id:
 * @include: ags/thread/ags_ipc_message_queue.h
 *
 * #AgsIPCMessageQueue is a IPC capable message queue, it forwards messages
 * received from a UNIX socket.
 */

static gpointer ags_ipc_message_queue_parent_class = NULL;

GType
ags_ipc_message_queue_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_message_queue = 0;

    static const GTypeInfo ags_ipc_message_queue_info = {
      sizeof (AgsIPCMessageQueueClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_message_queue_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCMessageQueue),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_message_queue_init,
    };

    ags_type_ipc_message_queue = g_type_register_static(AGS_TYPE_MESSAGE_QUEUE,
							"AgsIPCMessageQueue",
							&ags_ipc_message_queue_info,
							0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_message_queue);
  }

  return(g_define_type_id__static);
}

void
ags_ipc_message_queue_class_init(AgsIPCMessageQueueClass *ipc_message_queue)
{
  GObjectClass *gobject;

  GParamSpec *param_spec;

  ags_ipc_message_queue_parent_class = g_type_class_peek_parent(ipc_message_queue);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_message_queue;

  gobject->dispose = ags_ipc_message_queue_dispose;
  gobject->finalize = ags_ipc_message_queue_finalize;
}

void
ags_ipc_message_queue_init(AgsIPCMessageQueue *ipc_message_queue)
{
  //empty
}

void
ags_ipc_message_queue_dispose(GObject *gobject)
{
  AgsIPCMessageQueue *ipc_message_queue;

  ipc_message_queue = AGS_IPC_MESSAGE_QUEUE(gobject);

  /* call parent */
  G_OBJECT_CLASS(ags_ipc_message_queue_parent_class)->dispose(gobject);
}

void
ags_ipc_message_queue_finalize(GObject *gobject)
{
  AgsIPCMessageQueue *ipc_message_queue;

  ipc_message_queue = AGS_IPC_MESSAGE_QUEUE(gobject);

  /* call parent */
  G_OBJECT_CLASS(ags_ipc_message_queue_parent_class)->finalize(gobject);
}

/**
 * ags_ipc_message_queue_new:
 * @sender_namespace: the sender namespace
 *
 * Create a new instance of #AgsIPCMessageQueue
 * 
 * Returns: the #AgsIPCMessageQueue instance
 *
 * Since: 9.5.1
 */
AgsIPCMessageQueue*
ags_ipc_message_queue_new(gchar *sender_namespace)
{
  AgsIPCMessageQueue *ipc_message_queue;

  ipc_message_queue = (AgsIPCMessageQueue *) g_object_new(AGS_TYPE_IPC_MESSAGE_QUEUE,
							  "sender-namespace", sender_namespace,
							  NULL);

  return(ipc_message_queue);
}
