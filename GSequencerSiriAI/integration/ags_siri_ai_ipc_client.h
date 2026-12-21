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

#ifndef __AGS_SIRI_AI_IPC_CLIENT_H__
#define __AGS_SIRI_AI_IPC_CLIENT_H__

#include <glib.h>
#include <glib-object.h>

#include <gio/gio.h>

G_BEGIN_DECLS

#define AGS_TYPE_SIRI_AI_IPC_CLIENT                (ags_siri_ai_ipc_client_get_type())
#define AGS_SIRI_AI_IPC_CLIENT(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_SIRI_AI_IPC_CLIENT, AgsSiriAIIPCClient))
#define AGS_SIRI_AI_IPC_CLIENT_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST(class, AGS_TYPE_SIRI_AI_IPC_CLIENT, AgsSiriAIIPCClient))
#define AGS_IS_SIRI_AI_IPC_CLIENT(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_SIRI_AI_IPC_CLIENT))
#define AGS_IS_SIRI_AI_IPC_CLIENT_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_SIRI_AI_IPC_CLIENT))
#define AGS_SIRI_AI_IPC_CLIENT_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS(obj, AGS_TYPE_SIRI_AI_IPC_CLIENT, AgsSiriAIIPCClientClass))

#define AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(obj) (&(((AgsSiriAIIPCClient *) obj)->obj_mutex))
  
#define AGS_SIRI_AI_IPC_CLIENT_DEFAULT_MAX_CONNECTIONS (10)

typedef struct _AgsSiriAIIPCClient AgsSiriAIIPCClient;
typedef struct _AgsSiriAIIPCClientClass AgsSiriAIIPCClientClass;

typedef enum{
  AGS_SIRI_AI_IPC_CLIENT_CONNECTED       = 1,
}AgsSiriAIIPCClientFlags;

struct _AgsSiriAIIPCClient
{
  GObject gobject;

  AgsSiriAIIPCClientFlags flags;
  
  GRecMutex obj_mutex;

  gchar *socket_path;

  int unix_fd;
  
  GSocket *unix_socket;

  GSocketAddress *socket_address;
};

struct _AgsSiriAIIPCClientClass
{
  GObjectClass gobject;
};

GType ags_siri_ai_ipc_client_get_type();
GType ags_siri_ai_ipc_client_flags_get_type();

/* flags */
gboolean ags_siri_ai_ipc_client_test_flags(AgsSiriAIIPCClient *siri_ai_ipc_client,
					   AgsSiriAIIPCClientFlags flags);
void ags_siri_ai_ipc_client_set_flags(AgsSiriAIIPCClient *siri_ai_ipc_client,
				      AgsSiriAIIPCClientFlags flags);
void ags_siri_ai_ipc_client_unset_flags(AgsSiriAIIPCClient *siri_ai_ipc_client,
					AgsSiriAIIPCClientFlags flags);

/* fields */
gchar* ags_siri_ai_ipc_client_get_socket_path(AgsSiriAIIPCClient *siri_ai_ipc_client);
void ags_siri_ai_ipc_client_set_socket_path(AgsSiriAIIPCClient *siri_ai_ipc_client,
					    gchar *socket_path);

/* functions */
void ags_siri_ai_ipc_client_open(AgsSiriAIIPCClient *siri_ai_ipc_client);
void ags_siri_ai_ipc_client_close(AgsSiriAIIPCClient *siri_ai_ipc_client);

void ags_siri_ai_ipc_client_write(AgsSiriAIIPCClient *siri_ai_ipc_client,
				  gchar *mime_header,
				  gchar *method,
				  gchar *context_path,
				  gchar *buffer,
				  gint buffer_length);

/* instance */
AgsSiriAIIPCClient* ags_siri_ai_ipc_client_new(gchar *socket_path);

G_END_DECLS

#endif /*__AGS_SIRI_AI_IPC_CLIENT_H__*/
