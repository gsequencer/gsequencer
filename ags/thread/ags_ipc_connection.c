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

#include <ags/thread/ags_ipc_connection.h>

#include <stdlib.h>
#include <string.h>
#if !defined(AGS_W32API)
#include <unistd.h>
#endif
#include <time.h>

#ifdef __APPLE__
#include <mach/clock.h>
#include <mach/mach.h>
#endif

#include <ags/i18n.h>

static void ags_ipc_connection_class_init(AgsIPCConnectionClass *ipc_connection);
static void ags_ipc_connection_init(AgsIPCConnection *ipc_connection);
static void ags_ipc_connection_set_property(GObject *gobject,
					    guint prop_id,
					    const GValue *value,
					    GParamSpec *param_spec);
static void ags_ipc_connection_get_property(GObject *gobject,
					    guint prop_id,
					    GValue *value,
					    GParamSpec *param_spec);
static void ags_ipc_connection_dispose(GObject *gobject);
static void ags_ipc_connection_finalize(GObject *gobject);

static guchar* ags_ipc_connection_real_read_bytes(AgsIPCConnection *ipc_connection,
						  guint *data_length);
static gint64 ags_ipc_connection_real_write_response(AgsIPCConnection *ipc_connection,
						     guchar *data,
						     guint data_length);

static void ags_ipc_connection_real_close(AgsIPCConnection *ipc_connection);

/**
 * SECTION:ags_ipc_connection
 * @short_description: the IPC server side connection
 * @title: AgsIPCConnection
 * @section_id:
 * @include: ags/thread/ags_ipc_connection.h
 *
 * #AgsIPCConnection your IPC server side connection.
 */

enum{
  PROP_0,
  PROP_IPC_SERVER,
  PROP_IP4,
  PROP_IP6,
};

enum{
  READ_BYTES,
  WRITE_RESPONSE,
  CLOSE,
  LAST_SIGNAL,
};

static gpointer ags_ipc_connection_parent_class = NULL;
static guint ipc_connection_signals[LAST_SIGNAL];

GType
ags_ipc_connection_get_type(void)
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_connection = 0;

    static const GTypeInfo ags_ipc_connection_info = {
      sizeof (AgsIPCConnectionClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_connection_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCConnection),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_connection_init,
    };

    ags_type_ipc_connection = g_type_register_static(G_TYPE_OBJECT,
						     "AgsIPCConnection", &ags_ipc_connection_info,
						     0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_connection);
  }

  return(g_define_type_id__static);
}

GType
ags_ipc_connection_flags_get_type()
{
  static gsize g_flags_type_id__static;

  if(g_once_init_enter(&g_flags_type_id__static)){
    static const GFlagsValue values[] = {
      { AGS_IPC_CONNECTION_ACTIVE, "AGS_IPC_CONNECTION_ACTIVE", "ipc-connection-active" },
      { AGS_IPC_CONNECTION_INET4, "AGS_IPC_CONNECTION_INET4", "ipc-connection-inet4" },
      { AGS_IPC_CONNECTION_INET6, "AGS_IPC_CONNECTION_INET6", "ipc-connection-inet6" },
      { 0, NULL, NULL }
    };

    GType g_flags_type_id = g_flags_register_static(g_intern_static_string("AgsIPCConnectionFlags"), values);

    g_once_init_leave(&g_flags_type_id__static, g_flags_type_id);
  }
  
  return(g_flags_type_id__static);
}

void
ags_ipc_connection_class_init(AgsIPCConnectionClass *ipc_connection)
{
  GObjectClass *gobject;

  GParamSpec *param_spec;
  
  ags_ipc_connection_parent_class = g_type_class_peek_parent(ipc_connection);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_connection;

  gobject->set_property = ags_ipc_connection_set_property;
  gobject->get_property = ags_ipc_connection_get_property;
  
  gobject->dispose = ags_ipc_connection_dispose;
  gobject->finalize = ags_ipc_connection_finalize;

  /* properties */
  /**
   * AgsIPCConnection:ipc-server:
   *
   * The assigned #AgsIPCServer.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_object("ipc-server",
				   i18n_pspec("assigned IPC server"),
				   i18n_pspec("The IPC server it is assigned with"),
				   AGS_TYPE_IPC_SERVER,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_IPC_SERVER,
				  param_spec);

  /* AgsIPCConnectionClass */  
  ipc_connection->read_bytes = ags_ipc_connection_real_read_bytes;
  ipc_connection->write_response = ags_ipc_connection_real_write_response;

  ipc_connection->close = ags_ipc_connection_real_close;

  /* signals */
  /**
   * AgsIPCConnection::read-bytes:
   * @ipc_connection: the #AgsIPCConnection
   * @data_length: the return location of byte array's length
   *
   * The ::read-bytes signal is emited while read bytes.
   *
   * Returns: byte array read or %NULL if no data available
   * 
   * Since: 9.5.1
   */
  ipc_connection_signals[READ_BYTES] =
    g_signal_new("read-bytes",
		 G_TYPE_FROM_CLASS(ipc_connection),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCConnectionClass, read_bytes),
		 NULL, NULL,
		 ags_cclosure_marshal_POINTER__POINTER,
		 G_TYPE_POINTER, 1,
		 G_TYPE_POINTER);

  /**
   * AgsIPCConnection::write-response:
   * @ipc_connection: the #AgsIPCConnection
   * @ipc_response: the #AgsIPCResponse
   *
   * The ::write-response signal is emited while write response.
   *
   * Returns: the count bytes written
   * 
   * Since: 9.5.1
   */
  ipc_connection_signals[WRITE_RESPONSE] =
    g_signal_new("write-response",
		 G_TYPE_FROM_CLASS(ipc_connection),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCConnectionClass, write_response),
		 NULL, NULL,
		 ags_cclosure_marshal_INT64__POINTER_UINT,
		 G_TYPE_INT64, 2,
		 G_TYPE_POINTER,
		 G_TYPE_UINT);

  /**
   * AgsIPCConnection::close:
   * @ipc_connection: the #AgsIPCConnection
   *
   * The ::close signal is emited as closing the file descriptor.
   * 
   * Since: 9.5.1
   */
  ipc_connection_signals[CLOSE] =
    g_signal_new("close",
		 G_TYPE_FROM_CLASS(ipc_connection),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCConnectionClass, close),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);
}

void
ags_ipc_connection_init(AgsIPCConnection *ipc_connection)
{
#ifdef __APPLE__
  clock_serv_t cclock;
  mach_timespec_t mts;
#endif

  ipc_connection->flags = AGS_IPC_CONNECTION_INET4;
  ipc_connection->connectable_flags = 0;
  
  /* ipc connection mutex */
  g_rec_mutex_init(&(ipc_connection->obj_mutex));

  ipc_connection->ip4 = NULL;
  ipc_connection->ip6 = NULL;

  ipc_connection->fd = -1;

  ipc_connection->socket = NULL;
  
  ipc_connection->start_time = (struct timespec *) malloc(sizeof(struct timespec));

  ipc_connection->start_time->tv_sec = 0;
  ipc_connection->start_time->tv_nsec = 0;

  ipc_connection->cache_data = (guchar *) malloc(AGS_IPC_CONNECTION_DEFAULT_CACHE_DATA_LENGTH * sizeof(guchar));
  ipc_connection->cache_data_length = 0;
  
  ipc_connection->buffer = (guchar *) malloc(AGS_IPC_CONNECTION_CHUNK_SIZE * sizeof(guchar));
  ipc_connection->allocated_buffer_size = AGS_IPC_CONNECTION_CHUNK_SIZE;

  ipc_connection->read_count = 0;
  ipc_connection->has_valid_data = FALSE;
  
  ipc_connection->timeout_delay = (struct timespec *) malloc(sizeof(struct timespec));

  ipc_connection->timeout_delay->tv_sec = 0;
  ipc_connection->timeout_delay->tv_nsec = 4000;

  ipc_connection->timestamp = (struct timespec *) malloc(sizeof(struct timespec));

  ipc_connection->timestamp->tv_sec = 0;
  ipc_connection->timestamp->tv_nsec = 0;

#ifdef __APPLE__
  host_get_clock_service(mach_host_self(), CALENDAR_CLOCK, &cclock);
      
  clock_get_time(cclock, &mts);
  mach_port_deallocate(mach_task_self(), cclock);
      
  ipc_connection->timestamp->tv_sec = mts.tv_sec;
  ipc_connection->timestamp->tv_nsec = mts.tv_nsec;
#else
  clock_gettime(CLOCK_MONOTONIC, ipc_connection->timestamp);
#endif
}

void
ags_ipc_connection_set_property(GObject *gobject,
				guint prop_id,
				const GValue *value,
				GParamSpec *param_spec)
{
  AgsIPCConnection *ipc_connection;

  GRecMutex *ipc_connection_mutex;

  ipc_connection = AGS_IPC_CONNECTION(gobject);

  /* get ipc connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);
  
  switch(prop_id){
  case PROP_IPC_SERVER:
    {
      GObject *ipc_server;

      ipc_server = g_value_get_object(value);

      g_rec_mutex_lock(ipc_connection_mutex);

      if(ipc_connection->ipc_server == ipc_server){
	g_rec_mutex_unlock(ipc_connection_mutex);

	return;
      }

      if(ipc_connection->ipc_server != NULL){
	g_object_unref(ipc_connection->ipc_server);
      }
      
      if(ipc_server != NULL){
	g_object_ref(ipc_server);
      }
      
      ipc_connection->ipc_server = ipc_server;

      g_rec_mutex_unlock(ipc_connection_mutex);
    }
    break;
  case PROP_IP4:
    {
      gchar *ip4;

      ip4 = g_value_get_string(value);

      g_rec_mutex_lock(ipc_connection_mutex);
      
      if(ipc_connection->ip4 == ip4){
	g_rec_mutex_unlock(ipc_connection_mutex);
	
	return;
      }

      g_free(ipc_connection->ip4);

      ipc_connection->ip4 = g_strdup(ip4);

      g_rec_mutex_unlock(ipc_connection_mutex);
    }
    break;
  case PROP_IP6:
    {
      gchar *ip6;

      ip6 = g_value_get_string(value);

      g_rec_mutex_lock(ipc_connection_mutex);
      
      if(ipc_connection->ip6 == ip6){
	g_rec_mutex_unlock(ipc_connection_mutex);
	
	return;
      }

      g_free(ipc_connection->ip6);

      ipc_connection->ip6 = g_strdup(ip6);

      g_rec_mutex_unlock(ipc_connection_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_connection_get_property(GObject *gobject,
				guint prop_id,
				GValue *value,
				GParamSpec *param_spec)
{
  AgsIPCConnection *ipc_connection;

  GRecMutex *ipc_connection_mutex;

  ipc_connection = AGS_IPC_CONNECTION(gobject);

  /* get ipc connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);
  
  switch(prop_id){
  case PROP_IPC_SERVER:
    {
      g_rec_mutex_lock(ipc_connection_mutex);

      g_value_set_object(value, ipc_connection->ipc_server);

      g_rec_mutex_unlock(ipc_connection_mutex);
    }
    break;
  case PROP_IP4:
    {
      g_rec_mutex_lock(ipc_connection_mutex);
      
      g_value_set_string(value,
			 ipc_connection->ip4);
      
      g_rec_mutex_unlock(ipc_connection_mutex);
    }
    break;
  case PROP_IP6:
    {
      g_rec_mutex_lock(ipc_connection_mutex);
      
      g_value_set_string(value,
			 ipc_connection->ip6);

      g_rec_mutex_unlock(ipc_connection_mutex);
    }
    break;    
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_connection_dispose(GObject *gobject)
{
  AgsIPCConnection *ipc_connection;
    
  ipc_connection = (AgsIPCConnection *) gobject;

  if(ipc_connection->ipc_server != NULL){
    g_object_unref(ipc_connection->ipc_server);

    ipc_connection->ipc_server = NULL;
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_connection_parent_class)->dispose(gobject);
}

void
ags_ipc_connection_finalize(GObject *gobject)
{
  AgsIPCConnection *ipc_connection;
    
  ipc_connection = (AgsIPCConnection *) gobject;

  if(ipc_connection->ipc_server != NULL){
    g_object_unref(ipc_connection->ipc_server);
  }

  g_free(ipc_connection->ip4);
  g_free(ipc_connection->ip6);

  if(ipc_connection->start_time != NULL){
    free(ipc_connection->start_time);
  }

  if(ipc_connection->timeout_delay != NULL){
    free(ipc_connection->timeout_delay);
  }

  if(ipc_connection->timestamp != NULL){
    free(ipc_connection->timestamp);
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_connection_parent_class)->finalize(gobject);
}

/**
 * ags_ipc_connection_test_flags:
 * @ipc_connection: the #AgsIPCConnection
 * @flags: the flags
 *
 * Test @flags to be set on @ipc_connection.
 * 
 * Returns: %TRUE if flags are set, else %FALSE
 *
 * Since: 9.5.1
 */
gboolean
ags_ipc_connection_test_flags(AgsIPCConnection *ipc_connection, AgsIPCConnectionFlags flags)
{
  gboolean retval;  
  
  GRecMutex *ipc_connection_mutex;

  if(!AGS_IS_IPC_CONNECTION(ipc_connection)){
    return(FALSE);
  }

  /* get ipc_connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);

  /* test */
  g_rec_mutex_lock(ipc_connection_mutex);

  retval = (flags & (ipc_connection->flags)) ? TRUE: FALSE;
  
  g_rec_mutex_unlock(ipc_connection_mutex);

  return(retval);
}

/**
 * ags_ipc_connection_set_flags:
 * @ipc_connection: the #AgsIPCConnection
 * @flags: the flags
 *
 * Set flags.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_connection_set_flags(AgsIPCConnection *ipc_connection, AgsIPCConnectionFlags flags)
{
  GRecMutex *ipc_connection_mutex;

  if(!AGS_IS_IPC_CONNECTION(ipc_connection)){
    return;
  }

  /* get ipc_connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);

  /* set flags */
  g_rec_mutex_lock(ipc_connection_mutex);

  ipc_connection->flags |= flags;

  g_rec_mutex_unlock(ipc_connection_mutex);
}

/**
 * ags_ipc_connection_unset_flags:
 * @ipc_connection: the #AgsIPCConnection
 * @flags: the flags
 *
 * Unset flags.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_connection_unset_flags(AgsIPCConnection *ipc_connection, AgsIPCConnectionFlags flags)
{
  GRecMutex *ipc_connection_mutex;

  if(!AGS_IS_IPC_CONNECTION(ipc_connection)){
    return;
  }

  /* get ipc_connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);

  /* set flags */
  g_rec_mutex_lock(ipc_connection_mutex);

  ipc_connection->flags &= (~flags);

  g_rec_mutex_unlock(ipc_connection_mutex);
}

/**
 * ags_ipc_connection_timeout_expired:
 * @start_time: the start time #timespec-struct
 * @timeout_delay: the delay #timespec-struct
 * 
 * Check @start_time plus @timeout_delay against current time.
 * 
 * Returns: %TRUE if timeout expired, otherwise %FALSE
 * 
 * Since: 9.5.1
 */
gboolean
ags_ipc_connection_timeout_expired(struct timespec *start_time,
				   struct timespec *timeout_delay)
{
  struct timespec current_time;
  struct timespec deadline;

#ifdef __APPLE__
  clock_serv_t cclock;
  mach_timespec_t mts;
#endif

  if(start_time == NULL ||
     timeout_delay == NULL){
    return(TRUE);
  }

#ifdef __APPLE__
  host_get_clock_service(mach_host_self(), CALENDAR_CLOCK, &cclock);
      
  clock_get_time(cclock, &mts);
  mach_port_deallocate(mach_task_self(), cclock);
      
  current_time.tv_sec = mts.tv_sec;
  current_time.tv_nsec = mts.tv_nsec;
#else
  clock_gettime(CLOCK_MONOTONIC, &current_time);
#endif

  if(start_time->tv_nsec + timeout_delay->tv_nsec > AGS_NSEC_PER_SEC){
    deadline.tv_sec = start_time->tv_sec + timeout_delay->tv_sec + 1;
    deadline.tv_nsec = (start_time->tv_nsec + timeout_delay->tv_nsec) - AGS_NSEC_PER_SEC;
  }else{
    deadline.tv_sec = start_time->tv_sec + timeout_delay->tv_sec;
    deadline.tv_nsec = start_time->tv_nsec + timeout_delay->tv_nsec;
  }
  
  if(current_time.tv_sec > deadline.tv_sec){
    return(TRUE);
  }else{
    if(current_time.tv_sec == deadline.tv_sec &&
       current_time.tv_nsec > deadline.tv_nsec){
      return(TRUE);
    }
  }

  return(FALSE);
}

guchar*
ags_ipc_connection_real_read_bytes(AgsIPCConnection *ipc_connection,
				   guint *data_length)
{
  guchar *buffer;
  guchar data[AGS_IPC_CONNECTION_DEFAULT_CACHE_DATA_LENGTH];
  
  guint allocated_buffer_size;
  guint read_count;
  int retval;
  guint available_data_length;
  gint64 start_data, end_data;
  int fd;
  guint i, j;
  gboolean has_valid_data;
  gboolean success;

#ifdef __APPLE__
  clock_serv_t cclock;
  mach_timespec_t mts;
#endif

  GError *error;
  
  GRecMutex *ipc_connection_mutex;

  /* get ipc_connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);

  /* get fd */
  g_rec_mutex_lock(ipc_connection_mutex);

#ifdef __APPLE__
  host_get_clock_service(mach_host_self(), CALENDAR_CLOCK, &cclock);
      
  clock_get_time(cclock, &mts);
  mach_port_deallocate(mach_task_self(), cclock);
      
  ipc_connection->start_time->tv_sec = mts.tv_sec;
  ipc_connection->start_time->tv_nsec = mts.tv_nsec;
#else
  clock_gettime(CLOCK_MONOTONIC, ipc_connection->start_time);
#endif

  fd = ipc_connection->fd;
  
  buffer = ipc_connection->buffer;
  allocated_buffer_size = ipc_connection->allocated_buffer_size;
  
  read_count = ipc_connection->read_count;
  has_valid_data = ipc_connection->has_valid_data;
  
  g_rec_mutex_unlock(ipc_connection_mutex);

  if(fd == -1){  
    if(data_length != NULL){
      *data_length = 0;
    }
    
    return(NULL);
  }
  
  /*  */
  start_data = -1;
  end_data = -1;

  j = 0;
  
  while(!ags_ipc_connection_timeout_expired(ipc_connection->start_time,
					    ipc_connection->timeout_delay)){
    available_data_length = 0;
    
    if(ipc_connection->cache_data_length > 0){
      memcpy(data,
	     ipc_connection->cache_data,
	     ipc_connection->cache_data_length * sizeof(guchar));

      available_data_length += ipc_connection->cache_data_length;
    }

    retval = 0;

    error = NULL;
    
    g_rec_mutex_lock(ipc_connection_mutex);
    
    if(ipc_connection->cache_data_length < AGS_IPC_CONNECTION_DEFAULT_CACHE_DATA_LENGTH){
      retval = g_socket_receive(ipc_connection->socket,
				data + ipc_connection->cache_data_length,
				AGS_IPC_CONNECTION_DEFAULT_CACHE_DATA_LENGTH - ipc_connection->cache_data_length,
				NULL,
				&error);
      
      //TODO:JK: check remove
#if 0
      retval = read(fd,
		    data + ipc_connection->cache_data_length,
		    AGS_IPC_CONNECTION_DEFAULT_CACHE_DATA_LENGTH - ipc_connection->cache_data_length);
#endif
      
      if(retval > 0){
	available_data_length += retval;
      }
    }

    ipc_connection->cache_data_length = 0;
    
    g_rec_mutex_unlock(ipc_connection_mutex);
    
    if(error != NULL){
      if(!g_error_matches(error, G_IO_ERROR, G_IO_ERROR_WOULD_BLOCK)){
	g_critical("AgsIPCConnection - %s", error->message);
      }

      if(g_error_matches(error, G_IO_ERROR, G_IO_ERROR_WOULD_BLOCK)){
	if(available_data_length == 0){
	  g_error_free(error);

	  continue;
	}
      }else{
	if(g_error_matches(error, G_IO_ERROR, G_IO_ERROR_CONNECTION_CLOSED)){
	  GError *close_error;
	  
	  g_rec_mutex_lock(ipc_connection_mutex);

	  close_error = NULL;
	  g_socket_close(ipc_connection->socket,
			 &close_error);
	  g_object_unref(ipc_connection->socket);

	  ipc_connection->socket = NULL;
	  ipc_connection->fd = -1;
	
	  g_rec_mutex_unlock(ipc_connection_mutex);

	  if(close_error != NULL){
	    g_error_free(close_error);
	  }

	  g_error_free(error);
      
	  break;
	}
      }
      
      g_error_free(error);
    }
    
    if(available_data_length == 0){
      continue;
    }

    success = FALSE;
      
    if(start_data == -1 &&
       read_count == 0){
      for(i = 0; i < available_data_length; i++){
	if(data[i] == AGS_IPC_UTIL_SLIP_END){
	  success = TRUE;
	  
	  break;
	}
      }
    }
    
    if(success){
      start_data = i;

    ags_ipc_connection_read_bytes_REPEAT_0:
      
      success = FALSE;
	
      for(i = start_data + 1; i < available_data_length; i++){
	if(data[i] == AGS_IPC_UTIL_SLIP_END){
	  success = TRUE;
	  
	  break;
	}
      }

      if(success){	  
	end_data = i;

	if(start_data + 1 == end_data){
	  start_data = end_data;
	  j++;
	  
	  if(j < 2 ||
	     !ags_ipc_connection_timeout_expired(ipc_connection->start_time,
						 ipc_connection->timeout_delay)){
	    goto ags_ipc_connection_read_bytes_REPEAT_0;
	  }else{
	    break;
	  }
	}
	
	g_rec_mutex_lock(ipc_connection_mutex);

	memcpy(ipc_connection->buffer, data + start_data, (end_data - start_data + 1) * sizeof(guchar));
	  
	g_rec_mutex_unlock(ipc_connection_mutex);

	if(data_length != NULL){
	  data_length[0] = end_data - start_data + 1;
	}

	/* fill cache */
	if(end_data > 0 &&
	   end_data < available_data_length){
	  memcpy(ipc_connection->cache_data,
		 data + end_data,
		 (available_data_length - end_data) * sizeof(guchar));

	  ipc_connection->cache_data_length = available_data_length - end_data;
	}

	ipc_connection->read_count = 0;
	ipc_connection->has_valid_data = FALSE;
	
	return(ipc_connection->buffer);
      }else{
	read_count += (available_data_length - start_data);
	  
	g_rec_mutex_lock(ipc_connection_mutex);

	memcpy(ipc_connection->buffer, data + start_data, (available_data_length - start_data) * sizeof(guchar));
	  
	g_rec_mutex_unlock(ipc_connection_mutex);

	has_valid_data = TRUE;

	continue;
      }
    }else{
      if(has_valid_data){
	success = FALSE;

	for(i = 0; i < available_data_length; i++){
	  if(data[i] == AGS_IPC_UTIL_SLIP_END){
	    success = TRUE;
	  
	    break;
	  }
	}

	if(success){
	  if(read_count + i >= AGS_IPC_CONNECTION_CHUNK_SIZE){
	    if(data_length != NULL){
	      data_length[0] = 0;
	    }

	    ipc_connection->read_count = 0;
	    ipc_connection->has_valid_data = FALSE;
	    
	    return(NULL);
	  }
	  
	  g_rec_mutex_lock(ipc_connection_mutex);

	  memcpy(ipc_connection->buffer + read_count, data, (i + 1) * sizeof(guchar));
	
	  g_rec_mutex_unlock(ipc_connection_mutex);

	  read_count += (i + 1);
	  
	  if(data_length != NULL){
	    data_length[0] = read_count;
	  }

	  /* fill cache */
	  if(i < available_data_length){
	    memcpy(ipc_connection->cache_data,
		   data + i,
		   (available_data_length - i) * sizeof(guchar));

	    ipc_connection->cache_data_length = available_data_length - i;
	  }

	  ipc_connection->read_count = 0;
	  ipc_connection->has_valid_data = FALSE;
	  
	  return(ipc_connection->buffer);
	}else{
	  if(read_count + available_data_length >= AGS_IPC_CONNECTION_CHUNK_SIZE){
	    if(data_length != NULL){
	      data_length[0] = 0;
	    }

	    ipc_connection->read_count = 0;
	    ipc_connection->has_valid_data = FALSE;
	    
	    return(NULL);
	  }
	  
	  g_rec_mutex_lock(ipc_connection_mutex);
	
	  memcpy(ipc_connection->buffer + read_count, data, (available_data_length) * sizeof(guchar));

	  g_rec_mutex_unlock(ipc_connection_mutex);

	  read_count += available_data_length;

	  continue;
	}
      }
    }
  }

  ipc_connection->read_count = read_count;
  ipc_connection->has_valid_data = has_valid_data;
  
  if(data_length != NULL){
    data_length[0] = 0;
  }

  return(NULL);
}

/**
 * ags_ipc_connection_read_bytes:
 * @ipc_connection: the #AgsIPCConnection
 * @data_length: the return location of byte array's length
 * 
 * Read bytes.
 * 
 * Returns: byte array read or %NULL if no data available
 * 
 * Since: 9.5.1
 */
guchar*
ags_ipc_connection_read_bytes(AgsIPCConnection *ipc_connection,
			      guint *data_length)
{
  guchar *buffer;
  
  g_return_val_if_fail(AGS_IS_IPC_CONNECTION(ipc_connection), NULL);
  
  g_object_ref((GObject *) ipc_connection);
  g_signal_emit(G_OBJECT(ipc_connection),
		ipc_connection_signals[READ_BYTES], 0,
		data_length,
		&buffer);
  g_object_unref((GObject *) ipc_connection);

  return(buffer);
}

gint64
ags_ipc_connection_real_write_response(AgsIPCConnection *ipc_connection,
				       AgsIPCResponse *ipc_response)
{
  guchar *slip_buffer;
  
  int fd;
  guint slip_buffer_length;
  gint64 num_write;

  GError *error;
  
  GRecMutex *ipc_connection_mutex;
  GRecMutex *ipc_response_mutex;

  if(!AGS_IS_IPC_RESPONSE(ipc_response)){
    return(-1);
  }

  /* get ipc connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);

  /* get fd */
  g_rec_mutex_lock(ipc_connection_mutex);

  fd = ipc_connection->fd;

  g_rec_mutex_unlock(ipc_connection_mutex);
  
  if(fd == -1){
    return(0);
  }
  
  /* get ipc response mutex */
  ipc_response_mutex = AGS_IPC_RESPONSE_GET_OBJ_MUTEX(ipc_response);

  /* write */
  g_rec_mutex_lock(ipc_response_mutex);

  slip_buffer = ags_ipc_util_slip_encode(AGS_IPC_RESPONSE(ipc_response)->packet,
					 AGS_IPC_RESPONSE(ipc_response)->packet_size,
					 &slip_buffer_length);
  
  g_rec_mutex_unlock(ipc_response_mutex);

  g_rec_mutex_lock(ipc_connection_mutex);

  num_write = 0;

  error = NULL;
  
  if(ipc_connection->socket != NULL){
    num_write = g_socket_send(ipc_connection->socket,
			      slip_buffer,
			      slip_buffer_length * sizeof(guchar),
			      NULL,
			      &error);
  }
  
  g_rec_mutex_unlock(ipc_connection_mutex);
  
  if(error != NULL){
    if(!g_error_matches(error, G_IO_ERROR, G_IO_ERROR_WOULD_BLOCK)){
      g_critical("AgsIPCConnection - %s", error->message);
    }
    
    g_error_free(error);
  }
  
  //TODO:JK: check remove
#if 0  
  num_write = write(fd, slip_buffer, slip_buffer_length * sizeof(guchar));
#endif
  
  if(slip_buffer != NULL){
    free(slip_buffer);
  }
  
  return(num_write);
}

/**
 * ags_ipc_connection_write_response:
 * @ipc_connection: the #AgsIPCConnection
 * @ipc_response: the #AgsIPCResponse
 * 
 * Write response.
 * 
 * Returns: the count of bytes written
 * 
 * Since: 9.5.1
 */
gint64
ags_ipc_connection_write_response(AgsIPCConnection *ipc_connection,
				  guchar *data,
				  guint data_length)
{
  gint64 num_write;
  
  g_return_val_if_fail(AGS_IS_IPC_CONNECTION(ipc_connection), -1);
  
  g_object_ref((GObject *) ipc_connection);
  g_signal_emit(G_OBJECT(ipc_connection),
		ipc_connection_signals[WRITE_RESPONSE], 0,
		data,
		data_length,
		&num_write);
  g_object_unref((GObject *) ipc_connection);

  return(num_write);
}

void
ags_ipc_connection_real_close(AgsIPCConnection *ipc_connection)
{
  GError *error;
  
  GRecMutex *ipc_connection_mutex;
  
  /* get ipc_connection mutex */
  ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(ipc_connection);

  /* set flags */
  g_rec_mutex_lock(ipc_connection_mutex);

  error = NULL;

  if(ipc_connection->socket != NULL){
    g_socket_close(ipc_connection->socket,
		   &error);
    g_object_unref(ipc_connection->socket);
  }
  
  ipc_connection->socket = NULL;
  ipc_connection->fd = -1;
  
  g_rec_mutex_unlock(ipc_connection_mutex);

  if(error != NULL){
    g_critical("AgsIPCConnection - %s", error->message);

    g_error_free(error);
  }
  
  ags_ipc_connection_unset_flags(ipc_connection,
				 AGS_IPC_CONNECTION_ACTIVE);
}

/**
 * ags_ipc_connection_close:
 * @ipc_connection: the #AgsIPCConnection
 * 
 * Close @ipc_connection.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_connection_close(AgsIPCConnection *ipc_connection)
{
  g_return_if_fail(AGS_IS_IPC_CONNECTION(ipc_connection));
  
  g_object_ref((GObject *) ipc_connection);
  g_signal_emit(G_OBJECT(ipc_connection),
		ipc_connection_signals[CLOSE], 0);
  g_object_unref((GObject *) ipc_connection);
}

/**
 * ags_ipc_connection_new:
 * @ipc_server: the #AgsIPCMessageQueue
 * 
 * Creates a new instance of #AgsIPCConnection
 *
 * Returns: the new #AgsIPCConnection
 * 
 * Since: 9.5.1
 */
AgsIPCConnection*
ags_ipc_connection_new(GObject *ipc_server)
{
  AgsIPCConnection *ipc_connection;
   
  ipc_connection = (AgsIPCConnection *) g_object_new(AGS_TYPE_IPC_CONNECTION,
						     "ipc-server", ipc_server,
						     NULL);
  
  return(ipc_connection);
}
