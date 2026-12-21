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

#include <GSequencerSiriAI/integration/ags_siri_ai_ipc_client.h>

#include <ags/libags-log.h>

#include <ags/lib/ags_time.h>

#include <gio/gio.h>

#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <ags/i18n.h>

static void ags_siri_ai_ipc_client_class_init(AgsSiriAIIPCClientClass *siri_ai_ipc_client);
static void ags_siri_ai_ipc_client_init(AgsSiriAIIPCClient *siri_ai_ipc_client);
static void ags_siri_ai_ipc_client_set_property(GObject *gobject,
						guint prop_id,
						const GValue *value,
						GParamSpec *param_spec);
static void ags_siri_ai_ipc_client_get_property(GObject *gobject,
						guint prop_id,
						GValue *value,
						GParamSpec *param_spec);
static void ags_siri_ai_ipc_client_dispose(GObject *gobject);
static void ags_siri_ai_ipc_client_finalize(GObject *gobject);

#define AGS_SIRI_AI_IPC_CLIENT_ADDRESS_PATTERN_VALID_CHARS_PATTERN "([a-zA-Z \\#\\*\\,\\/\\?\\[\\]\\{\\}]+)"

#define AGS_SIRI_AI_IPC_CLIENT_SLIP_CHUNK_LENGTH (8192)

#define AGS_SIRI_AI_IPC_CLIENT_SLIP_END (192)
#define AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC (219)
#define AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC_END (220)
#define AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC_ESC (221)

guchar* ags_siri_ai_ipc_client_slip_encode(guchar *ipc_buffer,
					   guint buffer_length,
					   guint *returned_buffer_length);

/**
 * SECTION:ags_siri_ai_ipc_client
 * @short_description: the IPC client
 * @title: AgsSiriAIIPCClient
 * @section_id:
 * @include: ags/thread/ags_siri_ai_ipc_client.h
 *
 * #AgsSiriAIIPCClient is a IPC client capable to send IPC commands to GSequencer.
 */

enum{
  PROP_0,
  PROP_SOCKET_PATH,
};

static gpointer ags_siri_ai_ipc_client_parent_class = NULL;

static AgsLogger *logger = NULL;

GType
ags_siri_ai_ipc_client_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_siri_ai_ipc_client = 0;

    static const GTypeInfo ags_siri_ai_ipc_client_info = {
      sizeof (AgsSiriAIIPCClientClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_siri_ai_ipc_client_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsSiriAIIPCClient),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_siri_ai_ipc_client_init,
    };

    ags_type_siri_ai_ipc_client = g_type_register_static(G_TYPE_OBJECT,
							 "AgsSiriAIIPCClient",
							 &ags_siri_ai_ipc_client_info,
							 0);

    g_once_init_leave(&g_define_type_id__static, ags_type_siri_ai_ipc_client);
  }

  return(g_define_type_id__static);
}

GType
ags_siri_ai_ipc_client_flags_get_type()
{
  static gsize g_flags_type_id__static;

  if(g_once_init_enter(&g_flags_type_id__static)){
    static const GFlagsValue values[] = {
      { AGS_SIRI_AI_IPC_CLIENT_CONNECTED, "AGS_SIRI_AI_IPC_CLIENT_CONNECTED", "siri-ai-ipc-client-connected" },
      { 0, NULL, NULL }
    };

    GType g_flags_type_id = g_flags_register_static(g_intern_static_string("AgsSiriAIIPCClientFlags"), values);

    g_once_init_leave(&g_flags_type_id__static, g_flags_type_id);
  }
  
  return(g_flags_type_id__static);
}

void
ags_siri_ai_ipc_client_class_init(AgsSiriAIIPCClientClass *siri_ai_ipc_client)
{
  GObjectClass *gobject;

  GParamSpec *param_spec;

  ags_siri_ai_ipc_client_parent_class = g_type_class_peek_parent(siri_ai_ipc_client);

  /* GObjectClass */
  gobject = (GObjectClass *) siri_ai_ipc_client;

  gobject->set_property = ags_siri_ai_ipc_client_set_property;
  gobject->get_property = ags_siri_ai_ipc_client_get_property;

  gobject->dispose = ags_siri_ai_ipc_client_dispose;
  gobject->finalize = ags_siri_ai_ipc_client_finalize;

  /* properties */
  /**
   * AgsSiriAIIPCClient:socket-path:
   *
   * The assigned socket-path.
   * 
   * Since: 9.6.0
   */
  param_spec = g_param_spec_string("socket-path",
				   i18n_pspec("max connections of IPC message queue"),
				   i18n_pspec("The max connections of IPC message queue running"),
				   NULL,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_SOCKET_PATH,
				  param_spec);

  /* AgsSiriAIIPCClientClass */
}

void
ags_siri_ai_ipc_client_init(AgsSiriAIIPCClient *siri_ai_ipc_client)
{
  if(logger == NULL){
    logger = ags_logger_new(NULL,
			    AGS_LOGGER_GENERIC_SCOPE,
			    NULL,
			    AGS_TYPE_SIRI_AI_IPC_CLIENT);
  }
  
  siri_ai_ipc_client->flags = 0;
  
  g_rec_mutex_init(&(siri_ai_ipc_client->obj_mutex));

  siri_ai_ipc_client->socket_path = NULL;

  siri_ai_ipc_client->unix_fd = -1;

  siri_ai_ipc_client->unix_socket = NULL;

  siri_ai_ipc_client->socket_address = NULL;
}

void
ags_siri_ai_ipc_client_set_property(GObject *gobject,
				    guint prop_id,
				    const GValue *value,
				    GParamSpec *param_spec)
{
  AgsSiriAIIPCClient *siri_ai_ipc_client;

  GRecMutex *siri_ai_ipc_client_mutex;
  
  siri_ai_ipc_client = AGS_SIRI_AI_IPC_CLIENT(gobject);

  /* get IPC message queue mutex */
  siri_ai_ipc_client_mutex = AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(siri_ai_ipc_client);
  
  switch(prop_id){
  case PROP_SOCKET_PATH:
    {
      gchar *socket_path;

      socket_path = g_value_get_string(value);

      //      g_rec_mutex_lock(siri_ai_ipc_client_mutex);
      
      if(socket_path == siri_ai_ipc_client->socket_path){
	//	g_rec_mutex_unlock(siri_ai_ipc_client_mutex);
	
	return;
      }
      
      g_free(siri_ai_ipc_client->socket_path);

      siri_ai_ipc_client->socket_path = g_strdup(socket_path);

      //      g_rec_mutex_unlock(siri_ai_ipc_client_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_siri_ai_ipc_client_get_property(GObject *gobject,
				    guint prop_id,
				    GValue *value,
				    GParamSpec *param_spec)
{
  AgsSiriAIIPCClient *siri_ai_ipc_client;

  GRecMutex *siri_ai_ipc_client_mutex;
  
  siri_ai_ipc_client = AGS_SIRI_AI_IPC_CLIENT(gobject);

  /* get IPC message queue mutex */
  siri_ai_ipc_client_mutex = AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(siri_ai_ipc_client);

  switch(prop_id){
  case PROP_SOCKET_PATH:
    {
      //      g_rec_mutex_lock(siri_ai_ipc_client_mutex);

      g_value_set_string(value, siri_ai_ipc_client->socket_path);
  
      //      g_rec_mutex_unlock(siri_ai_ipc_client_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_siri_ai_ipc_client_dispose(GObject *gobject)
{
  AgsSiriAIIPCClient *siri_ai_ipc_client;

  siri_ai_ipc_client = AGS_SIRI_AI_IPC_CLIENT(gobject);

  /* call parent */
  G_OBJECT_CLASS(ags_siri_ai_ipc_client_parent_class)->dispose(gobject);
}

void
ags_siri_ai_ipc_client_finalize(GObject *gobject)
{
  AgsSiriAIIPCClient *siri_ai_ipc_client;

  siri_ai_ipc_client = AGS_SIRI_AI_IPC_CLIENT(gobject);

  g_free(siri_ai_ipc_client->socket_path);
  
  /* call parent */
  G_OBJECT_CLASS(ags_siri_ai_ipc_client_parent_class)->finalize(gobject);
}


/**
 * ags_siri_ai_ipc_client_test_flags:
 * @siri_ai_ipc_client: the #AgsSiriAIIPCClient
 * @flags: the flags
 *
 * Test @flags to be set on @siri_ai_ipc_client.
 * 
 * Returns: %TRUE if flags are set, else %FALSE
 *
 * Since: 9.6.0
 */
gboolean
ags_siri_ai_ipc_client_test_flags(AgsSiriAIIPCClient *siri_ai_ipc_client, AgsSiriAIIPCClientFlags flags)
{
  gboolean retval;  
  
  GRecMutex *siri_ai_ipc_client_mutex;

  if(!AGS_IS_SIRI_AI_IPC_CLIENT(siri_ai_ipc_client)){
    return(FALSE);
  }

  /* get siri_ai_ipc_client mutex */
  siri_ai_ipc_client_mutex = AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(siri_ai_ipc_client);

  /* test */
  //  g_rec_mutex_lock(siri_ai_ipc_client_mutex);

  retval = ((flags & (siri_ai_ipc_client->flags)) != 0) ? TRUE: FALSE;
  
  //  g_rec_mutex_unlock(siri_ai_ipc_client_mutex);

  return(retval);
}

/**
 * ags_siri_ai_ipc_client_set_flags:
 * @siri_ai_ipc_client: the #AgsSiriAIIPCClient
 * @flags: the flags
 *
 * Set flags.
 * 
 * Since: 9.6.0
 */
void
ags_siri_ai_ipc_client_set_flags(AgsSiriAIIPCClient *siri_ai_ipc_client, AgsSiriAIIPCClientFlags flags)
{
  GRecMutex *siri_ai_ipc_client_mutex;

  if(!AGS_IS_SIRI_AI_IPC_CLIENT(siri_ai_ipc_client)){
    return;
  }

  /* get siri_ai_ipc_client mutex */
  siri_ai_ipc_client_mutex = AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(siri_ai_ipc_client);

  /* set flags */
  //  g_rec_mutex_lock(siri_ai_ipc_client_mutex);

  siri_ai_ipc_client->flags = (flags | (siri_ai_ipc_client->flags));

  //  g_rec_mutex_unlock(siri_ai_ipc_client_mutex);
}

/**
 * ags_siri_ai_ipc_client_unset_flags:
 * @siri_ai_ipc_client: the #AgsSiriAIIPCClient
 * @flags: the flags
 *
 * Unset flags.
 * 
 * Since: 9.6.0
 */
void
ags_siri_ai_ipc_client_unset_flags(AgsSiriAIIPCClient *siri_ai_ipc_client, AgsSiriAIIPCClientFlags flags)
{
  GRecMutex *siri_ai_ipc_client_mutex;

  if(!AGS_IS_SIRI_AI_IPC_CLIENT(siri_ai_ipc_client)){
    return;
  }

  /* get siri_ai_ipc_client mutex */
  siri_ai_ipc_client_mutex = AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(siri_ai_ipc_client);

  /* set flags */
  //  g_rec_mutex_lock(siri_ai_ipc_client_mutex);

  siri_ai_ipc_client->flags = ((~flags) & (siri_ai_ipc_client->flags));

  //  g_rec_mutex_unlock(siri_ai_ipc_client_mutex);
}

gchar*
ags_siri_ai_ipc_client_get_socket_path(AgsSiriAIIPCClient *siri_ai_ipc_client)
{
  gchar *socket_path;
  
  if(!AGS_IS_SIRI_AI_IPC_CLIENT(siri_ai_ipc_client)){
    return(NULL);
  }

  socket_path = NULL;

  g_object_get(siri_ai_ipc_client,
	       "socket-path", &socket_path,
	       NULL);
  
  return(socket_path);
}

void
ags_siri_ai_ipc_client_set_socket_path(AgsSiriAIIPCClient *siri_ai_ipc_client,
				       gchar *socket_path)
{
  if(!AGS_IS_SIRI_AI_IPC_CLIENT(siri_ai_ipc_client)){
    return;
  }

  g_object_set(siri_ai_ipc_client,
	       "socket-path", socket_path,
	       NULL);
}

void
ags_siri_ai_ipc_client_open(AgsSiriAIIPCClient *siri_ai_ipc_client)
{
  GRecMutex *siri_ai_ipc_client_mutex;

  GError *error;
  
  if(!AGS_IS_SIRI_AI_IPC_CLIENT(siri_ai_ipc_client) ||
     ags_siri_ai_ipc_client_test_flags(siri_ai_ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED)){
    return;
  }

  /* get siri ai IPC client mutex */
  siri_ai_ipc_client_mutex = AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(siri_ai_ipc_client);

  /* create socket */
  //  g_rec_mutex_lock(siri_ai_ipc_client_mutex);

  error = NULL;
  siri_ai_ipc_client->unix_socket = g_socket_new(G_SOCKET_FAMILY_UNIX,
						 G_SOCKET_TYPE_STREAM,
						 G_SOCKET_PROTOCOL_DEFAULT,
						 &error);
  
  if(error != NULL){
    if(siri_ai_ipc_client->unix_socket != NULL){
      g_object_unref(siri_ai_ipc_client->unix_socket);
    }

    siri_ai_ipc_client->unix_socket = NULL;
    
    ags_logger_flog(logger,
		    AGS_LOGGER_GENERIC_SCOPE,
		    AGS_LOGGER_CRITICAL,		      
		    "GSequencerIntents Siri AI IPC Client - %s", error->message);

    g_error_free(error);

    return;
  }
  
  siri_ai_ipc_client->unix_fd = g_socket_get_fd(siri_ai_ipc_client->unix_socket);

  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,		      
		  "GSequencerIntents Siri AI IPC Client - socket path = %s", siri_ai_ipc_client->socket_path);

  siri_ai_ipc_client->socket_address = g_unix_socket_address_new(siri_ai_ipc_client->socket_path);

  error = NULL;
  g_socket_connect(siri_ai_ipc_client->unix_socket,
		   siri_ai_ipc_client->socket_address,
		   NULL,
		   &error);
  
  if(error != NULL){
    if(siri_ai_ipc_client->unix_socket != NULL){
      g_object_unref(siri_ai_ipc_client->unix_socket);
    }

    if(siri_ai_ipc_client->socket_address != NULL){
      g_object_unref(siri_ai_ipc_client->socket_address);
    }
    
    siri_ai_ipc_client->unix_socket = NULL;

    siri_ai_ipc_client->unix_fd = -1;

    siri_ai_ipc_client->socket_address = NULL;
    
    ags_logger_flog(logger,
		    AGS_LOGGER_GENERIC_SCOPE,
		    AGS_LOGGER_CRITICAL,		      
		    "GSequencerIntents Siri AI IPC Client - %s", error->message);

    g_error_free(error);

    return;
  }
  
  //  g_rec_mutex_unlock(siri_ai_ipc_client_mutex);
  
  ags_siri_ai_ipc_client_set_flags(siri_ai_ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED);

  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,		      
		  "GSequencerIntents Siri AI IPC Client - client connected");
}

void
ags_siri_ai_ipc_client_close(AgsSiriAIIPCClient *siri_ai_ipc_client)
{
  GRecMutex *siri_ai_ipc_client_mutex;

  GError *error;
  
  if(!AGS_IS_SIRI_AI_IPC_CLIENT(siri_ai_ipc_client) ||
     !ags_siri_ai_ipc_client_test_flags(siri_ai_ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED)){
    return;
  }

  ags_siri_ai_ipc_client_unset_flags(siri_ai_ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED);

  /* get siri ai IPC client mutex */
  siri_ai_ipc_client_mutex = AGS_SIRI_AI_IPC_CLIENT_GET_OBJ_MUTEX(siri_ai_ipc_client);

  /* create socket */
  //  g_rec_mutex_lock(siri_ai_ipc_client_mutex);

  error = NULL;
  g_socket_close(siri_ai_ipc_client->unix_socket,
		 &error);
    
  if(error != NULL){    
    ags_logger_flog(logger,
		    AGS_LOGGER_GENERIC_SCOPE,
		    AGS_LOGGER_CRITICAL,		      
		    "GSequencerIntents Siri AI IPC Client - %s", error->message);

    g_error_free(error);
  }
  
  if(siri_ai_ipc_client->unix_socket != NULL){
    g_object_unref(siri_ai_ipc_client->unix_socket);
  }

  if(siri_ai_ipc_client->socket_address != NULL){
    g_object_unref(siri_ai_ipc_client->socket_address);
  }
    
  siri_ai_ipc_client->unix_socket = NULL;

  siri_ai_ipc_client->unix_fd = -1;

  siri_ai_ipc_client->socket_address = NULL;
  
  //  g_rec_mutex_unlock(siri_ai_ipc_client_mutex);  

  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,		      
		  "GSequencerIntents Siri AI IPC Client - client closed");
}

guchar*
ags_siri_ai_ipc_client_slip_encode(guchar *ipc_buffer,
				   guint buffer_length,
				   guint *returned_buffer_length)
{
  guchar *slip_buffer;

  guint slip_buffer_length;
  guint i, j;
  
  slip_buffer_length = (guint) AGS_SIRI_AI_IPC_CLIENT_SLIP_CHUNK_LENGTH + 2;
  
  slip_buffer = (guchar *) malloc((slip_buffer_length + 3) * sizeof(guchar));

  slip_buffer[0] = AGS_SIRI_AI_IPC_CLIENT_SLIP_END;
  
  for(i = 0, j = 1; i < buffer_length; i++, j++){
    if(j + 2 >= slip_buffer_length){
      slip_buffer_length = slip_buffer_length + AGS_SIRI_AI_IPC_CLIENT_SLIP_CHUNK_LENGTH;
      slip_buffer = (guchar *) realloc(slip_buffer,
					      (slip_buffer_length + AGS_SIRI_AI_IPC_CLIENT_SLIP_CHUNK_LENGTH) * sizeof(guchar));
    }
    
    switch(ipc_buffer[i]){
    case AGS_SIRI_AI_IPC_CLIENT_SLIP_END:
      {
	slip_buffer[j] = AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC;
	j++;
	
	slip_buffer[j] = AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC_END;
      }
      break;
    case AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC:
      {
	slip_buffer[j] = AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC;
	j++;
	
	slip_buffer[j] = AGS_SIRI_AI_IPC_CLIENT_SLIP_ESC_ESC;
      }
      break;
    default:
      {
	slip_buffer[j] = ipc_buffer[i];
      }
    }
  }

  slip_buffer[j] = AGS_SIRI_AI_IPC_CLIENT_SLIP_END;
  slip_buffer[j + 1] = '\0';

  if(returned_buffer_length != NULL){
    *returned_buffer_length = j + 1;
  }
  
  return(slip_buffer);
}

void
ags_siri_ai_ipc_client_write(AgsSiriAIIPCClient *siri_ai_ipc_client,
			     gchar *mime_header,
			     gchar *method,
			     gchar *context_path,
			     gchar *buffer,
			     gint buffer_length)
{
  gchar *header;
  gchar *data;
  guchar *slip_buffer;

  guint header_length;
  guint data_length;
  guint slip_buffer_length;

  gssize bytes_sent;
  gsize offset;
  
  GError *error;
  
  if(!ags_siri_ai_ipc_client_test_flags(siri_ai_ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED) ||
     mime_header == NULL ||
     method == NULL ||
     context_path == NULL){
    return;
  }

  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,		      
		  "GSequencerIntents Siri AI IPC Client - client write method=%s", method);

  if(buffer_length < 0){
    buffer_length = strlen(buffer);
  }

  header_length = strlen(mime_header) + 1 + strlen("method=") + strlen(method) + 1 + strlen("context-path=") + strlen(context_path) + 2;

  header = g_strdup_printf("%s\nmethod=%s\ncontext-path=%s\n\n",
			   mime_header,
			   method,
			   context_path);

  header_length = strlen(header);

  data = g_strconcat(header,
		     buffer,
		     NULL);
  
  data_length = strlen(data);

  slip_buffer_length = 0;
  slip_buffer = ags_siri_ai_ipc_client_slip_encode((guchar *) data,
						   data_length,
						   &slip_buffer_length);

  for(offset = 0; offset < slip_buffer_length;){
    error = NULL;
    bytes_sent = g_socket_send(siri_ai_ipc_client->unix_socket,
			       (gchar *) slip_buffer,
			       slip_buffer_length,
			       NULL,
			       &error);
    
    if(error != NULL){
      ags_logger_flog(logger,
		      AGS_LOGGER_GENERIC_SCOPE,
		      AGS_LOGGER_CRITICAL,		      
		      "GSequencerIntents Siri AI IPC Client - %s", error->message);
      
      g_error_free(error);
    }

    if(bytes_sent < 0){
      break;
    }

    if(bytes_sent == 0){
      break;
    }
    
    offset += bytes_sent;
  }
  
  if(bytes_sent != slip_buffer_length){
    ags_logger_flog(logger,
		    AGS_LOGGER_GENERIC_SCOPE,
		    AGS_LOGGER_WARNING,		      
		    "GSequencerIntents Siri AI IPC Client - bytes sent doesn't match buffer length");
  }

  g_free(header);
  g_free(data);
  g_free(slip_buffer);
}

/**
 * ags_siri_ai_ipc_client_new:
 * @socket_path: the socket path
 *
 * Create a new instance of #AgsSiriAIIPCClient
 * 
 * Returns: the #AgsSiriAIIPCClient instance
 *
 * Since: 9.6.0
 */
AgsSiriAIIPCClient*
ags_siri_ai_ipc_client_new(gchar *socket_path)
{
  AgsSiriAIIPCClient *siri_ai_ipc_client;

  siri_ai_ipc_client = (AgsSiriAIIPCClient *) g_object_new(AGS_TYPE_SIRI_AI_IPC_CLIENT,
							   "socket-path", socket_path,
							   NULL);

  return(siri_ai_ipc_client);
}
