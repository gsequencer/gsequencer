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

#ifndef __AGS_IPC_CONNECTION_H__
#define __AGS_IPC_CONNECTION_H__

#include <glib.h>
#include <glib-object.h>

#include <gio/gio.h>

#include <ags/thread/ags_ipc_response.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_CONNECTION                (ags_ipc_connection_get_type ())
#define AGS_IPC_CONNECTION(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_CONNECTION, AgsIPCConnection))
#define AGS_IPC_CONNECTION_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST((class), AGS_TYPE_IPC_CONNECTION, AgsIPCConnectionClass))
#define AGS_IS_IPC_CONNECTION(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_CONNECTION))
#define AGS_IS_IPC_CONNECTION_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_CONNECTION))
#define AGS_IPC_CONNECTION_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS ((obj), AGS_TYPE_IPC_CONNECTION, AgsIPCConnectionClass))

#define AGS_IPC_CONNECTION_GET_OBJ_MUTEX(obj) (&(((AgsIPCConnection *) obj)->obj_mutex))

#define AGS_IPC_CONNECTION_TIMEOUT_USEC (250)
#define AGS_IPC_CONNECTION_DEAD_LINE_USEC (60000000)
#define AGS_IPC_CONNECTION_CHUNK_SIZE (131072)

#define AGS_IPC_CONNECTION_DEFAULT_CACHE_DATA_LENGTH (256)

typedef struct _AgsIPCConnection AgsIPCConnection;
typedef struct _AgsIPCConnectionClass AgsIPCConnectionClass;

/**
 * AgsIPCConnectionFlags:
 * @AGS_IPC_CONNECTION_ACTIVE: is active
 * 
 * Enum values to configure IPC connection.
 */
typedef enum{
  AGS_IPC_CONNECTION_ACTIVE     = 1,
}AgsIPCConnectionFlags;

struct _AgsIPCConnection
{
  GObject gobject;

  AgsIPCConnectionFlags flags;
  
  GRecMutex obj_mutex;

  GObject *ipc_server;
  
  int fd;

  GSocket *socket;

  struct timespec *start_time;

  guchar *cache_data;

  guint cache_data_length;
  
  guchar *buffer;
  guint allocated_buffer_size;
  
  guint read_count;
  gboolean has_valid_data;
  
  struct timespec *timeout_delay;
  struct timespec *timestamp;
};

struct _AgsIPCConnectionClass
{
  GObjectClass gobject;

  guchar* (*read_bytes)(AgsIPCConnection *ipc_connection,
			guint *data_length);
  gint64 (*write_response)(AgsIPCConnection *ipc_connection,
			   AgsIPCResponse *ipc_response);
  
  void (*close)(AgsIPCConnection *ipc_connection);
};

GType ags_ipc_connection_get_type(void);
GType ags_ipc_connection_flags_get_type();

gboolean ags_ipc_connection_test_flags(AgsIPCConnection *ipc_connection, AgsIPCConnectionFlags flags);
void ags_ipc_connection_set_flags(AgsIPCConnection *ipc_connection, AgsIPCConnectionFlags flags);
void ags_ipc_connection_unset_flags(AgsIPCConnection *ipc_connection, AgsIPCConnectionFlags flags);

gboolean ags_ipc_connection_timeout_expired(struct timespec *start_time,
					    struct timespec *timeout_delay);

/* events */
guchar* ags_ipc_connection_read_bytes(AgsIPCConnection *ipc_connection,
				      guint *data_length);

gint64 ags_ipc_connection_write_response(AgsIPCConnection *ipc_connection,
					 AgsIPCResponse *ipc_response);

void ags_ipc_connection_close(AgsIPCConnection *ipc_connection);

/* instance */
AgsIPCConnection* ags_ipc_connection_new(GObject *ipc_server);

G_END_DECLS

#endif /*__AGS_IPC_CONNECTION_H__*/
