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

#ifndef __AGS_IPC_RESPONSE_H__
#define __AGS_IPC_RESPONSE_H__

#include <glib.h>
#include <glib-object.h>

#include <time.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_RESPONSE                (ags_ipc_response_get_type ())
#define AGS_IPC_RESPONSE(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_IPC_RESPONSE, AgsIPCResponse))
#define AGS_IPC_RESPONSE_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST((class), AGS_TYPE_IPC_RESPONSE, AgsIPCResponseClass))
#define AGS_IS_IPC_RESPONSE(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_IPC_RESPONSE))
#define AGS_IS_IPC_RESPONSE_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_IPC_RESPONSE))
#define AGS_IPC_RESPONSE_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS ((obj), AGS_TYPE_IPC_RESPONSE, AgsIPCResponseClass))

#define AGS_IPC_RESPONSE_GET_OBJ_MUTEX(obj) (&(((AgsIPCResponse *) obj)->obj_mutex))

#define AGS_IPC_RESPONSE_ERROR_MESSAGE_SERVER_FAILURE "server failure"
#define AGS_IPC_RESPONSE_ERROR_MESSAGE_MALFORMED_REQUEST "malformed request"
#define AGS_IPC_RESPONSE_ERROR_MESSAGE_UNKNOWN_PATH "unknown path"
#define AGS_IPC_RESPONSE_ERROR_MESSAGE_UNKNOWN_ARGUMENT "unknown argument"
#define AGS_IPC_RESPONSE_ERROR_MESSAGE_MISSING_INDEX "missing index"
#define AGS_IPC_RESPONSE_ERROR_MESSAGE_CHUNK_SIZE_EXCEEDED "chunk size exceeded"

#define AGS_IPC_RESPONSE_DEFAULT_CHUNK_SIZE (131072)

typedef struct _AgsIPCResponse AgsIPCResponse;
typedef struct _AgsIPCResponseClass AgsIPCResponseClass;

/**
 * AgsIPCResponseFlags:
 * @AGS_IPC_RESPONSE_EMPTY: is empty
 * @AGS_IPC_RESPONSE_OK: is OK
 * @AGS_IPC_RESPONSE_ERROR: has error
 * 
 * Enum values to configure IPC response.
 */
typedef enum{
  AGS_IPC_RESPONSE_EMPTY     = 1,
  AGS_IPC_RESPONSE_OK        = 1 <<  1,
  AGS_IPC_RESPONSE_ERROR     = 1 <<  2,
}AgsIPCResponseFlags;

struct _AgsIPCResponse
{
  GObject gobject;

  AgsIPCResponseFlags flags;
  
  GRecMutex obj_mutex;

  guchar *packet;
  guint packet_size;

  gchar *error_message;

  GObject *ipc_message;

  struct timespec *creation_time;
};

struct _AgsIPCResponseClass
{
  GObjectClass gobject;
};

GType ags_ipc_response_get_type(void);

gboolean ags_ipc_response_test_flags(AgsIPCResponse *ipc_response, AgsIPCResponseFlags flags);
void ags_ipc_response_set_flags(AgsIPCResponse *ipc_response, AgsIPCResponseFlags flags);
void ags_ipc_response_unset_flags(AgsIPCResponse *ipc_response, AgsIPCResponseFlags flags);

AgsIPCResponse* ags_ipc_response_new();

G_END_DECLS

#endif /*__AGS_IPC_RESPONSE_H__*/
