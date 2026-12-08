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

#ifndef __AGS_IPC_FRONT_CONTROLLER_H__
#define __AGS_IPC_FRONT_CONTROLLER_H__

#include <glib.h>
#include <glib-object.h>

#include <ags/libags.h>

#include <ags/thread/controller/ags_ipc_controller.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_FRONT_CONTROLLER                (ags_ipc_front_controller_get_type())
#define AGS_IPC_FRONT_CONTROLLER(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_FRONT_CONTROLLER, AgsIPCFrontController))
#define AGS_IPC_FRONT_CONTROLLER_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST(class, AGS_TYPE_IPC_FRONT_CONTROLLER, AgsIPCFrontControllerClass))
#define AGS_IS_IPC_FRONT_CONTROLLER(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_FRONT_CONTROLLER))
#define AGS_IS_IPC_FRONT_CONTROLLER_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_FRONT_CONTROLLER))
#define AGS_IPC_FRONT_CONTROLLER_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS(obj, AGS_TYPE_IPC_FRONT_CONTROLLER, AgsIPCFrontControllerClass))

typedef struct _AgsIPCFrontController AgsIPCFrontController;
typedef struct _AgsIPCFrontControllerClass AgsIPCFrontControllerClass;

/**
 * AgsIPCFrontControllerFlags:
 * @AGS_IPC_FRONT_CONTROLLER_DELEGATE_STARTED: delegate started
 * @AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING: delegate running
 * @AGS_IPC_FRONT_CONTROLLER_DELEGATE_TERMINATING: delegate terminating
 *
 * Enum values to control the behavior or indicate internal state of #AgsIPCFrontController by
 * enable/disable as flags. 
 */
typedef enum{
  AGS_IPC_FRONT_CONTROLLER_DELEGATE_STARTED        = 1,
  AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING        = 1 <<  1,
  AGS_IPC_FRONT_CONTROLLER_DELEGATE_TERMINATING    = 1 <<  2,
}AgsIPCFrontControllerFlags;

struct _AgsIPCFrontController
{
  AgsIPCController ipc_controller;

  AgsIPCFrontControllerFlags flags;
  
  gint64 delegate_timeout;
  
  _Atomic gboolean do_reset;

  GMutex delegate_mutex;
  GCond delegate_cond;
  
  GThread *delegate_thread;

  GList *message;
};

struct _AgsIPCFrontControllerClass
{
  AgsIPCControllerClass ipc_controller;

  void (*start_delegate)(AgsIPCFrontController *ipc_front_controller);
  void (*stop_delegate)(AgsIPCFrontController *ipc_front_controller);

  gpointer (*do_request)(AgsIPCFrontController *ipc_front_controller,
			 AgsIPCConnection *ipc_connection,
			 guchar *packet, gsize packet_size);
};

GType ags_ipc_front_controller_get_type();
GType ags_ipc_front_controller_flags_get_type();

gboolean ags_ipc_front_controller_test_flags(AgsIPCFrontController *ipc_front_controller, AgsIPCFrontControllerFlags flags);
void ags_ipc_front_controller_set_flags(AgsIPCFrontController *ipc_front_controller, AgsIPCFrontControllerFlags flags);
void ags_ipc_front_controller_unset_flags(AgsIPCFrontController *ipc_front_controller, AgsIPCFrontControllerFlags flags);

void ags_ipc_front_controller_add_message(AgsIPCFrontController *ipc_front_controller,
					  GObject *message);
void ags_ipc_front_controller_remove_message(AgsIPCFrontController *ipc_front_controller,
					     GObject *message);

void ags_ipc_front_controller_start_delegate(AgsIPCFrontController *ipc_front_controller);
void ags_ipc_front_controller_stop_delegate(AgsIPCFrontController *ipc_front_controller);

gpointer ags_ipc_front_controller_do_request(AgsIPCFrontController *ipc_front_controller,
					     AgsIPCConnection *ipc_connection,
					     guchar *packet, gsize packet_size);

AgsIPCFrontController* ags_ipc_front_controller_new();

G_END_DECLS

#endif /*__AGS_IPC_FRONT_CONTROLLER_H__*/
