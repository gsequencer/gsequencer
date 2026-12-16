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

#ifndef __AGS_IPC_SERVER_H__
#define __AGS_IPC_SERVER_H__

#include <glib.h>
#include <glib-object.h>

#include <gio/gio.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_SERVER                (ags_ipc_server_get_type())
#define AGS_IPC_SERVER(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_SERVER, AgsIPCServer))
#define AGS_IPC_SERVER_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST(class, AGS_TYPE_IPC_SERVER, AgsIPCServer))
#define AGS_IS_IPC_SERVER(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_SERVER))
#define AGS_IS_IPC_SERVER_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_SERVER))
#define AGS_IPC_SERVER_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS(obj, AGS_TYPE_IPC_SERVER, AgsIPCServerClass))

#define AGS_IPC_SERVER_GET_OBJ_MUTEX(obj) (&(((AgsIPCServer *) obj)->obj_mutex))
  
#define AGS_IPC_SERVER_DEFAULT_MAX_CONNECTIONS (10)

typedef struct _AgsIPCServer AgsIPCServer;
typedef struct _AgsIPCServerClass AgsIPCServerClass;

typedef enum{
  AGS_IPC_SERVER_STARTED       = 1,
  AGS_IPC_SERVER_RUNNING       = 1 <<  1,
  AGS_IPC_SERVER_TERMINATING   = 1 <<  2,
  AGS_IPC_SERVER_AUTO_START    = 1 <<  3,
}AgsIPCServerFlags;

struct _AgsIPCServer
{
  GObject gobject;

  AgsIPCServerFlags flags;
  
  GRecMutex obj_mutex;
  
  gint max_connections;

  gchar *socket_path;

  int unix_fd;
  
  GSocket *unix_socket;

  GSocketAddress *socket_address;
  
  struct timespec *accept_delay;
  struct timespec *dispatch_delay;

  GThread *listen_thread;
  GThread *dispatch_thread;
  
  GList *connection;
  
  GObject *front_controller;
  
  GList *controller;
};

struct _AgsIPCServerClass
{
  GObjectClass gobject;

  void (*start)(AgsIPCServer *ipc_server);
  void (*stop)(AgsIPCServer *ipc_server);
  
  gboolean (*listen)(AgsIPCServer *ipc_server);
  
  void (*dispatch)(AgsIPCServer *ipc_server);
};

GType ags_ipc_server_get_type();
GType ags_ipc_server_flags_get_type();

/* flags */
gboolean ags_ipc_server_test_flags(AgsIPCServer *ipc_server,
				   AgsIPCServerFlags flags);
void ags_ipc_server_set_flags(AgsIPCServer *ipc_server,
			      AgsIPCServerFlags flags);
void ags_ipc_server_unset_flags(AgsIPCServer *ipc_server,
				AgsIPCServerFlags flags);

/* fields */
gint ags_ipc_server_get_max_connections(AgsIPCServer *ipc_server);
void ags_ipc_server_set_max_connections(AgsIPCServer *ipc_server,
					gint max_connections);

gchar* ags_ipc_server_get_socket_path(AgsIPCServer *ipc_server);
void ags_ipc_server_set_socket_path(AgsIPCServer *ipc_server,
				    gchar *socket_path);

void ags_ipc_server_add_connection(AgsIPCServer *ipc_server,
				   GObject *ipc_connection);
void ags_ipc_server_remove_connection(AgsIPCServer *ipc_server,
				      GObject *ipc_connection);

GList* ags_ipc_server_get_controller(AgsIPCServer *ipc_server);
void ags_ipc_server_add_controller(AgsIPCServer *ipc_server,
				   GObject *ipc_controller);
void ags_ipc_server_remove_controller(AgsIPCServer *ipc_server,
				      GObject *ipc_controller);

void ags_ipc_server_add_default_controller(AgsIPCServer *ipc_server);

/* events */
void ags_ipc_server_start(AgsIPCServer *ipc_server);
void ags_ipc_server_stop(AgsIPCServer *ipc_server);

gboolean ags_ipc_server_listen(AgsIPCServer *ipc_server);

void ags_ipc_server_dispatch(AgsIPCServer *ipc_server);

/* instance */
AgsIPCServer* ags_ipc_server_new(gchar *socket_path,
				 gint max_connections);

G_END_DECLS

#endif /*__AGS_IPC_SERVER_H__*/
