/* GSequencer - Advanced GTK Sequencer
 * Copyright (C) 2005-2026 Joël Krähemann
 *
 * This file is part of GSequencer.
 *
 * GSequencer is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as
 * published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * GSequencer is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with GSequencer.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef __AGS_IPC_SEND_CONTROLLER_H__
#define __AGS_IPC_SEND_CONTROLLER_H__

#include <glib.h>
#include <glib-object.h>

#include <ags/libags.h>

#include <ags/audio/ipc/controller/ags_ipc_controller.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_SEND_CONTROLLER                (ags_ipc_send_controller_get_type())
#define AGS_IPC_SEND_CONTROLLER(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_SEND_CONTROLLER, AgsIPCSendController))
#define AGS_IPC_SEND_CONTROLLER_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST(class, AGS_TYPE_IPC_SEND_CONTROLLER, AgsIPCSendControllerClass))
#define AGS_IS_IPC_SEND_CONTROLLER(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_SEND_CONTROLLER))
#define AGS_IS_IPC_SEND_CONTROLLER_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_SEND_CONTROLLER))
#define AGS_IPC_SEND_CONTROLLER_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS(obj, AGS_TYPE_IPC_SEND_CONTROLLER, AgsIPCSendControllerClass))

#define AGS_IPC_SEND_CONTROLLER_CONTEXT_PATH_LENGTH (8)

typedef struct _AgsIPCSendController AgsIPCSendController;
typedef struct _AgsIPCSendControllerClass AgsIPCSendControllerClass;

struct _AgsIPCSendController
{
  AgsIPCController ipc_controller;
};

struct _AgsIPCSendControllerClass
{
  AgsIPCControllerClass ipc_controller;

  gpointer (*send_data)(AgsIPCSendController *ipc_send_controller,
			AgsIPCConnection *ipc_connection,
			guchar *message, guint message_size);
};

GType ags_ipc_send_controller_get_type();

gpointer ags_ipc_send_controller_send_data(AgsIPCSendController *ipc_send_controller,
					   AgsIPCConnection *ipc_connection,
					   guchar *message, guint message_size);

AgsIPCSendController* ags_ipc_send_controller_new();

G_END_DECLS

#endif /*__AGS_IPC_SEND_CONTROLLER_H__*/
