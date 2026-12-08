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

#include <ags/thread/ags_ipc_message.h>

#include <ags/i18n.h>

static void ags_ipc_message_class_init(AgsIPCMessageClass *ipc_message);
static void ags_ipc_message_init(AgsIPCMessage *ipc_message);
static void ags_ipc_message_set_property(GObject *gobject,
					 guint prop_id,
					 const GValue *value,
					 GParamSpec *param_spec);
static void ags_ipc_message_get_property(GObject *gobject,
					 guint prop_id,
					 GValue *value,
					 GParamSpec *param_spec);
static void ags_ipc_message_dispose(GObject *gobject);
static void ags_ipc_message_finalize(GObject *gobject);

/**
 * SECTION:ags_ipc_message
 * @short_description: the IPC server side message
 * @title: AgsIPCMessage
 * @section_id:
 * @include: ags/thread/ags_ipc_message.h
 *
 * #AgsIPCMessage your IPC server side message.
 */

enum{
  PROP_0,
  PROP_IPC_CONNECTION,
  PROP_TV_SEC,
  PROP_TV_FRACTION,
  PROP_IMMEDIATELY,
  PROP_MESSAGE_SIZE,
  PROP_MESSAGE,
};

static gpointer ags_ipc_message_parent_class = NULL;

GType
ags_ipc_message_get_type(void)
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_message = 0;

    static const GTypeInfo ags_ipc_message_info = {
      sizeof (AgsIPCMessageClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_message_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCMessage),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_message_init,
    };

    ags_type_ipc_message = g_type_register_static(G_TYPE_OBJECT,
						  "AgsIPCMessage", &ags_ipc_message_info,
						  0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_message);
  }

  return(g_define_type_id__static);
}

void
ags_ipc_message_class_init(AgsIPCMessageClass *ipc_message)
{
  GObjectClass *gobject;

  GParamSpec *param_spec;
  
  ags_ipc_message_parent_class = g_type_class_peek_parent(ipc_message);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_message;

  gobject->set_property = ags_ipc_message_set_property;
  gobject->get_property = ags_ipc_message_get_property;
  
  gobject->dispose = ags_ipc_message_dispose;
  gobject->finalize = ags_ipc_message_finalize;

  /* properties */
  /**
   * AgsIPCMessage:ipc-connection:
   *
   * The assigned #AgsIPCConnection.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_object("ipc-connection",
				   i18n_pspec("assigned IPC connection"),
				   i18n_pspec("The IPC connection it is assigned with"),
				   AGS_TYPE_IPC_CONNECTION,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_IPC_CONNECTION,
				  param_spec);

  /**
   * AgsIPCMessage:tv-sec:
   *
   * The time value in seconds.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_int("tv-sec",
				i18n_pspec("time value seconds"),
				i18n_pspec("The time value in seconds"),
				0,
				G_MAXINT32,
				0,
				G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_TV_SEC,
				  param_spec);

  /**
   * AgsIPCMessage:tv-fraction:
   *
   * The time value's fraction.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_int("tv-fraction",
				i18n_pspec("time value fraction"),
				i18n_pspec("The fraction of time value"),
				0,
				G_MAXINT32,
				0,
				G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_TV_FRACTION,
				  param_spec);

  /**
   * AgsIPCMessage:immediately:
   *
   * The immediately switch.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_boolean("immediately",
				    i18n_pspec("immediately"),
				    i18n_pspec("The immediately switch"),
				    FALSE,
				    G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_IMMEDIATELY,
				  param_spec);

  /**
   * AgsIPCMessage:message-size:
   *
   * The size of message in bytes.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_uint("message-size",
				 i18n_pspec("message size"),
				 i18n_pspec("The size of message"),
				 0,
				 G_MAXUINT,
				 0,
				 G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_MESSAGE_SIZE,
				  param_spec);

  /**
   * AgsIPCMessage:message:
   *
   * The message data.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_pointer("message",
				    i18n_pspec("message"),
				    i18n_pspec("The IPv6 address of the server"),
				    G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_MESSAGE,
				  param_spec);
}

void
ags_ipc_message_init(AgsIPCMessage *ipc_message)
{
  ipc_message->flags = 0;
  ipc_message->connectable_flags = 0;

  /* ipc message mutex */
  g_rec_mutex_init(&(ipc_message->obj_mutex));

  ipc_message->ipc_connection = NULL;
  
  ipc_message->tv_sec = 0;
  ipc_message->tv_fraction = 0;
  ipc_message->immediately = FALSE;

  ipc_message->message_size = 0;
  ipc_message->message = NULL; 
}

void
ags_ipc_message_set_property(GObject *gobject,
			     guint prop_id,
			     const GValue *value,
			     GParamSpec *param_spec)
{
  AgsIPCMessage *ipc_message;

  GRecMutex *ipc_message_mutex;

  ipc_message = AGS_IPC_MESSAGE(gobject);

  /* get ipc message mutex */
  ipc_message_mutex = AGS_IPC_MESSAGE_GET_OBJ_MUTEX(ipc_message);
  
  switch(prop_id){
  case PROP_IPC_CONNECTION:
    {
      GObject *ipc_connection;

      ipc_connection = g_value_get_object(value);

      g_rec_mutex_lock(ipc_message_mutex);

      if(ipc_message->ipc_connection == ipc_connection){
	g_rec_mutex_unlock(ipc_message_mutex);

	return;
      }

      if(ipc_message->ipc_connection != NULL){
	g_object_unref(ipc_message->ipc_connection);
      }
      
      if(ipc_connection != NULL){
	g_object_ref(ipc_connection);
      }
      
      ipc_message->ipc_connection = (AgsIPCConnection *) ipc_connection;

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  case PROP_TV_SEC:
    {
      gint32 tv_sec;

      tv_sec = (gint32) g_value_get_int(value);

      g_rec_mutex_lock(ipc_message_mutex);
      
      ipc_message->tv_sec = tv_sec;

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  case PROP_TV_FRACTION:
    {
      gint32 tv_fraction;

      tv_fraction = (gint32) g_value_get_int(value);

      g_rec_mutex_lock(ipc_message_mutex);
      
      ipc_message->tv_fraction = tv_fraction;

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  case PROP_IMMEDIATELY:
    {
      gboolean immediately;

      immediately = g_value_get_boolean(value);

      g_rec_mutex_lock(ipc_message_mutex);
      
      ipc_message->immediately = immediately;

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  case PROP_MESSAGE_SIZE:
    {
      guint message_size;

      message_size = g_value_get_uint(value);

      g_rec_mutex_lock(ipc_message_mutex);
      
      ipc_message->message_size = message_size;

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  case PROP_MESSAGE:
    {
      guchar *message;

      message = g_value_get_pointer(value);

      g_rec_mutex_lock(ipc_message_mutex);
      
      ipc_message->message = message;

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_message_get_property(GObject *gobject,
			     guint prop_id,
			     GValue *value,
			     GParamSpec *param_spec)
{
  AgsIPCMessage *ipc_message;

  GRecMutex *ipc_message_mutex;

  ipc_message = AGS_IPC_MESSAGE(gobject);

  /* get ipc message mutex */
  ipc_message_mutex = AGS_IPC_MESSAGE_GET_OBJ_MUTEX(ipc_message);
  
  switch(prop_id){
  case PROP_IPC_CONNECTION:
    {
      g_rec_mutex_lock(ipc_message_mutex);

      g_value_set_object(value, ipc_message->ipc_connection);

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  case PROP_TV_SEC:
    {
      g_rec_mutex_lock(ipc_message_mutex);
      
      g_value_set_int(value,
		      (gint) ipc_message->tv_sec);

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;    
  case PROP_TV_FRACTION:
    {
      g_rec_mutex_lock(ipc_message_mutex);
      
      g_value_set_int(value,
		      (gint) ipc_message->tv_fraction);

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;
  case PROP_IMMEDIATELY:
    {
      g_rec_mutex_lock(ipc_message_mutex);
      
      g_value_set_boolean(value,
			  ipc_message->immediately);

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;    
  case PROP_MESSAGE_SIZE:
    {
      g_rec_mutex_lock(ipc_message_mutex);
      
      g_value_set_uint(value,
		       ipc_message->message_size);

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;    
  case PROP_MESSAGE:
    {
      g_rec_mutex_lock(ipc_message_mutex);
      
      g_value_set_pointer(value,
			  ipc_message->message);

      g_rec_mutex_unlock(ipc_message_mutex);
    }
    break;    
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_message_dispose(GObject *gobject)
{
  AgsIPCMessage *ipc_message;
    
  ipc_message = (AgsIPCMessage *) gobject;
  
  if(ipc_message->ipc_connection != NULL){
    g_object_unref(ipc_message->ipc_connection);

    ipc_message->ipc_connection = NULL;
  }

  /* call parent */
  G_OBJECT_CLASS(ags_ipc_message_parent_class)->dispose(gobject);
}

void
ags_ipc_message_finalize(GObject *gobject)
{
  AgsIPCMessage *ipc_message;
    
  ipc_message = (AgsIPCMessage *) gobject;

  if(ipc_message->ipc_connection != NULL){
    g_object_unref(ipc_message->ipc_connection);
  }
  
  if(ipc_message->message != NULL){
    free(ipc_message->message);
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_message_parent_class)->finalize(gobject);
}

/**
 * ags_ipc_front_controller_message_sort_func:
 * @a: the #AgsIPCFrontControllerMessage-struct
 * @b: the other #AgsIPCFrontControllerMessage-struct
 * 
 * Compare @a and @b in view of timing.
 *
 * Returns: -1 if @a happens before @b, 0 if at the very same time or 1 if after
 * 
 * Since: 9.5.1
 */
gint
ags_ipc_message_sort_func(gconstpointer a,
			  gconstpointer b)
{
  AgsIPCMessage *message_a, *message_b;

  if(a == NULL || b == NULL){
    return(0);
  }

  message_a = a;
  message_b = b;

  if(message_a->immediately &&
     message_b->immediately){
    return(0);
  }

  if(message_a->immediately){
    return(-1);
  }
  
  if(message_b->immediately){
    return(1);
  }

  if(message_a->tv_sec < message_b->tv_sec ||
     (message_a->tv_sec == message_b->tv_sec &&
      message_a->tv_fraction < message_b->tv_fraction)){
    return(-1);
  }
  
  if(message_a->tv_sec > message_b->tv_sec ||
     (message_a->tv_sec == message_b->tv_sec &&
      message_a->tv_fraction > message_b->tv_fraction)){
    return(1);
  }

  return(0);
}

/**
 * ags_ipc_message_new:
 * 
 * Creates a new instance of #AgsIPCMessage
 *
 * Returns: the new #AgsIPCMessage
 * 
 * Since: 9.5.1
 */
AgsIPCMessage*
ags_ipc_message_new()
{
  AgsIPCMessage *ipc_message;
   
  ipc_message = (AgsIPCMessage *) g_object_new(AGS_TYPE_IPC_MESSAGE,
					       NULL);
  
  return(ipc_message);
}
