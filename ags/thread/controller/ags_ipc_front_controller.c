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

#include <ags/thread/controller/ags_ipc_front_controller.h>

#include <ags/thread/ags_ipc_server.h>
#include <ags/thread/ags_ipc_message.h>
#include <ags/thread/ags_ipc_response.h>

#include <stdlib.h>
#include <math.h>

#ifdef __APPLE__
#include <mach/clock.h>
#include <mach/mach.h>
#endif

#include <ags/i18n.h>

static void ags_ipc_front_controller_class_init(AgsIPCFrontControllerClass *ipc_front_controller);
static void ags_ipc_front_controller_init(AgsIPCFrontController *ipc_front_controller);
static void ags_ipc_front_controller_set_property(GObject *gobject,
						  guint prop_id,
						  const GValue *value,
						  GParamSpec *param_spec);
static void ags_ipc_front_controller_get_property(GObject *gobject,
						  guint prop_id,
						  GValue *value,
						  GParamSpec *param_spec);
static void ags_ipc_front_controller_dispose(GObject *gobject);
static void ags_ipc_front_controller_finalize(GObject *gobject);

static void* ags_ipc_front_controller_delegate_thread(void *ptr);

static void ags_ipc_front_controller_real_start_delegate(AgsIPCFrontController *ipc_front_controller);
static void ags_ipc_front_controller_real_stop_delegate(AgsIPCFrontController *ipc_front_controller);

static gsize ags_ipc_front_controller_read_bundle(AgsIPCFrontController *ipc_front_controller,
						  AgsIPCConnection *ipc_connection,
						  guchar *packet, gsize packet_size,
						  gsize offset);
static gsize ags_ipc_front_controller_read_message(AgsIPCFrontController *ipc_front_controller,
						   AgsIPCConnection *ipc_connection,
						   guchar *packet, gsize packet_size,
						   gsize offset,
						   gint32 tv_sec, gint32 tv_fraction, gboolean immediately);

static gpointer ags_ipc_front_controller_real_do_request(AgsIPCFrontController *ipc_front_controller,
							 AgsIPCConnection *ipc_connection,
							 guchar *packet, gsize packet_size);

/**
 * SECTION:ags_ipc_front_controller
 * @short_description: IPC front controller
 * @title: AgsIPCFrontController
 * @section_id:
 * @include: ags/audio/ipc/controller/ags_ipc_front_controller.h
 *
 * The #AgsIPCFrontController implements the IPC front controller.
 */

enum{
  PROP_0,
};

enum{
  START_DELEGATE,
  STOP_DELEGATE,
  DO_REQUEST,
  LAST_SIGNAL,
};

static gpointer ags_ipc_front_controller_parent_class = NULL;
static guint ipc_front_controller_signals[LAST_SIGNAL];

GType
ags_ipc_front_controller_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_front_controller = 0;

    static const GTypeInfo ags_ipc_front_controller_info = {
      sizeof (AgsIPCFrontControllerClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_front_controller_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCFrontController),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_front_controller_init,
    };
    
    ags_type_ipc_front_controller = g_type_register_static(AGS_TYPE_IPC_CONTROLLER,
							   "AgsIPCFrontController",
							   &ags_ipc_front_controller_info,
							   0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_front_controller);
  }

  return(g_define_type_id__static);
}

GType
ags_ipc_front_controller_flags_get_type()
{
  static gsize g_flags_type_id__static;

  if(g_once_init_enter(&g_flags_type_id__static)){
    static const GFlagsValue values[] = {
      { AGS_IPC_FRONT_CONTROLLER_DELEGATE_STARTED, "AGS_IPC_FRONT_CONTROLLER_DELEGATE_STARTED", "ipc-front-controller-delegate-started" },
      { AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING, "AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING", "ipc-front-controller-delegate-running" },
      { AGS_IPC_FRONT_CONTROLLER_DELEGATE_TERMINATING, "AGS_IPC_FRONT_CONTROLLER_DELEGATE_TERMINATING", "ipc-front-controller-delegate-terminating" },
      { 0, NULL, NULL }
    };

    GType g_flags_type_id = g_flags_register_static(g_intern_static_string("AgsIPCFrontControllerFlags"), values);

    g_once_init_leave(&g_flags_type_id__static, g_flags_type_id);
  }
  
  return(g_flags_type_id__static);
}

void
ags_ipc_front_controller_class_init(AgsIPCFrontControllerClass *ipc_front_controller)
{
  GObjectClass *gobject;
  GParamSpec *param_spec;
  
  ags_ipc_front_controller_parent_class = g_type_class_peek_parent(ipc_front_controller);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_front_controller;

  //  gobject->set_property = ags_ipc_front_controller_set_property;
  //  gobject->get_property = ags_ipc_front_controller_get_property;

  gobject->dispose = ags_ipc_front_controller_dispose;
  gobject->finalize = ags_ipc_front_controller_finalize;

  /* properties */

  /* AgsIPCFrontControllerClass */
  ipc_front_controller->start_delegate = ags_ipc_front_controller_real_start_delegate;
  ipc_front_controller->stop_delegate = ags_ipc_front_controller_real_stop_delegate;

  ipc_front_controller->do_request = ags_ipc_front_controller_real_do_request;

  /* signals */
  /**
   * AgsIPCFrontController::start-delegate:
   * @ipc_front_controller: the #AgsIPCFrontController
   *
   * The ::start-delegate signal is emited during start of delegating messages.
   *
   * Since: 9.5.1
   */
  ipc_front_controller_signals[START_DELEGATE] =
    g_signal_new("start-delegate",
		 G_TYPE_FROM_CLASS(ipc_front_controller),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCFrontControllerClass, start_delegate),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);

  /**
   * AgsIPCFrontController::stop-delegate:
   * @ipc_front_controller: the #AgsIPCFrontController
   *
   * The ::stop-delegate signal is emited during stop of delegating messages.
   *
   * Since: 9.5.1
   */
  ipc_front_controller_signals[STOP_DELEGATE] =
    g_signal_new("stop-delegate",
		 G_TYPE_FROM_CLASS(ipc_front_controller),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCFrontControllerClass, stop_delegate),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);

  /**
   * AgsIPCFrontController::do-request:
   * @ipc_front_controller: the #AgsIPCFrontController
   * @ipc_connection: the #AgsIPCConnection
   * @packet: the packet received
   * @packet_size: the packet size
   *
   * The ::do-request signal is emited during do request of front controller.
   *
   * Since: 9.5.1
   */
  ipc_front_controller_signals[DO_REQUEST] =
    g_signal_new("do-request",
		 G_TYPE_FROM_CLASS(ipc_front_controller),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCFrontControllerClass, do_request),
		 NULL, NULL,
		 ags_cclosure_marshal_POINTER__OBJECT_POINTER_INT64,
		 G_TYPE_POINTER, 3,
		 G_TYPE_OBJECT,
		 G_TYPE_POINTER,
		 G_TYPE_INT64);
}

void
ags_ipc_front_controller_init(AgsIPCFrontController *ipc_front_controller)
{
  g_object_set(ipc_front_controller,
	       "context-path", "/",
	       NULL);

  ipc_front_controller->flags = 0;

  ipc_front_controller->delegate_timeout = 0;

  ags_atomic_int_set(&(ipc_front_controller->do_reset),
		   FALSE);

  g_mutex_init(&(ipc_front_controller->delegate_mutex));

  g_cond_init(&(ipc_front_controller->delegate_cond));
  
  ipc_front_controller->delegate_thread = NULL;
  
  ipc_front_controller->message = NULL;
}

void
ags_ipc_front_controller_set_property(GObject *gobject,
				      guint prop_id,
				      const GValue *value,
				      GParamSpec *param_spec)
{
  AgsIPCFrontController *ipc_front_controller;

  GRecMutex *ipc_controller_mutex;

  ipc_front_controller = AGS_IPC_FRONT_CONTROLLER(gobject);

  /* get ipc controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);
  
  switch(prop_id){
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_front_controller_get_property(GObject *gobject,
				      guint prop_id,
				      GValue *value,
				      GParamSpec *param_spec)
{
  AgsIPCFrontController *ipc_front_controller;

  GRecMutex *ipc_controller_mutex;

  ipc_front_controller = AGS_IPC_FRONT_CONTROLLER(gobject);

  /* get ipc controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);
  
  switch(prop_id){
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_front_controller_dispose(GObject *gobject)
{
  AgsIPCFrontController *ipc_front_controller;

  ipc_front_controller = AGS_IPC_FRONT_CONTROLLER(gobject);
  
  if(ipc_front_controller->message != NULL){
    g_list_free_full(ipc_front_controller->message,
		     (GDestroyNotify) g_object_unref);

    ipc_front_controller->message = NULL;
  }

  /* call parent */
  G_OBJECT_CLASS(ags_ipc_front_controller_parent_class)->dispose(gobject);
}

void
ags_ipc_front_controller_finalize(GObject *gobject)
{
  AgsIPCFrontController *ipc_front_controller;

  ipc_front_controller = AGS_IPC_FRONT_CONTROLLER(gobject);

  if(ipc_front_controller->message != NULL){
    g_list_free_full(ipc_front_controller->message,
		     (GDestroyNotify) g_object_unref);
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_front_controller_parent_class)->finalize(gobject);
}

void*
ags_ipc_front_controller_delegate_thread(void *ptr)
{
  AgsIPCServer *ipc_server;
  AgsIPCFrontController *ipc_front_controller;

  AgsIPCBufferUtil ipc_buffer_util;

  GList *start_controller, *controller;
  
  gint64 time_now, time_next;
  gint64 current_time;
  
  GRecMutex *ipc_controller_mutex;

  ipc_front_controller = AGS_IPC_FRONT_CONTROLLER(ptr);

  ipc_buffer_util.major = 1;
  ipc_buffer_util.minor = 0;

  ipc_server = NULL;
  
  g_object_get(ipc_front_controller,
	       "ipc-server", &ipc_server,
	       NULL);

  start_controller = NULL;
  
  g_object_get(ipc_server,
	       "controller", &start_controller,
	       NULL);
  
  /* get IPC front controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);

  time_next = 0;

  ags_ipc_front_controller_set_flags(ipc_front_controller,
				     AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING);
  
  while(ags_ipc_front_controller_test_flags(ipc_front_controller, AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING)){
    GList *start_message, *message;
    GList *start_list, *list;
    
    g_mutex_lock(&(ipc_front_controller->delegate_mutex));

    time_now = g_get_monotonic_time();
    ipc_front_controller->delegate_timeout = time_now + (G_TIME_SPAN_SECOND / 30);
    
    while(!ags_atomic_int_get(&(ipc_front_controller->do_reset)) &&
	  ((time_now < time_next) &&
	   (time_now < ipc_front_controller->delegate_timeout)) &&
	  ags_ipc_front_controller_test_flags(ipc_front_controller, AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING) &&
	  time_now > 0){
      g_cond_wait_until(&(ipc_front_controller->delegate_cond),
			&(ipc_front_controller->delegate_mutex),
			ipc_front_controller->delegate_timeout);
      
      time_now = g_get_monotonic_time();
    }

    ags_atomic_int_set(&(ipc_front_controller->do_reset),
		     FALSE);
    
    g_mutex_unlock(&(ipc_front_controller->delegate_mutex));

    /* check delegate */
    g_rec_mutex_lock(ipc_controller_mutex);

    start_message = NULL;
    list =
      start_list = g_list_copy_deep(ipc_front_controller->message,
				    (GCopyFunc) g_object_ref,
				    NULL);

    while(list != NULL){
      if(AGS_IPC_MESSAGE(list->data)->immediately){
	start_message = g_list_prepend(start_message,
				       list->data);
	g_object_ref(list->data);
	
	ags_ipc_front_controller_remove_message(ipc_front_controller,
						list->data);
      }else{
	current_time = AGS_IPC_MESSAGE(list->data)->tv_sec + AGS_IPC_MESSAGE(list->data)->tv_fraction / 4.294967296 * 1000.0;
      
	if(current_time < time_now){
	  start_message = g_list_prepend(start_message,
					 list->data);
	  g_object_ref(list->data);
	  
	  ags_ipc_front_controller_remove_message(ipc_front_controller,
						  list->data);
	}else{
	  break;
	}
      }

      list = list->next;
    }
    
    g_rec_mutex_unlock(ipc_controller_mutex);

    g_list_free_full(start_list,
		     (GDestroyNotify) g_object_unref);
    
    message = 
      start_message = g_list_reverse(start_message);

    while(message != NULL){
      GList *start_ipc_response, *ipc_response;

      AgsIPCMessage *current;
      
      gchar *path;

      ags_ipc_buffer_util_get_string(&ipc_buffer_util,
				     AGS_IPC_MESSAGE(message->data)->message,
				     &path, NULL);

      controller = start_controller;
      start_ipc_response = NULL;
      
      while(controller != NULL){
	gboolean success;
	
	GRecMutex *mutex;

	/* get IPC controller mutex */
	mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(controller->data);

	/* match path */
	g_rec_mutex_lock(mutex);
	
	success = !g_strcmp0(AGS_IPC_CONTROLLER(controller->data)->context_path,
			     path);

	g_rec_mutex_unlock(mutex);
	
	if(success){
	  current = AGS_IPC_MESSAGE(message->data);
	  
	  /* delegate */
	  if(AGS_IS_IPC_ACTION_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_action_controller_run_action(controller->data,
								      current->ipc_connection,
								      current->message, current->message_size);
	  }else if(AGS_IS_IPC_CONFIG_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_config_controller_apply_config(controller->data,
									current->ipc_connection,
									current->message, current->message_size);
	  }else if(AGS_IS_IPC_INFO_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_info_controller_get_info(controller->data,
								  current->ipc_connection,
								  current->message, current->message_size);
	  }else if(AGS_IS_IPC_METER_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_meter_controller_monitor_meter(controller->data,
									current->ipc_connection,
									current->message, current->message_size);
	  }else if(AGS_IS_IPC_NODE_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_node_controller_get_data(controller->data,
								  current->ipc_connection,
								  current->message, current->message_size);
	  }else if(AGS_IS_IPC_RENEW_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_renew_controller_set_data(controller->data,
								   current->ipc_connection,
								   current->message, current->message_size);
	  }else if(AGS_IS_IPC_STATUS_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_status_controller_get_status(controller->data,
								      current->ipc_connection,
								      current->message, current->message_size);
	  }else if(AGS_IS_IPC_PLUGIN_CONTROLLER(controller->data)){
	    start_ipc_response = ags_ipc_plugin_controller_do_request(AGS_IPC_PLUGIN_CONTROLLER(controller->data),
								      current->ipc_connection,
								      current->message, current->message_size);
	  }
	  
	  break;
	}
	
	controller = controller->next;
      }

      /* write response */
      ipc_response = start_ipc_response;
      
      while(ipc_response != NULL){
	ags_ipc_connection_write_response(current->ipc_connection,
					  ipc_response->data);

	ipc_response = ipc_response->next;
      }

      g_list_free_full(start_ipc_response,
		       g_object_unref);
      
      message = message->next;
    }

    /* free messages */
    g_list_free_full(start_message,
		     (GDestroyNotify) g_object_unref);

    /* next */
    g_rec_mutex_lock(ipc_controller_mutex);

    if(ipc_front_controller->message != NULL){
      time_now = g_get_monotonic_time();

      time_next = AGS_IPC_MESSAGE(ipc_front_controller->message)->tv_sec + AGS_IPC_MESSAGE(ipc_front_controller->message)->tv_fraction / 4.294967296 * 1000.0;

      if(time_next == -1){
	time_next = time_now + 1;
      }else if(time_next > time_now + G_TIME_SPAN_SECOND / 30){
	time_next = time_now + G_TIME_SPAN_SECOND / 30;
      }      
    }else{
      time_now = g_get_monotonic_time();

      time_next = time_now + G_TIME_SPAN_SECOND / 30;
    }
    
    g_rec_mutex_unlock(ipc_controller_mutex);
  }

  g_object_unref(ipc_server);
  
  g_list_free_full(start_controller,
		   g_object_unref);
  
  g_thread_exit(NULL);

  return(NULL);
}

/**
 * ags_ipc_front_controller_test_flags:
 * @ipc_front_controller: the #AgsIPCFrontController
 * @flags: the flags
 *
 * Test @flags to be set on @ipc_front_controller.
 * 
 * Returns: %TRUE if flags are set, else %FALSE
 *
 * Since: 9.5.1
 */
gboolean
ags_ipc_front_controller_test_flags(AgsIPCFrontController *ipc_front_controller, AgsIPCFrontControllerFlags flags)
{
  gboolean retval;  
  
  GRecMutex *ipc_controller_mutex;

  if(!AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller)){
    return(FALSE);
  }

  /* get IPC front controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);

  /* test */
  g_rec_mutex_lock(ipc_controller_mutex);

  retval = (flags & (ipc_front_controller->flags)) ? TRUE: FALSE;
  
  g_rec_mutex_unlock(ipc_controller_mutex);

  return(retval);
}

/**
 * ags_ipc_front_controller_set_flags:
 * @ipc_front_controller: the #AgsIPCFrontController
 * @flags: the flags
 *
 * Set flags.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_front_controller_set_flags(AgsIPCFrontController *ipc_front_controller, AgsIPCFrontControllerFlags flags)
{
  GRecMutex *ipc_controller_mutex;

  if(!AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller)){
    return;
  }

  /* get IPC front controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);
  
  /* set flags */
  g_rec_mutex_lock(ipc_controller_mutex);

  ipc_front_controller->flags |= flags;

  g_rec_mutex_unlock(ipc_controller_mutex);
}

/**
 * ags_ipc_front_controller_unset_flags:
 * @ipc_front_controller: the #AgsIPCFrontController
 * @flags: the flags
 *
 * Unset flags.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_front_controller_unset_flags(AgsIPCFrontController *ipc_front_controller, AgsIPCFrontControllerFlags flags)
{
  GRecMutex *ipc_controller_mutex;

  if(!AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller)){
    return;
  }

  /* get IPC front controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);
  
  /* set flags */
  g_rec_mutex_lock(ipc_controller_mutex);

  ipc_front_controller->flags &= (~flags);

  g_rec_mutex_unlock(ipc_controller_mutex);
}

/**
 * ags_ipc_front_controller_add_message:
 * @ipc_front_controller: the #AgsIPCFrontController
 * @message: the #AgsIPCMessage
 * 
 * Add @message to @ipc_front_controller.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_front_controller_add_message(AgsIPCFrontController *ipc_front_controller,
				     GObject *message)
{
  GRecMutex *ipc_controller_mutex;

  if(!AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller) ||
     message == NULL){
    return;
  }

  /* get IPC front controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);
  
  /* add */
  g_rec_mutex_lock(ipc_controller_mutex);

  if(g_list_find(ipc_front_controller->message, message) == NULL){
    ipc_front_controller->message = g_list_insert_sorted(ipc_front_controller->message,
							 message,
							 ags_ipc_message_sort_func);
    g_object_ref(message);
  }
  
  g_rec_mutex_unlock(ipc_controller_mutex);
}

/**
 * ags_ipc_front_controller_remove_message:
 * @ipc_front_controller: the #AgsIPCFrontController
 * @message: the #AgsIPCMessage
 * 
 * Remove @message from @ipc_front_controller.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_front_controller_remove_message(AgsIPCFrontController *ipc_front_controller,
					GObject *message)
{
  GRecMutex *ipc_controller_mutex;

  if(!AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller) ||
     message == NULL){
    return;
  }

  /* get IPC front controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);

  /* remove */
  g_rec_mutex_lock(ipc_controller_mutex);

  if(g_list_find(ipc_front_controller->message, message) != NULL){
    ipc_front_controller->message = g_list_remove(ipc_front_controller->message,
						  message);
    g_object_unref(message);
  }
  
  g_rec_mutex_unlock(ipc_controller_mutex);
}

void
ags_ipc_front_controller_real_start_delegate(AgsIPCFrontController *ipc_front_controller)
{
  GRecMutex *ipc_controller_mutex;

  /* get IPC front controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_front_controller);

  /* test if already started */
  g_rec_mutex_lock(ipc_controller_mutex);
    
  if(ags_ipc_front_controller_test_flags(ipc_front_controller, AGS_IPC_FRONT_CONTROLLER_DELEGATE_STARTED)){
    g_rec_mutex_unlock(ipc_controller_mutex);
    
    return;
  }

  ags_ipc_front_controller_set_flags(ipc_front_controller, AGS_IPC_FRONT_CONTROLLER_DELEGATE_STARTED);
  
  g_rec_mutex_unlock(ipc_controller_mutex);

  /* create delegate thread */
  ipc_front_controller->delegate_thread = g_thread_new("Advanced Gtk+ Sequencer IPC Server - delegate thread",
						       ags_ipc_front_controller_delegate_thread,
						       ipc_front_controller);
}

/**
 * ags_ipc_front_controller_start_delegate:
 * @ipc_front_controller: the #AgsIPCFrontController
 * 
 * Start delegating.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_front_controller_start_delegate(AgsIPCFrontController *ipc_front_controller)
{
  g_return_if_fail(AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller));
  
  g_object_ref((GObject *) ipc_front_controller);
  g_signal_emit(G_OBJECT(ipc_front_controller),
		ipc_front_controller_signals[START_DELEGATE], 0);
  g_object_unref((GObject *) ipc_front_controller);
}

void
ags_ipc_front_controller_real_stop_delegate(AgsIPCFrontController *ipc_front_controller)
{
  if(!ags_ipc_front_controller_test_flags(ipc_front_controller, AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING)){
    return;
  }

  ags_ipc_front_controller_set_flags(ipc_front_controller, AGS_IPC_FRONT_CONTROLLER_DELEGATE_TERMINATING);
  ags_ipc_front_controller_unset_flags(ipc_front_controller, AGS_IPC_FRONT_CONTROLLER_DELEGATE_RUNNING);

  /* join thread */
  //TODO:JK: this was disabled as a work-around
#if 1
  g_thread_join(ipc_front_controller->delegate_thread);
#endif
  
  ags_ipc_front_controller_unset_flags(ipc_front_controller, (AGS_IPC_FRONT_CONTROLLER_DELEGATE_TERMINATING |
							      AGS_IPC_FRONT_CONTROLLER_DELEGATE_STARTED));
}

/**
 * ags_ipc_front_controller_stop_delegate:
 * @ipc_front_controller: the #AgsIPCFrontController
 * 
 * Stop delegating.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_front_controller_stop_delegate(AgsIPCFrontController *ipc_front_controller)
{
  g_return_if_fail(AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller));
  
  g_object_ref((GObject *) ipc_front_controller);
  g_signal_emit(G_OBJECT(ipc_front_controller),
		ipc_front_controller_signals[STOP_DELEGATE], 0);
  g_object_unref((GObject *) ipc_front_controller);
}

gsize
ags_ipc_front_controller_read_bundle(AgsIPCFrontController *ipc_front_controller,
				     AgsIPCConnection *ipc_connection,
				     guchar *packet, gsize packet_size,
				     gsize offset)
{
  AgsIPCBufferUtil ipc_buffer_util;

  gint32 tv_sec;
  gint32 tv_fraction;
  gboolean immediately;
  gsize read_count;
  gint32 length;

  ipc_buffer_util.major = 1;
  ipc_buffer_util.minor = 0;

  read_count = 8;
    
  ags_ipc_buffer_util_get_timetag(&ipc_buffer_util,
				  packet + offset + read_count,
				  &(tv_sec), &(tv_fraction), &(immediately));
  read_count += 8;

  for(; offset < packet_size;){
    ags_ipc_buffer_util_get_int32(&ipc_buffer_util,
				  packet + offset + read_count,
				  &length);
    read_count += 4;

    if(!g_strcmp0(packet + offset + read_count, "#bundle")){      
      ags_ipc_front_controller_read_bundle(ipc_front_controller,
					   ipc_connection,
					   packet, packet_size,
					   offset + read_count);

      read_count += ((gsize) 4 * ceil((double) length / 4.0));
    }else if(packet[offset + read_count] == '/'){
      ags_ipc_front_controller_read_message(ipc_front_controller,
					    ipc_connection,
					    packet, packet_size,
					    offset + read_count,
					    tv_sec, tv_fraction, immediately);

      read_count += ((gsize) 4 * ceil((double) length / 4.0));
    }else{
      read_count += 1;
	
      g_warning("malformed data");
    }
  }
    
  return(read_count);
}
  
gsize
ags_ipc_front_controller_read_message(AgsIPCFrontController *ipc_front_controller,
				      AgsIPCConnection *ipc_connection,
				      guchar *packet, gsize packet_size,
				      gsize offset,
				      gint32 tv_sec, gint32 tv_fraction, gboolean immediately)
{
  AgsIPCMessage *ipc_message;

  AgsIPCBufferUtil ipc_buffer_util;

  guchar *message;
  gchar *address_pattern;
  gchar *type_tag;

  gsize address_pattern_length;
  gsize type_tag_length;
  gsize data_length;
  gsize read_count;
  guint i;

  ipc_buffer_util.major = 1;
  ipc_buffer_util.minor = 0;

  read_count = 0;

  ags_ipc_buffer_util_get_string(&ipc_buffer_util,
				 packet + offset,
				 &address_pattern, &address_pattern_length);
    
  if(address_pattern == NULL){
    return(0);
  }
    
  read_count += (4 * (gsize) ceil((double) (address_pattern_length + 1) / 4.0));
  free(address_pattern);
    
  type_tag = NULL;

  if(packet_size > offset + read_count){
    if(packet[offset + read_count] == ','){
      ags_ipc_buffer_util_get_string(&ipc_buffer_util,
				     packet + offset + read_count,
				     &type_tag, &type_tag_length);

      read_count += (4 * (gsize) ceil((double) (type_tag_length + 1) / 4.0));
    }
  }

  data_length = 0;
    
  if(type_tag != NULL){
    for(i = 1; i < type_tag_length; i++){
      switch(type_tag[i]){
      case AGS_IPC_UTIL_TYPE_TAG_STRING_TRUE:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_FALSE:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_NIL:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_INFINITE:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_ARRAY_START:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_ARRAY_END:
	{
	  //empty
	}
	break;
      case AGS_IPC_UTIL_TYPE_TAG_STRING_CHAR:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_INT32:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_FLOAT:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_RGBA:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_MIDI:
	{
	  data_length += 4;
	}
	break;
      case AGS_IPC_UTIL_TYPE_TAG_STRING_INT64:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_DOUBLE:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_TIMETAG:
	{
	  data_length += 8;
	}
	break;
      case AGS_IPC_UTIL_TYPE_TAG_STRING_SYMBOL:
      case AGS_IPC_UTIL_TYPE_TAG_STRING_STRING:
	{
	  gsize length;

	  length = strlen(packet + offset + read_count + data_length);

	  data_length += (4 * (gsize) ceil((double) (length + 1) / 4.0));
	}
	break;
      case AGS_IPC_UTIL_TYPE_TAG_STRING_BLOB:
	{
	  gint32 data_size;

	  ags_ipc_buffer_util_get_int32(&ipc_buffer_util,
					packet + offset + read_count + data_length,
					&data_size);

	  data_length += data_size;
	}
	break;
      }
    }

    free(type_tag);
  }

  read_count += (4 * (gsize) ceil((double) data_length / 4.0));

  ipc_message = ags_ipc_message_new();

  message = (guchar *) malloc(read_count * sizeof(guchar));
  memcpy(message,
	 packet + offset,
	 read_count * sizeof(guchar));

  g_object_set(ipc_message,
	       "ipc-connection", ipc_connection,
	       "tv-sec", tv_sec,
	       "tv-fraction", tv_fraction,
	       "immediately", immediately,
	       "message-size", read_count,
	       "message", message,
	       NULL);    

  ags_ipc_front_controller_add_message(ipc_front_controller,
				       (GObject *) ipc_message);
    
  return(read_count);
}

gpointer
ags_ipc_front_controller_real_do_request(AgsIPCFrontController *ipc_front_controller,
					 AgsIPCConnection *ipc_connection,
					 guchar *packet, gsize packet_size)
{
  gint32 tv_sec;
  gint32 tv_fraction;
  gboolean immediately;
  gsize offset;

  if(packet == NULL ||
     packet_size < 0){
    return(NULL);
  }
  
  tv_sec = 0;
  tv_fraction = 0;
  immediately = TRUE;

  for(offset = 4; offset < packet_size;){
    gsize read_count;

#ifdef AGS_DEBUG    
    g_message("%d %d", offset, packet_size);
    g_message("%x[%c]", packet[offset], packet[offset]);
#endif

    read_count = 0;
    
    if(!g_strcmp0(packet + offset, "#bundle")){      
      read_count = ags_ipc_front_controller_read_bundle(ipc_front_controller,
							ipc_connection,
							packet, packet_size,
							offset);
    }else if(packet[offset] == '/'){
      read_count = ags_ipc_front_controller_read_message(ipc_front_controller,
							 ipc_connection,
							 packet, packet_size,
							 offset,
							 0, 0, TRUE);
    }

    if(read_count > 0){
      offset += ((gsize) 4 * ceil((double) read_count / 4.0));
    }else{
      offset += 1;
      
      g_warning("malformed data");
    }
  }

  return(NULL);
}

/**
 * ags_ipc_front_controller_write_response:
 * @ipc_front_controller: the #AgsIPCFrontController
 * @ipc_connection: the #AgsIPCConnection
 * @packet: the packet received
 * @packet_size: the packet size
 * 
 * Do request.
 * 
 * Returns: %NULL
 * 
 * Since: 9.5.1
 */
gpointer
ags_ipc_front_controller_do_request(AgsIPCFrontController *ipc_front_controller,
				    AgsIPCConnection *ipc_connection,
				    guchar *packet, gsize packet_size)
{
  gpointer ipc_response;
  
  g_return_val_if_fail(AGS_IS_IPC_FRONT_CONTROLLER(ipc_front_controller), NULL);
  
  g_object_ref((GObject *) ipc_front_controller);
  g_object_ref((GObject *) ipc_connection);
  g_signal_emit(G_OBJECT(ipc_front_controller),
		ipc_front_controller_signals[DO_REQUEST], 0,
		ipc_connection,
		packet, (gint64) packet_size,
		&ipc_response);
  g_object_unref((GObject *) ipc_connection);
  g_object_unref((GObject *) ipc_front_controller);

  return(ipc_response);
}

/**
 * ags_ipc_front_controller_new:
 * 
 * Instantiate new #AgsIPCFrontController
 * 
 * Returns: the #AgsIPCFrontController
 * 
 * Since: 9.5.1
 */
AgsIPCFrontController*
ags_ipc_front_controller_new()
{
  AgsIPCFrontController *ipc_front_controller;

  ipc_front_controller = (AgsIPCFrontController *) g_object_new(AGS_TYPE_IPC_FRONT_CONTROLLER,
								NULL);

  return(ipc_front_controller);
}
