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

#include <ags/thread/ags_ipc_response.h>

#include <ags/thread/ags_ipc_message.h>

#include <stdlib.h>

#include <ags/i18n.h>

static void ags_ipc_response_class_init(AgsIPCResponseClass *ipc_response);
static void ags_ipc_response_init(AgsIPCResponse *ipc_response);
static void ags_ipc_response_set_property(GObject *gobject,
					  guint prop_id,
					  const GValue *value,
					  GParamSpec *param_spec);
static void ags_ipc_response_get_property(GObject *gobject,
					  guint prop_id,
					  GValue *value,
					  GParamSpec *param_spec);
static void ags_ipc_response_dispose(GObject *gobject);
static void ags_ipc_response_finalize(GObject *gobject);

/**
 * SECTION:ags_ipc_response
 * @short_description: the IPC server side response
 * @title: AgsIPCResponse
 * @section_id:
 * @include: ags/thread/ags_ipc_response.h
 *
 * #AgsIPCResponse your IPC server side response.
 */

enum{
  PROP_0,
  PROP_PACKET,
  PROP_PACKET_SIZE,
  PROP_ERROR_MESSAGE,
  PROP_IPC_MESSAGE,
};

static gpointer ags_ipc_response_parent_class = NULL;

GType
ags_ipc_response_get_type(void)
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_response = 0;

    static const GTypeInfo ags_ipc_response_info = {
      sizeof (AgsIPCResponseClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_response_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCResponse),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_response_init,
    };

    ags_type_ipc_response = g_type_register_static(G_TYPE_OBJECT,
						   "AgsIPCResponse", &ags_ipc_response_info,
						   0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_response);
  }

  return(g_define_type_id__static);
}

void
ags_ipc_response_class_init(AgsIPCResponseClass *ipc_response)
{
  GObjectClass *gobject;

  GParamSpec *param_spec;
  
  ags_ipc_response_parent_class = g_type_class_peek_parent(ipc_response);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_response;

  gobject->set_property = ags_ipc_response_set_property;
  gobject->get_property = ags_ipc_response_get_property;
  
  gobject->dispose = ags_ipc_response_dispose;
  gobject->finalize = ags_ipc_response_finalize;

  /* properties */
  /**
   * AgsIPCResponse:packet:
   *
   * The response packet.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_pointer("packet",
				    i18n_pspec("response packet"),
				    i18n_pspec("The response packet"),
				    G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_PACKET,
				  param_spec);
  
  /**
   * AgsIPCResponse:packet-size:
   *
   * The response packet's size.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_uint("packet-size",
				 i18n_pspec("response packet size"),
				 i18n_pspec("The response packet size"),
				 0,
				 G_MAXUINT,
				 0,
				 G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_PACKET_SIZE,
				  param_spec);

  /**
   * AgsIPCResponse:error-message:
   *
   * The error message.
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_string("error-message",
				   i18n_pspec("error message"),
				   i18n_pspec("The error message"),
				   NULL,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_ERROR_MESSAGE,
				  param_spec);

  /**
   * AgsIPCResponse:ipc-message:
   *
   * The assigned #AgsIPCMessage
   * 
   * Since: 9.5.1
   */
  param_spec = g_param_spec_object("ipc-message",
				   i18n("assigned IPC message"),
				   i18n("The assigned IPC message"),
				   AGS_TYPE_IPC_MESSAGE,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_IPC_MESSAGE,
				  param_spec);
}

void
ags_ipc_response_init(AgsIPCResponse *ipc_response)
{
  ipc_response->flags = 0;
  
  /* ipc response mutex */
  g_rec_mutex_init(&(ipc_response->obj_mutex));

  ipc_response->packet = NULL;
  ipc_response->packet_size = 0;

  ipc_response->error_message = NULL;

  ipc_response->ipc_message = NULL;

  ipc_response->creation_time = NULL;
}

void
ags_ipc_response_set_property(GObject *gobject,
			      guint prop_id,
			      const GValue *value,
			      GParamSpec *param_spec)
{
  AgsIPCResponse *ipc_response;

  GRecMutex *ipc_response_mutex;

  ipc_response = AGS_IPC_RESPONSE(gobject);

  /* get ipc response mutex */
  ipc_response_mutex = AGS_IPC_RESPONSE_GET_OBJ_MUTEX(ipc_response);
  
  switch(prop_id){
  case PROP_PACKET:
    {
      gpointer packet;

      packet = g_value_get_pointer(value);

      g_rec_mutex_lock(ipc_response_mutex);

      if(ipc_response->packet == packet){
	g_rec_mutex_unlock(ipc_response_mutex);

	return;
      }
      
      ipc_response->packet = packet;

      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  case PROP_PACKET_SIZE:
    {
      guint packet_size;

      packet_size = g_value_get_uint(value);

      g_rec_mutex_lock(ipc_response_mutex);

      ipc_response->packet_size = packet_size;

      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  case PROP_ERROR_MESSAGE:
    {
      gchar *error_message;

      error_message = g_value_get_string(value);

      g_rec_mutex_lock(ipc_response_mutex);

      if(ipc_response->error_message == error_message){
	g_rec_mutex_unlock(ipc_response_mutex);

	return;
      }

      g_free(ipc_response->error_message);
      
      ipc_response->error_message = g_strdup(error_message);

      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  case PROP_IPC_MESSAGE:
    {
      AgsIPCMessage *ipc_message;

      ipc_message = (AgsIPCMessage *) g_value_get_object(value);

      g_rec_mutex_lock(ipc_response_mutex);

      if(ipc_response->ipc_message == (GObject *) ipc_message){
	g_rec_mutex_unlock(ipc_response_mutex);

	return;
      }

      if(ipc_response->ipc_message != NULL){
	g_object_unref(G_OBJECT(ipc_response->ipc_message));
      }

      if(ipc_message != NULL){
	g_object_ref(G_OBJECT(ipc_message));
      }
      
      ipc_response->ipc_message = (GObject *) ipc_message;

      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_response_get_property(GObject *gobject,
			      guint prop_id,
			      GValue *value,
			      GParamSpec *param_spec)
{
  AgsIPCResponse *ipc_response;

  GRecMutex *ipc_response_mutex;

  ipc_response = AGS_IPC_RESPONSE(gobject);

  /* get ipc response mutex */
  ipc_response_mutex = AGS_IPC_RESPONSE_GET_OBJ_MUTEX(ipc_response);
  
  switch(prop_id){
  case PROP_PACKET:
    {
      g_rec_mutex_lock(ipc_response_mutex);

      g_value_set_pointer(value, ipc_response->packet);

      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  case PROP_PACKET_SIZE:
    {
      g_rec_mutex_lock(ipc_response_mutex);
      
      g_value_set_uint(value,
		       ipc_response->packet_size);
      
      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  case PROP_ERROR_MESSAGE:
    {
      g_rec_mutex_lock(ipc_response_mutex);

      g_value_set_pointer(value, ipc_response->error_message);

      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  case PROP_IPC_MESSAGE:
    {
      g_rec_mutex_lock(ipc_response_mutex);

      g_value_set_object(value, ipc_response->ipc_message);

      g_rec_mutex_unlock(ipc_response_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_response_dispose(GObject *gobject)
{
  AgsIPCResponse *ipc_response;
    
  ipc_response = (AgsIPCResponse *) gobject;

  if(ipc_response->ipc_message != NULL){
    g_object_unref(ipc_response->ipc_message);

    ipc_response->ipc_message = NULL;
  }

  /* call parent */
  G_OBJECT_CLASS(ags_ipc_response_parent_class)->dispose(gobject);
}

void
ags_ipc_response_finalize(GObject *gobject)
{
  AgsIPCResponse *ipc_response;
    
  ipc_response = (AgsIPCResponse *) gobject;
  
  if(ipc_response->packet != NULL){
    free(ipc_response->packet);
  }

  g_free(ipc_response->error_message);

  if(ipc_response->ipc_message != NULL){
    g_object_unref(ipc_response->ipc_message);
  }

  /* call parent */
  G_OBJECT_CLASS(ags_ipc_response_parent_class)->finalize(gobject);
}

/**
 * ags_ipc_response_test_flags:
 * @ipc_response: the #AgsIPCResponse
 * @flags: the flags
 *
 * Test @flags to be set on @ipc_response.
 * 
 * Returns: %TRUE if flags are set, else %FALSE
 *
 * Since: 9.5.1
 */
gboolean
ags_ipc_response_test_flags(AgsIPCResponse *ipc_response, AgsIPCResponseFlags flags)
{
  gboolean retval;  
  
  GRecMutex *ipc_response_mutex;

  if(!AGS_IS_IPC_RESPONSE(ipc_response)){
    return(FALSE);
  }

  /* get ipc_response mutex */
  ipc_response_mutex = AGS_IPC_RESPONSE_GET_OBJ_MUTEX(ipc_response);

  /* test */
  g_rec_mutex_lock(ipc_response_mutex);

  retval = (flags & (ipc_response->flags)) ? TRUE: FALSE;
  
  g_rec_mutex_unlock(ipc_response_mutex);

  return(retval);
}

/**
 * ags_ipc_response_set_flags:
 * @ipc_response: the #AgsIPCResponse
 * @flags: the flags
 *
 * Set flags.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_response_set_flags(AgsIPCResponse *ipc_response, AgsIPCResponseFlags flags)
{
  GRecMutex *ipc_response_mutex;

  if(!AGS_IS_IPC_RESPONSE(ipc_response)){
    return;
  }

  /* get ipc_response mutex */
  ipc_response_mutex = AGS_IPC_RESPONSE_GET_OBJ_MUTEX(ipc_response);

  /* set flags */
  g_rec_mutex_lock(ipc_response_mutex);

  ipc_response->flags |= flags;

  g_rec_mutex_unlock(ipc_response_mutex);
}

/**
 * ags_ipc_response_unset_flags:
 * @ipc_response: the #AgsIPCResponse
 * @flags: the flags
 *
 * Unset flags.
 * 
 * Since: 9.5.1
 */
void
ags_ipc_response_unset_flags(AgsIPCResponse *ipc_response, AgsIPCResponseFlags flags)
{
  GRecMutex *ipc_response_mutex;

  if(!AGS_IS_IPC_RESPONSE(ipc_response)){
    return;
  }

  /* get ipc_response mutex */
  ipc_response_mutex = AGS_IPC_RESPONSE_GET_OBJ_MUTEX(ipc_response);

  /* set flags */
  g_rec_mutex_lock(ipc_response_mutex);

  ipc_response->flags &= (~flags);

  g_rec_mutex_unlock(ipc_response_mutex);
}

/**
 * ags_ipc_response_new:
 * 
 * Creates a new instance of #AgsIPCResponse
 *
 * Returns: the new #AgsIPCResponse
 * 
 * Since: 9.5.1
 */
AgsIPCResponse*
ags_ipc_response_new()
{
  AgsIPCResponse *ipc_response;
   
  ipc_response = (AgsIPCResponse *) g_object_new(AGS_TYPE_IPC_RESPONSE,
						 NULL);
  
  return(ipc_response);
}
