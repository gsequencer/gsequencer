/* GSequencer - Advanced GTK Sequencer
 * Copyright (C) 2005-2022 Joël Krähemann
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

#ifndef __AGS_IPC_UTIL_H__
#define __AGS_IPC_UTIL_H__

#include <glib.h>
#include <glib-object.h>

G_BEGIN_DECLS

#define AGS_TYPE_IPC_UTIL         (ags_ipc_util_get_type())

#define AGS_IPC_UTIL_ADDRESS_PATTERN_VALID_CHARS_PATTERN "([a-zA-Z \\#\\*\\,\\/\\?\\[\\]\\{\\}]+)"

#define AGS_IPC_UTIL_SLIP_CHUNK_LENGTH (8192)

#define AGS_IPC_UTIL_SLIP_END (192)
#define AGS_IPC_UTIL_SLIP_ESC (219)
#define AGS_IPC_UTIL_SLIP_ESC_END (220)
#define AGS_IPC_UTIL_SLIP_ESC_ESC (221)

typedef struct _AgsIpcUtil AgsIpcUtil;

struct _AgsIpcUtil
{
  guint major;
  guint minor;
};

GType ags_ipc_util_get_type(void);

AgsIpcUtil* ags_ipc_util_alloc();
void ags_ipc_util_free(AgsIpcUtil *ipc_util);

AgsIpcUtil* ags_ipc_util_copy(AgsIpcUtil *ipc_util);

guchar* ags_ipc_util_meta_data(gchar *uri,
			       guint *meta_data_length);
guchar* ags_ipc_util_mime_header(gchar *uri,
				 guint *mime_header_length);

guchar* ags_ipc_util_slip_encode(guchar *ipc_buffer,
				 guint buffer_length,
				 guint *returned_buffer_length);
guchar* ags_ipc_util_slip_decode(guchar *slip_buffer,
				 guint slip_buffer_length,
				 guint *returned_buffer_length);

G_END_DECLS

#endif /*__AGS_IPC_UTIL_H__*/
