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

#include <ags/thread/ags_ipc_server.h>

#include <ags/log/ags_logger.h>

#include <ags/lib/ags_time.h>

#include <ags/object/ags_marshal.h>

#include <ags/thread/ags_ipc_connection.h>
#include <ags/thread/ags_ipc_util.h>

#include <ags/thread/controller/ags_ipc_front_controller.h>
#include <ags/thread/controller/ags_ipc_send_controller.h>

#include <ags/config.h>

#include <gio/gio.h>

#include <glib/gstdio.h>

#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <ags/i18n.h>

static void ags_ipc_server_class_init(AgsIPCServerClass *ipc_server);
static void ags_ipc_server_init(AgsIPCServer *ipc_server);
static void ags_ipc_server_set_property(GObject *gobject,
					guint prop_id,
					const GValue *value,
					GParamSpec *param_spec);
static void ags_ipc_server_get_property(GObject *gobject,
					guint prop_id,
					GValue *value,
					GParamSpec *param_spec);
static void ags_ipc_server_dispose(GObject *gobject);
static void ags_ipc_server_finalize(GObject *gobject);

static void ags_ipc_server_real_start(AgsIPCServer *ipc_server);
static void ags_ipc_server_real_stop(AgsIPCServer *ipc_server);

static gboolean ags_ipc_server_real_listen(AgsIPCServer *ipc_server);

static void ags_ipc_server_real_dispatch(AgsIPCServer *ipc_server);

static void* ags_ipc_server_listen_thread(void *ptr);
static void* ags_ipc_server_dispatch_thread(void *ptr);

/**
 * SECTION:ags_ipc_server
 * @short_description: the IPC server
 * @title: AgsIPCServer
 * @section_id:
 * @include: ags/thread/ags_ipc_server.h
 *
 * #AgsIPCServer is a IPC server which receives messages from
 * UNIX socket and forwards it.
 */

enum{
  START,
  STOP,
  LISTEN,
  DISPATCH,
  LAST_SIGNAL,
};

enum{
  PROP_0,
  PROP_MAX_CONNECTIONS,
  PROP_SOCKET_PATH,
  PROP_CONNECTION,
  PROP_FRONT_CONTROLLER,
  PROP_CONTROLLER,
};

static gpointer ags_ipc_server_parent_class = NULL;
static guint ipc_server_signals[LAST_SIGNAL];

static AgsLogger *logger = NULL;

GType
ags_ipc_server_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_server = 0;

    static const GTypeInfo ags_ipc_server_info = {
      sizeof (AgsIPCServerClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_server_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCServer),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_server_init,
    };

    ags_type_ipc_server = g_type_register_static(G_TYPE_OBJECT,
						 "AgsIPCServer",
						 &ags_ipc_server_info,
						 0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_server);
  }

  return(g_define_type_id__static);
}

GType
ags_ipc_server_flags_get_type()
{
  static gsize g_flags_type_id__static;

  if(g_once_init_enter(&g_flags_type_id__static)){
    static const GFlagsValue values[] = {
      { AGS_IPC_SERVER_STARTED, "AGS_IPC_SERVER_STARTED", "ipc-server-started" },
      { AGS_IPC_SERVER_RUNNING, "AGS_IPC_SERVER_RUNNING", "ipc-server-running" },
      { AGS_IPC_SERVER_TERMINATING, "AGS_IPC_SERVER_TERMINATING", "ipc-server-terminating" },
      { AGS_IPC_SERVER_AUTO_START, "AGS_IPC_SERVER_AUTO_START", "ipc-server-auto-start" },
      { 0, NULL, NULL }
    };

    GType g_flags_type_id = g_flags_register_static(g_intern_static_string("AgsIPCServerFlags"), values);

    g_once_init_leave(&g_flags_type_id__static, g_flags_type_id);
  }
  
  return(g_flags_type_id__static);
}

void
ags_ipc_server_class_init(AgsIPCServerClass *ipc_server)
{
  GObjectClass *gobject;

  GParamSpec *param_spec;

  ags_ipc_server_parent_class = g_type_class_peek_parent(ipc_server);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_server;

  gobject->set_property = ags_ipc_server_set_property;
  gobject->get_property = ags_ipc_server_get_property;

  gobject->dispose = ags_ipc_server_dispose;
  gobject->finalize = ags_ipc_server_finalize;

  /* properties */
  /**
   * AgsIPCServer:max-connections:
   *
   * The assigned max-connections.
   * 
   * Since: 9.6.0
   */
  param_spec = g_param_spec_int("max-connections",
				i18n_pspec("max connections of IPC server"),
				i18n_pspec("The max connections of IPC server running"),
				-G_MAXINT,
				G_MAXINT,
				AGS_IPC_SERVER_DEFAULT_MAX_CONNECTIONS,
				G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_MAX_CONNECTIONS,
				  param_spec);
  
  /**
   * AgsIPCServer:socket-path:
   *
   * The assigned socket-path.
   * 
   * Since: 9.6.0
   */
  param_spec = g_param_spec_string("socket-path",
				   i18n_pspec("socket path"),
				   i18n_pspec("The socket path in the filesystem"),
				   NULL,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_SOCKET_PATH,
				  param_spec);
  
  /**
   * AgsIPCServer:connection: (type GList(AgsIPCConnection)) (transfer full)
   *
   * The assigned #AgsIPCConnection.
   * 
   * Since: 9.6.1
   */
  param_spec = g_param_spec_pointer("connection",
				    i18n_pspec("assigned connection"),
				    i18n_pspec("The connection it is assigned with"),
				    G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_CONNECTION,
				  param_spec);

  /**
   * AgsIPCServer:front-controller:
   *
   * The assigned #AgsIPCFrontController.
   * 
   * Since: 9.6.1
   */
  param_spec = g_param_spec_object("front-controller",
				   i18n_pspec("assigned IPC front controller"),
				   i18n_pspec("The IPC front controller it is assigned with"),
				   AGS_TYPE_IPC_FRONT_CONTROLLER,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_FRONT_CONTROLLER,
				  param_spec);
  
  /**
   * AgsIPCServer:controller: (type GList(AgsIPCController)) (transfer full)
   *
   * The assigned #AgsIPCController.
   * 
   * Since: 9.6.1
   */
  param_spec = g_param_spec_pointer("controller",
				    i18n_pspec("assigned controller"),
				    i18n_pspec("The controller it is assigned with"),
				    G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_CONTROLLER,
				  param_spec);

  /* AgsIPCServerClass */
  ipc_server->start = ags_ipc_server_real_start;
  ipc_server->stop = ags_ipc_server_real_stop;

  ipc_server->listen = ags_ipc_server_real_listen;

  ipc_server->dispatch = ags_ipc_server_real_dispatch;
  
  /* signals */
  /**
   * AgsIPCServer::start:
   * @ipc_server: the #AgsIPCServer
   *
   * The ::start signal is emited during start of server.
   *
   * Since: 9.6.0
   */
  ipc_server_signals[START] =
    g_signal_new("start",
		 G_TYPE_FROM_CLASS(ipc_server),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCServerClass, start),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);

  /**
   * AgsIPCServer::stop:
   * @ipc_server: the #AgsIPCServer
   *
   * The ::stop signal is emited during stop of server.
   *
   * Since: 9.6.0
   */
  ipc_server_signals[STOP] =
    g_signal_new("stop",
		 G_TYPE_FROM_CLASS(ipc_server),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCServerClass, stop),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);

  /**
   * AgsIPCServer::listen:
   * @ipc_server: the #AgsIPCServer
   *
   * The ::listen signal is emited during listen of server.
   *
   * Returns: %TRUE as a new connection was initiated, otherwise %FALSE
   * 
   * Since: 9.6.0
   */
  ipc_server_signals[LISTEN] =
    g_signal_new("listen",
		 G_TYPE_FROM_CLASS(ipc_server),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCServerClass, listen),
		 NULL, NULL,
		 ags_cclosure_marshal_BOOLEAN__VOID,
		 G_TYPE_BOOLEAN, 0);

  /**
   * AgsIPCServer::dispatch:
   * @ipc_server: the #AgsIPCServer
   *
   * The ::dispatch signal is emited during dispatch of server.
   *
   * Since: 9.6.0
   */
  ipc_server_signals[DISPATCH] =
    g_signal_new("dispatch",
		 G_TYPE_FROM_CLASS(ipc_server),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCServerClass, dispatch),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);
}

void
ags_ipc_server_init(AgsIPCServer *ipc_server)
{
  if(logger == NULL){
    logger = ags_logger_new(NULL,
			    AGS_LOGGER_GENERIC_SCOPE,
			    NULL,
			    AGS_TYPE_IPC_SERVER);
  }

  ipc_server->flags = 0;
  
  g_rec_mutex_init(&(ipc_server->obj_mutex));

  ipc_server->max_connections = AGS_IPC_SERVER_DEFAULT_MAX_CONNECTIONS;
  
  ipc_server->socket_path = NULL;

  ipc_server->unix_fd = -1;

  ipc_server->unix_socket = NULL;

  ipc_server->socket_address = NULL;

  ipc_server->accept_delay = (struct timespec *) malloc(sizeof(struct timespec));

  ipc_server->accept_delay->tv_sec = 0;
  ipc_server->accept_delay->tv_nsec = AGS_NSEC_PER_SEC / 1000;

  ipc_server->dispatch_delay = (struct timespec *) malloc(sizeof(struct timespec));

  ipc_server->dispatch_delay->tv_sec = 0;
  ipc_server->dispatch_delay->tv_nsec = AGS_NSEC_PER_SEC / 1000;

  ipc_server->listen_thread = NULL;
  ipc_server->dispatch_thread = NULL;

  ipc_server->connection = NULL;

  ipc_server->front_controller = NULL;
  
  ipc_server->controller = NULL;
}

void
ags_ipc_server_set_property(GObject *gobject,
			    guint prop_id,
			    const GValue *value,
			    GParamSpec *param_spec)
{
  AgsIPCServer *ipc_server;

  GRecMutex *ipc_server_mutex;
  
  ipc_server = AGS_IPC_SERVER(gobject);

  /* get IPC server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);
  
  switch(prop_id){
  case PROP_MAX_CONNECTIONS:
    {
      gint max_connections;
      
      max_connections = g_value_get_int(value);

      g_rec_mutex_lock(ipc_server_mutex);
      
      if(max_connections == ipc_server->max_connections){  
	g_rec_mutex_unlock(ipc_server_mutex);

	return;
      }

      ipc_server->max_connections = max_connections;
  
      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  case PROP_SOCKET_PATH:
    {
      gchar *socket_path;

      socket_path = g_value_get_string(value);

      g_rec_mutex_lock(ipc_server_mutex);

      if(ipc_server->socket_path == socket_path){
	g_rec_mutex_unlock(ipc_server_mutex);
	
	return;
      }
      
      g_free(ipc_server->socket_path);

      ipc_server->socket_path = g_strdup(socket_path);
      
      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  case PROP_CONNECTION:
    {
      GObject *connection;

      connection = g_value_get_pointer(value);

      g_rec_mutex_lock(ipc_server_mutex);

      if(g_list_find(ipc_server->connection, connection) != NULL){
	g_rec_mutex_unlock(ipc_server_mutex);
	
	return;
      }

      g_rec_mutex_unlock(ipc_server_mutex);

      ags_ipc_server_add_connection(ipc_server,
				    connection);
    }
    break;
  case PROP_FRONT_CONTROLLER:
    {
      GObject *front_controller;

      front_controller = g_value_get_object(value);

      g_rec_mutex_lock(ipc_server_mutex);

      if(ipc_server->front_controller == front_controller){
	g_rec_mutex_unlock(ipc_server_mutex);
	
	return;
      }

      if(ipc_server->front_controller != NULL){
	g_object_unref(ipc_server->front_controller);
      }
      
      if(front_controller != NULL){
	g_object_ref(front_controller);
      }
      
      ipc_server->front_controller = front_controller;

      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  case PROP_CONTROLLER:
    {
      GObject *controller;

      controller = g_value_get_pointer(value);

      g_rec_mutex_lock(ipc_server_mutex);

      if(g_list_find(ipc_server->controller, controller) != NULL){
	g_rec_mutex_unlock(ipc_server_mutex);
	
	return;
      }

      g_rec_mutex_unlock(ipc_server_mutex);

      ags_ipc_server_add_controller(ipc_server,
				    controller);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_server_get_property(GObject *gobject,
			    guint prop_id,
			    GValue *value,
			    GParamSpec *param_spec)
{
  AgsIPCServer *ipc_server;

  GRecMutex *ipc_server_mutex;
  
  ipc_server = AGS_IPC_SERVER(gobject);

  /* get IPC server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  switch(prop_id){
  case PROP_MAX_CONNECTIONS:
    {
      g_rec_mutex_lock(ipc_server_mutex);

      g_value_set_int(value, ipc_server->max_connections);
  
      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  case PROP_SOCKET_PATH:
    {
      g_rec_mutex_lock(ipc_server_mutex);

      g_value_set_string(value, ipc_server->socket_path);
  
      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  case PROP_CONNECTION:
    {
      g_rec_mutex_lock(ipc_server_mutex);

      g_value_set_pointer(value,
			  g_list_copy_deep(ipc_server->connection,
					   (GCopyFunc) g_object_ref,
					   NULL));

      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  case PROP_FRONT_CONTROLLER:
    {
      g_rec_mutex_lock(ipc_server_mutex);

      g_value_set_object(value, ipc_server->front_controller);

      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  case PROP_CONTROLLER:
    {
      g_rec_mutex_lock(ipc_server_mutex);

      g_value_set_pointer(value,
			  g_list_copy_deep(ipc_server->controller,
					   (GCopyFunc) g_object_ref,
					   NULL));

      g_rec_mutex_unlock(ipc_server_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_server_dispose(GObject *gobject)
{
  AgsIPCServer *ipc_server;

  ipc_server = AGS_IPC_SERVER(gobject);

  /* call parent */
  G_OBJECT_CLASS(ags_ipc_server_parent_class)->dispose(gobject);
}

void
ags_ipc_server_finalize(GObject *gobject)
{
  AgsIPCServer *ipc_server;

  ipc_server = AGS_IPC_SERVER(gobject);

  g_free(ipc_server->socket_path);
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_server_parent_class)->finalize(gobject);
}


/**
 * ags_ipc_server_test_flags:
 * @ipc_server: the #AgsIPCServer
 * @flags: the flags
 *
 * Test @flags to be set on @ipc_server.
 * 
 * Returns: %TRUE if flags are set, else %FALSE
 *
 * Since: 9.6.0
 */
gboolean
ags_ipc_server_test_flags(AgsIPCServer *ipc_server, AgsIPCServerFlags flags)
{
  gboolean retval;  
  
  GRecMutex *ipc_server_mutex;

  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return(FALSE);
  }

  /* get ipc_server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  /* test */
  g_rec_mutex_lock(ipc_server_mutex);

  retval = ((flags & (ipc_server->flags)) != 0) ? TRUE: FALSE;
  
  g_rec_mutex_unlock(ipc_server_mutex);

  return(retval);
}

/**
 * ags_ipc_server_set_flags:
 * @ipc_server: the #AgsIPCServer
 * @flags: the flags
 *
 * Set flags.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_set_flags(AgsIPCServer *ipc_server, AgsIPCServerFlags flags)
{
  GRecMutex *ipc_server_mutex;

  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return;
  }

  /* get ipc_server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  /* set flags */
  g_rec_mutex_lock(ipc_server_mutex);

  ipc_server->flags = (flags | (ipc_server->flags));

  g_rec_mutex_unlock(ipc_server_mutex);
}

/**
 * ags_ipc_server_unset_flags:
 * @ipc_server: the #AgsIPCServer
 * @flags: the flags
 *
 * Unset flags.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_unset_flags(AgsIPCServer *ipc_server, AgsIPCServerFlags flags)
{
  GRecMutex *ipc_server_mutex;

  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return;
  }

  /* get ipc_server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  /* set flags */
  g_rec_mutex_lock(ipc_server_mutex);

  ipc_server->flags = ((~flags) & (ipc_server->flags));

  g_rec_mutex_unlock(ipc_server_mutex);
}

gint
ags_ipc_server_get_max_connections(AgsIPCServer *ipc_server)
{
  gint max_connections;
  
  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return(0);
  }

  max_connections = 0;

  g_object_get(ipc_server,
	       "max-connections", &max_connections,
	       NULL);
  
  return(max_connections);
}

void
ags_ipc_server_set_max_connections(AgsIPCServer *ipc_server,
				   gint max_connections)
{
  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return;
  }

  g_object_set(ipc_server,
	       "max-connections", max_connections,
	       NULL);
}

gchar*
ags_ipc_server_get_socket_path(AgsIPCServer *ipc_server)
{
  gchar *socket_path;
  
  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return(NULL);
  }

  socket_path = NULL;

  g_object_get(ipc_server,
	       "socket-path", &socket_path,
	       NULL);
  
  return(socket_path);
}

void
ags_ipc_server_set_socket_path(AgsIPCServer *ipc_server,
			       gchar *socket_path)
{
  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return;
  }

  g_object_set(ipc_server,
	       "socket-path", socket_path,
	       NULL);
}

/**
 * ags_ipc_server_add_connection:
 * @ipc_server: the #AgsIPCServer
 * @ipc_connection: the #AgsIPCConnection
 *
 * Add @ipc_connection to @ipc_server.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_add_connection(AgsIPCServer *ipc_server,
			      GObject *ipc_connection)
{
  gboolean success;

  GRecMutex *ipc_server_mutex;

  if(!AGS_IS_IPC_SERVER(ipc_server) ||
     !AGS_IS_IPC_CONNECTION(ipc_connection)){
    return;
  }

  /* get ipc_server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  success = FALSE;
  
  g_rec_mutex_lock(ipc_server_mutex);

  if(g_list_find(ipc_server->connection, ipc_connection) == NULL){
    success = TRUE;
    
    g_object_ref(ipc_connection);
    ipc_server->connection = g_list_prepend(ipc_server->connection,
					    ipc_connection);
  }

  g_rec_mutex_unlock(ipc_server_mutex);

  if(success){
    g_object_set(ipc_connection,
		 "ipc-server", ipc_server,
		 NULL);
  }
}

/**
 * ags_ipc_server_remove_connection:
 * @ipc_server: the #AgsIPCServer
 * @ipc_connection: the #AgsIPCConnection
 *
 * Remove @ipc_connection from @ipc_server.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_remove_connection(AgsIPCServer *ipc_server,
				 GObject *ipc_connection)
{
  gboolean success;
  
  GRecMutex *ipc_server_mutex;

  if(!AGS_IS_IPC_SERVER(ipc_server) ||
     !AGS_IS_IPC_CONNECTION(ipc_connection)){
    return;
  }

  /* get ipc_server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  success = FALSE;
  
  g_rec_mutex_lock(ipc_server_mutex);

  if(g_list_find(ipc_server->connection, ipc_connection) != NULL){
    success = TRUE;
    
    ipc_server->connection = g_list_remove(ipc_server->connection,
					   ipc_connection);
  }
  
  g_rec_mutex_unlock(ipc_server_mutex);

  if(success){
    g_object_set(ipc_connection,
		 "ipc-server", NULL,
		 NULL);

    g_object_unref(ipc_connection);
  }
}

/**
 * ags_ipc_server_get_controller:
 * @ipc_server: the #AgsIPCServer
 *
 * Get IPC controller of @ipc_server.
 * 
 * Returns: (transfer full): the #GList-struct containing controllers
 * 
 * Since: 9.6.0
 */
GList*
ags_ipc_server_get_controller(AgsIPCServer *ipc_server)
{
  GList *start_controller;

  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return(NULL);
  }

  start_controller = NULL;

  g_object_get(ipc_server,
	       "controller", &start_controller,
	       NULL);

  return(start_controller);
}

/**
 * ags_ipc_server_add_controller:
 * @ipc_server: the #AgsIPCServer
 * @ipc_controller: the #AgsIPCController
 *
 * Add @ipc_controller to @ipc_server.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_add_controller(AgsIPCServer *ipc_server,
			      GObject *ipc_controller)
{
  gboolean success;
  
  GRecMutex *ipc_server_mutex;

  if(!AGS_IS_IPC_SERVER(ipc_server) ||
     !AGS_IS_IPC_CONTROLLER(ipc_controller)){
    return;
  }

  /* get ipc_server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  success = FALSE;
  
  g_rec_mutex_lock(ipc_server_mutex);

  if(g_list_find(ipc_server->controller, ipc_controller) == NULL){
    success = TRUE;
    
    g_object_ref(ipc_controller);
    ipc_server->controller = g_list_prepend(ipc_server->controller,
					    ipc_controller);
  }
  
  g_rec_mutex_unlock(ipc_server_mutex);

  if(success){
    g_object_set(ipc_controller,
		 "ipc-server", ipc_server,
		 NULL);
  }
}

/**
 * ags_ipc_server_remove_controller:
 * @ipc_server: the #AgsIPCServer
 * @ipc_controller: the #AgsIPCController
 *
 * Remove @ipc_controller from @ipc_server.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_remove_controller(AgsIPCServer *ipc_server,
				 GObject *ipc_controller)
{
  gboolean success;
  
  GRecMutex *ipc_server_mutex;

  if(!AGS_IS_IPC_SERVER(ipc_server) ||
     !AGS_IS_IPC_CONTROLLER(ipc_controller)){
    return;
  }

  /* get ipc_server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  success = FALSE;
  
  g_rec_mutex_lock(ipc_server_mutex);

  if(g_list_find(ipc_server->controller, ipc_controller) != NULL){
    success = TRUE;
    
    ipc_server->controller = g_list_remove(ipc_server->controller,
					   ipc_controller);

    g_object_unref(ipc_controller);
  }
  
  g_rec_mutex_unlock(ipc_server_mutex);

  if(success){
    g_object_set(ipc_controller,
		 "ipc-server", NULL,
		 NULL);
  }
}

/**
 * ags_ipc_server_add_default_controller:
 * @ipc_server: the #AgsIPCServer
 *
 * Add default controlers to @ipc_server.
 * 
 * Since: 9.6.2
 */
void
ags_ipc_server_add_default_controller(AgsIPCServer *ipc_server)
{
  AgsIPCFrontController *front_controller;
  AgsIPCSendController *send_controller;
  
  if(!AGS_IS_IPC_SERVER(ipc_server)){
    return;
  }

  /* front controller */
  front_controller = ags_ipc_front_controller_new();
  g_object_set(front_controller,
	       "ipc-server", ipc_server,
	       NULL);

  g_object_set(ipc_server,
	       "front-controller", front_controller,
	       NULL);

  /* send controller */
  send_controller = ags_ipc_send_controller_new();
  g_object_set(send_controller,
	       "ipc-server", ipc_server,
	       NULL);

  ags_ipc_server_add_controller(ipc_server,
				(GObject *) send_controller);
}

void
ags_ipc_server_real_start(AgsIPCServer *ipc_server)
{
  AgsIPCFrontController *ipc_front_controller;
  
  GError *error;
  
  GRecMutex *ipc_server_mutex;

  if(ags_ipc_server_test_flags(ipc_server, AGS_IPC_SERVER_STARTED)){
    return;
  }

  ags_ipc_server_set_flags(ipc_server, AGS_IPC_SERVER_STARTED);

  /* get IPC server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  /* create socket */
  //  g_rec_mutex_lock(ipc_server_mutex);

  error = NULL;
  ipc_server->unix_socket = g_socket_new(G_SOCKET_FAMILY_UNIX,
					 G_SOCKET_TYPE_STREAM,
					 G_SOCKET_PROTOCOL_DEFAULT,
					 &error);
  if(error != NULL){
    //    g_rec_mutex_unlock(ipc_server_mutex);

    ags_ipc_server_unset_flags(ipc_server, AGS_IPC_SERVER_STARTED);
    
    if(ipc_server->unix_socket != NULL){
      g_object_unref(ipc_server->unix_socket);
    }

    ipc_server->unix_socket = NULL;
    
    ipc_server->unix_fd = -1;
    
    ags_logger_flog(logger,
		    AGS_LOGGER_GENERIC_SCOPE,
		    AGS_LOGGER_CRITICAL,
		    "AgsIPCServer - %s", error->message);

    g_error_free(error);

    return;
  }

  ipc_server->unix_fd = g_socket_get_fd(ipc_server->unix_socket);
  
  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,		      
		  "AgsIPCServer: socket path = %s", ipc_server->socket_path);
  
  ipc_server->socket_address = g_unix_socket_address_new(ipc_server->socket_path);
  
  //  g_rec_mutex_unlock(ipc_server_mutex);

  error = NULL;
  g_socket_bind(ipc_server->unix_socket,
		ipc_server->socket_address,
		FALSE,
		&error);
  
  if(error != NULL){
    ags_ipc_server_unset_flags(ipc_server, AGS_IPC_SERVER_STARTED);
    
    if(ipc_server->unix_socket != NULL){
      g_object_unref(ipc_server->unix_socket);
      
      ipc_server->unix_socket = NULL;
    }

    ipc_server->unix_fd = -1;

    if(ipc_server->socket_address != NULL){
      g_object_unref(ipc_server->socket_address);
      
      ipc_server->socket_address = NULL;
    }
    
    ags_logger_flog(logger,
		    AGS_LOGGER_GENERIC_SCOPE,
		    AGS_LOGGER_CRITICAL,
		    "AgsIPCServer - %s", error->message);

    g_error_free(error);

    return;
  }
  
  ags_ipc_server_set_flags(ipc_server, AGS_IPC_SERVER_RUNNING);

  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,		      
		  "starting IPC listen and dispatch threads");

  /* create listen and dispatch thread */
  ipc_server->listen_thread = g_thread_new("Advanced Gtk+ Sequencer IPC Server - listen thread",
					   ags_ipc_server_listen_thread,
					   ipc_server);

  ipc_server->dispatch_thread = g_thread_new("Advanced Gtk+ Sequencer IPC Server - dispatch thread",
					     ags_ipc_server_dispatch_thread,
					     ipc_server);

  /* controller */
  ipc_front_controller = NULL;
  
  g_object_get(ipc_server,
	       "front-controller", &ipc_front_controller,
	       NULL);

  if(ipc_front_controller != NULL){
    ags_ipc_front_controller_start_delegate(ipc_front_controller);
    
    g_object_unref(ipc_front_controller);
  }
}

/**
 * ags_ipc_server_start:
 * @ipc_server: the #AgsIPCServer
 * 
 * Start IPC server.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_start(AgsIPCServer *ipc_server)
{
  g_return_if_fail(AGS_IS_IPC_SERVER(ipc_server));
  
  g_object_ref((GObject *) ipc_server);
  g_signal_emit(G_OBJECT(ipc_server),
		ipc_server_signals[START], 0);
  g_object_unref((GObject *) ipc_server);
}

void
ags_ipc_server_real_stop(AgsIPCServer *ipc_server)
{
  AgsIPCFrontController *ipc_front_controller;
  
  GList *start_controller, *controller;

  GError *error;
  
  GRecMutex *ipc_server_mutex;

  if(!ags_ipc_server_test_flags(ipc_server, AGS_IPC_SERVER_RUNNING)){
    return;
  }
  
  /* get IPC server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  /* stop */
  ags_ipc_server_set_flags(ipc_server, AGS_IPC_SERVER_TERMINATING);
  ags_ipc_server_unset_flags(ipc_server, AGS_IPC_SERVER_RUNNING);

  //TODO:JK: this was disabled as a work-around
#if 0
  g_thread_join(ipc_server->listen_thread);
  g_thread_join(ipc_server->dispatch_thread);
#endif
  
  /* controller */
  ipc_front_controller = NULL;
  
  g_object_get(ipc_server,
	       "front-controller", &ipc_front_controller,
	       NULL);
  
  if(ipc_front_controller != NULL){
    ags_ipc_front_controller_stop_delegate(ipc_front_controller);
    
    g_object_unref(ipc_front_controller);
  }

  /* close fd */
  //  g_rec_mutex_lock(ipc_server_mutex);

  if(ipc_server->unix_fd != -1){
    error = NULL;
    g_socket_close(ipc_server->unix_socket,
		   &error);

    if(error != NULL){
      ags_logger_flog(logger,
		      AGS_LOGGER_GENERIC_SCOPE,
		      AGS_LOGGER_CRITICAL,
		      "AgsIPCServer - %s", error->message);

      g_error_free(error);
    }
  
    if(ipc_server->unix_socket != NULL){
      g_object_unref(ipc_server->unix_socket);  
    }

    if(ipc_server->socket_address != NULL){
      g_object_unref(ipc_server->socket_address);      
    }

    ipc_server->unix_socket = NULL;

    ipc_server->unix_fd = -1;

    ipc_server->socket_address = NULL;
  }

  if(g_unlink(ipc_server->socket_path) != 0){
    ags_logger_flog(logger,
		    AGS_LOGGER_GENERIC_SCOPE,
		    AGS_LOGGER_WARNING,
		    "AgsIPCServer - failed to unlink %s - %s", ipc_server->socket_path, g_strerror(errno));
  }

  //  g_rec_mutex_unlock(ipc_server_mutex);

  ags_ipc_server_unset_flags(ipc_server, (AGS_IPC_SERVER_STARTED |
					  AGS_IPC_SERVER_TERMINATING));
}

/**
 * ags_ipc_server_stop:
 * @ipc_server: the #AgsIPCServer
 * 
 * Stop IPC server.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_stop(AgsIPCServer *ipc_server)
{
  g_return_if_fail(AGS_IS_IPC_SERVER(ipc_server));
  
  g_object_ref((GObject *) ipc_server);
  g_signal_emit(G_OBJECT(ipc_server),
		ipc_server_signals[STOP], 0);
  g_object_unref((GObject *) ipc_server);
}

gboolean
ags_ipc_server_real_listen(AgsIPCServer *ipc_server)
{
  gboolean created_connection;

  GError *error;

  GRecMutex *ipc_server_mutex;
  
  if(!ags_ipc_server_test_flags(ipc_server, AGS_IPC_SERVER_STARTED)){
    return(FALSE);
  }
  
  /* get IPC server mutex */
  ipc_server_mutex = AGS_IPC_SERVER_GET_OBJ_MUTEX(ipc_server);

  if(ipc_server->unix_fd != -1){
    //    g_rec_mutex_lock(ipc_server_mutex);

    error = NULL;
    g_socket_listen(ipc_server->unix_socket,
		    &error);
    
    //    g_rec_mutex_unlock(ipc_server_mutex);

    if(error != NULL){
      ags_logger_flog(logger,
		      AGS_LOGGER_GENERIC_SCOPE,
		      AGS_LOGGER_CRITICAL,
		      "AgsIPCServer - %s", error->message);

      g_error_free(error);
    }
  }
  
  created_connection = FALSE;
  
  if(ipc_server->unix_fd != -1){
    GSocket *connection_socket;
    
    //    g_rec_mutex_lock(ipc_server_mutex);

    error = NULL;
    connection_socket = g_socket_accept(ipc_server->unix_socket,
					NULL,
					&error);

    //    g_rec_mutex_unlock(ipc_server_mutex);

    if(error != NULL){
      if(!g_error_matches(error, G_IO_ERROR, G_IO_ERROR_WOULD_BLOCK)){
	ags_logger_flog(logger,
			AGS_LOGGER_GENERIC_SCOPE,
			AGS_LOGGER_CRITICAL,
			"AgsIPCServer - %s", error->message);
      }

      g_error_free(error);
    }

    if(connection_socket != NULL){
      AgsIPCConnection *ipc_connection;

      created_connection = TRUE;

      ags_logger_flog(logger,
		      AGS_LOGGER_GENERIC_SCOPE,
		      AGS_LOGGER_MESSAGE,		      
		      "AgsIPCServer: created connection");

      ipc_connection = ags_ipc_connection_new((GObject *) ipc_server);

      ipc_connection->socket = connection_socket;
      ipc_connection->fd = g_socket_get_fd(connection_socket);

      g_object_set(connection_socket,
		   "blocking", FALSE,
		   NULL);
      
      ags_ipc_connection_set_flags(ipc_connection,
				   (AGS_IPC_CONNECTION_ACTIVE));
      
      ags_ipc_server_add_connection(ipc_server,
				    (GObject *) ipc_connection);
    }
  }

  return(created_connection);
}

/**
 * ags_ipc_server_listen:
 * @ipc_server: the #AgsIPCServer
 * 
 * Listen as IPC server.
 * 
 * Returns: %TRUE as a new connection was initiated, otherwise %FALSE
 * 
 * Since: 9.6.0
 */
gboolean
ags_ipc_server_listen(AgsIPCServer *ipc_server)
{
  gboolean created_connection;

  g_return_val_if_fail(AGS_IS_IPC_SERVER(ipc_server), FALSE);
  
  g_object_ref((GObject *) ipc_server);
  g_signal_emit(G_OBJECT(ipc_server),
		ipc_server_signals[LISTEN], 0,
		&created_connection);
  g_object_unref((GObject *) ipc_server);

  return(created_connection);
}

void
ags_ipc_server_real_dispatch(AgsIPCServer *ipc_server)
{
  GList *start_list, *list;

  guchar *slip_buffer;

  guint data_length;

  if(!ags_ipc_server_test_flags(ipc_server, AGS_IPC_SERVER_STARTED)){
    return;
  }

  start_list = NULL;
  
  g_object_get(ipc_server,
	       "connection", &start_list,
	       NULL);
  
  list = start_list;

  while(list != NULL){
    int fd;

    GRecMutex *ipc_connection_mutex;

    /* get ipc_connection mutex */
    ipc_connection_mutex = AGS_IPC_CONNECTION_GET_OBJ_MUTEX(list->data);
    
    /* get fd */
    //    g_rec_mutex_lock(ipc_connection_mutex);

    fd = AGS_IPC_CONNECTION(list->data)->fd;
    
    //    g_rec_mutex_unlock(ipc_connection_mutex);

    if(fd == -1){
      ags_ipc_server_remove_connection(ipc_server,
				       list->data);
      
      list = list->next;

      continue;
    }

    g_object_ref(list->data);
    slip_buffer = ags_ipc_connection_read_bytes(list->data,
						&data_length);

    if(slip_buffer != NULL){
      GList *start_ipc_response, *ipc_response;

      guchar *packet;

      guint packet_size;

      ags_logger_flog(logger,
		      AGS_LOGGER_GENERIC_SCOPE,
		      AGS_LOGGER_MESSAGE,		      
		      "AgsIPCServer: ipc-front-controller-do-request()");

      packet = ags_ipc_util_slip_decode(slip_buffer,
					data_length,
					&packet_size);

      ipc_response = 
	start_ipc_response = ags_ipc_front_controller_do_request((AgsIPCFrontController *) ipc_server->front_controller,
								 list->data,
								 packet, packet_size);

      while(ipc_response != NULL){
	ags_ipc_connection_write_response(list->data,
					  ipc_response->data);

	ipc_response = ipc_response->next;
      }

      g_list_free_full(start_ipc_response,
		       g_object_unref);

      //NOTE:JK: packet changes owner AgsIPCMessage:message is a guchar pointer
#if 0
      /* free packet */      
      if(packet != NULL){
	g_free(packet);
      }
#endif
    }

    //NOTE:JK: slip_buffer is owned by AgsIPCConnection
#if 0
    /* free slip buffer */      
    if(slip_buffer != NULL){
      g_free(slip_buffer);
    }
#endif
    
    g_object_unref(list->data);

    list = list->next;
  }
      
  g_list_free_full(start_list,
		   g_object_unref);
}

/**
 * ags_ipc_server_dispatch:
 * @ipc_server: the #AgsIPCServer
 * 
 * Dispatch the IPC server.
 * 
 * Since: 9.6.0
 */
void
ags_ipc_server_dispatch(AgsIPCServer *ipc_server)
{
  g_return_if_fail(AGS_IS_IPC_SERVER(ipc_server));
  
  g_object_ref((GObject *) ipc_server);
  g_signal_emit(G_OBJECT(ipc_server),
		ipc_server_signals[DISPATCH], 0);
  g_object_unref((GObject *) ipc_server);
}

void*
ags_ipc_server_listen_thread(void *ptr)
{
  AgsIPCServer *ipc_server;

  gboolean created_connection;

  ipc_server = AGS_IPC_SERVER(ptr);
  
  usleep(1000000);
  
  while(ags_ipc_server_test_flags(ipc_server, AGS_IPC_SERVER_RUNNING)){    
    created_connection = ags_ipc_server_listen(ipc_server);

    if(!created_connection){
      ags_time_nanosleep(ipc_server->accept_delay);
    }
  }
  
  g_thread_exit(NULL);

  return(NULL);
}

void*
ags_ipc_server_dispatch_thread(void *ptr)
{
  AgsIPCServer *ipc_server;

  ipc_server = AGS_IPC_SERVER(ptr);
  
  usleep(1000000);
  
  while(ags_ipc_server_test_flags(ipc_server, AGS_IPC_SERVER_RUNNING)){
    ags_ipc_server_dispatch(ipc_server);

    ags_time_nanosleep(ipc_server->dispatch_delay);
  }
  
  g_thread_exit(NULL);

  return(NULL);
}

/**
 * ags_ipc_server_new:
 * @socket_path: the socket path
 * @max_connections: the maximum connections
 *
 * Create a new instance of #AgsIPCServer
 * 
 * Returns: the #AgsIPCServer instance
 *
 * Since: 9.6.0
 */
AgsIPCServer*
ags_ipc_server_new(gchar *socket_path,
		   gint max_connections)
{
  AgsIPCServer *ipc_server;

  ipc_server = (AgsIPCServer *) g_object_new(AGS_TYPE_IPC_SERVER,
					     "socket-path", socket_path,
					     "max-connections", max_connections,
					     NULL);

  return(ipc_server);
}
