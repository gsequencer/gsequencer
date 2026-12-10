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

#include <ags/thread/ags_ipc_util.h>

#include <math.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#ifdef __APPLE__
#include <mach/clock.h>
#include <mach/mach.h>
#endif

/**
 * SECTION:ags_ipc_util
 * @short_description: IPC util
 * @title: AgsIpcUtil
 * @section_id:
 * @include: ags/audio/ipc/ags_ipc_util.h
 *
 * Utility functions for IPC.
 */

GType
ags_ipc_util_get_type(void)
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_util = 0;

    ags_type_ipc_util =
      g_boxed_type_register_static("AgsIpcUtil",
				   (GBoxedCopyFunc) ags_ipc_util_copy,
				   (GBoxedFreeFunc) ags_ipc_util_free);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_util);
  }

  return(g_define_type_id__static);
}

/**
 * ags_ipc_util_alloc:
 *
 * Allocate IPC util.
 *
 * Returns: (transfer full): the newly allocated #AgsIpcUtil-struct
 * 
 * Since: 9.5.1
 */
AgsIpcUtil*
ags_ipc_util_alloc()
{
  AgsIpcUtil *ipc_util;

  ipc_util = g_new0(AgsIpcUtil,
		    1);

  ipc_util->major = 1;
  ipc_util->minor = 0;
  
  return(ipc_util);
}

/**
 * ags_ipc_util_free:
 * @ipc_util: the IPC util
 *
 * Free IPC util.
 *
 * Since: 9.5.1
 */
void
ags_ipc_util_free(AgsIpcUtil *ipc_util)
{
  g_return_if_fail(ipc_util != NULL);
  
  g_free(ipc_util);
}

/**
 * ags_ipc_util_copy:
 * @ipc_util: the IPC util
 *
 * Copy IPC util.
 *
 * Returns: (transfer full): the newly allocated #AgsIpcUtil-struct
 * 
 * Since: 9.5.1
 */
AgsIpcUtil*
ags_ipc_util_copy(AgsIpcUtil *ipc_util)
{
  AgsIpcUtil *ptr;

  g_return_val_if_fail(ipc_util != NULL, NULL);

  ptr = ags_ipc_util_alloc();

  ptr->major = ipc_util->major;
  ptr->minor = ipc_util->minor;
  
  return(ptr);
}

/**
 * ags_ipc_util_meta_data:
 * @uri: the URI
 * @meta_data_length: the return location of meta data's length
 * 
 * Get meta data.
 * 
 * Returns: the byte array containing meta data
 * 
 * Since: 9.5.1
 */
guchar*
ags_ipc_util_meta_data(gchar *uri,
		       guint *meta_data_length)
{
  guchar *meta_data;
  
  meta_data = g_strdup_printf("framing=slip\nversion=1.0 | 1.1\nuri=%s\n",
			      uri);

  if(meta_data_length != NULL){
    *meta_data_length = strlen(meta_data);
  }
  
  return(meta_data);
}

/**
 * ags_ipc_util_mime_header:
 * @uri: the URI
 * @mime_header_length: the return location of MIME header's length
 * 
 * Get MIME header.
 * 
 * Returns: the byte array containing MIME header
 * 
 * Since: 9.5.1
 */
guchar*
ags_ipc_util_mime_header(gchar *uri,
			 guint *mime_header_length)
{
  guchar *mime_header;
  
  mime_header = g_strdup_printf("MIME-Version: 1.0\nContent-type: application/ipc;\nframing=slip\nversion=1.0 | 1.1\nuri=%s\n",
				uri);

  if(mime_header_length != NULL){
    *mime_header_length = strlen(mime_header);
  }
  
  return(mime_header);
}

/**
 * ags_ipc_util_slip_encode:
 * @ipc_buffer: the IPC buffer
 * @buffer_length: the IPC buffer's length
 * @returned_buffer_length: the returned buffer's length
 * 
 * Encode @ipc_buffer to be suitable for network transmission.
 * See SLIP (RFC1055).
 * 
 * Returns: the encoded byte array
 * 
 * Since: 9.5.1
 */
guchar*
ags_ipc_util_slip_encode(guchar *ipc_buffer,
			 guint buffer_length,
			 guint *returned_buffer_length)
{
  guchar *slip_buffer;

  guint slip_buffer_length;
  guint i, j;
  
  slip_buffer_length = (guint) AGS_IPC_UTIL_SLIP_CHUNK_LENGTH + 2;
  
  slip_buffer = (guchar *) malloc((slip_buffer_length + 3) * sizeof(guchar));

  slip_buffer[0] = AGS_IPC_UTIL_SLIP_END;
  
  for(i = 0, j = 1; i < buffer_length; i++, j++){
    if(j + 2 >= slip_buffer_length){
      slip_buffer_length = slip_buffer_length + AGS_IPC_UTIL_SLIP_CHUNK_LENGTH;
      slip_buffer = (guchar *) realloc(slip_buffer,
					      (slip_buffer_length + AGS_IPC_UTIL_SLIP_CHUNK_LENGTH) * sizeof(guchar));
    }
    
    switch(ipc_buffer[i]){
    case AGS_IPC_UTIL_SLIP_END:
      {
	slip_buffer[j] = AGS_IPC_UTIL_SLIP_ESC;
	j++;
	
	slip_buffer[j] = AGS_IPC_UTIL_SLIP_ESC_END;
      }
      break;
    case AGS_IPC_UTIL_SLIP_ESC:
      {
	slip_buffer[j] = AGS_IPC_UTIL_SLIP_ESC;
	j++;
	
	slip_buffer[j] = AGS_IPC_UTIL_SLIP_ESC_ESC;
      }
      break;
    default:
      {
	slip_buffer[j] = ipc_buffer[i];
      }
    }
  }

  slip_buffer[j] = AGS_IPC_UTIL_SLIP_END;
  slip_buffer[j + 1] = '\0';

  if(returned_buffer_length != NULL){
    *returned_buffer_length = j + 1;
  }
  
  return(slip_buffer);
}

/**
 * ags_ipc_util_slip_decode:
 * @slip_buffer: the SLIP encoded IPC buffer
 * @slip_buffer_length: the buffer length of SLIP encoded IPC buffer
 * @returned_buffer_length: the returned buffer's length
 * 
 * Decode @slip_buffer from SLIP encoded format.
 * See SLIP (RFC1055).
 * 
 * Returns: the IPC buffer as byte array
 * 
 * Since: 9.5.1
 */
guchar*
ags_ipc_util_slip_decode(guchar *slip_buffer,
			 guint slip_buffer_length,
			 guint *returned_buffer_length)
{
  guchar *ipc_buffer;

  guint buffer_length;
  guint i, j;

  buffer_length = slip_buffer_length;

  ipc_buffer = (guchar *) malloc((buffer_length + 1) * sizeof(guchar));

  for(i = 0, j = 1; j < slip_buffer_length; i++, j++){
    switch(slip_buffer[j]){
    case AGS_IPC_UTIL_SLIP_ESC:
      {
	j++;

	if(slip_buffer[j] == AGS_IPC_UTIL_SLIP_ESC_END){
	  ipc_buffer[i] = AGS_IPC_UTIL_SLIP_END;
	}else if(slip_buffer[j] == AGS_IPC_UTIL_SLIP_ESC_ESC){
	  ipc_buffer[i] = AGS_IPC_UTIL_SLIP_ESC;
	}
      }
      break;
    default:
      {
	ipc_buffer[i] = slip_buffer[j];
      }
    }
  }

  ipc_buffer[i] = '\0';
  
  if(returned_buffer_length != NULL){
    *returned_buffer_length = i - 1;
  }
  
  return(ipc_buffer);
}
