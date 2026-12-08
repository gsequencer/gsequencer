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

#ifndef __AGS_IPC_CONTROLLER_H__
#define __AGS_IPC_CONTROLLER_H__

#include <glib.h>
#include <glib-object.h>

#include <ags/libags.h>

#include <ags/thread/ags_ipc_connection.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_CONTROLLER                (ags_ipc_controller_get_type())
#define AGS_IPC_CONTROLLER(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_CONTROLLER, AgsIPCController))
#define AGS_IPC_CONTROLLER_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST(class, AGS_TYPE_IPC_CONTROLLER, AgsIPCControllerClass))
#define AGS_IS_IPC_CONTROLLER(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_CONTROLLER))
#define AGS_IS_IPC_CONTROLLER_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_CONTROLLER))
#define AGS_IPC_CONTROLLER_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS(obj, AGS_TYPE_IPC_CONTROLLER, AgsIPCControllerClass))

#define AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(obj) (&(((AgsIPCController *) obj)->obj_mutex))

typedef struct _AgsIPCController AgsIPCController;
typedef struct _AgsIPCControllerClass AgsIPCControllerClass;

struct _AgsIPCController
{
  GObject gobject;

  GRecMutex obj_mutex;

  GObject *ipc_server;

  gchar *context_path;
};

struct _AgsIPCControllerClass
{
  GObjectClass gobject;
};

GType ags_ipc_controller_get_type();

AgsIPCController* ags_ipc_controller_new();

G_END_DECLS

#endif /*__AGS_IPC_CONTROLLER_H__*/
