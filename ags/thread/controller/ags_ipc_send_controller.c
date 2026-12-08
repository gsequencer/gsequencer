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

#include <ags/thread/controller/ags_ipc_send_controller.h>

#include <ags/object/ags_marshal.h>

#include <ags/i18n.h>

#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include <sys/types.h>
#include <regex.h>

static void ags_ipc_send_controller_class_init(AgsIPCSendControllerClass *ipc_send_controller);
static void ags_ipc_send_controller_init(AgsIPCSendController *ipc_send_controller);
static void ags_ipc_send_controller_set_property(GObject *gobject,
						 guint prop_id,
						 const GValue *value,
						 GParamSpec *param_spec);
static void ags_ipc_send_controller_get_property(GObject *gobject,
						 guint prop_id,
						 GValue *value,
						 GParamSpec *param_spec);
static void ags_ipc_send_controller_dispose(GObject *gobject);
static void ags_ipc_send_controller_finalize(GObject *gobject);

static gpointer ags_ipc_send_controller_real_send_data(AgsIPCSendController *ipc_send_controller,
						       AgsIPCConnection *ipc_connection,
						       guchar *message, guint message_size);

/**
 * SECTION:ags_ipc_send_controller
 * @short_description: IPC send controller
 * @title: AgsIPCSendController
 * @section_id:
 * @include: ags/audio/ipc/controller/ags_ipc_send_controller.h
 *
 * The #AgsIPCSendController implements the IPC send controller.
 */

enum{
  PROP_0,
};

enum{
  SEND_DATA,
  LAST_SIGNAL,
};

static gpointer ags_ipc_send_controller_parent_class = NULL;
static guint ipc_send_controller_signals[LAST_SIGNAL];

static GMutex regex_mutex;

GType
ags_ipc_send_controller_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_send_controller = 0;

    static const GTypeInfo ags_ipc_send_controller_info = {
      sizeof (AgsIPCSendControllerClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_send_controller_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCSendController),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_send_controller_init,
    };
    
    ags_type_ipc_send_controller = g_type_register_static(AGS_TYPE_IPC_CONTROLLER,
							  "AgsIPCSendController",
							  &ags_ipc_send_controller_info,
							  0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_send_controller);
  }

  return(g_define_type_id__static);
}

void
ags_ipc_send_controller_class_init(AgsIPCSendControllerClass *ipc_send_controller)
{
  GObjectClass *gobject;
  GParamSpec *param_spec;
  
  ags_ipc_send_controller_parent_class = g_type_class_peek_parent(ipc_send_controller);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_send_controller;

  gobject->set_property = ags_ipc_send_controller_set_property;
  gobject->get_property = ags_ipc_send_controller_get_property;

  gobject->dispose = ags_ipc_send_controller_dispose;
  gobject->finalize = ags_ipc_send_controller_finalize;

  /* properties */

  /* AgsIPCSendControllerClass */
  ipc_send_controller->send_data = ags_ipc_send_controller_real_send_data;

  /* signals */
  /**
   * AgsIPCSendController::send-data:
   * @ipc_send_controller: the #AgsIPCSendController
   * @ipc_connection: the #AgsIPCConnection
   * @message: the message received
   * @message_size: the message size
   *
   * The ::send-data signal is emited during get data of send controller.
   *
   * Returns: the #AgsIPCResponse
   * 
   * Since: 9.5.1
   */
  ipc_send_controller_signals[SEND_DATA] =
    g_signal_new("send-data",
		 G_TYPE_FROM_CLASS(ipc_send_controller),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsIPCSendControllerClass, send_data),
		 NULL, NULL,
		 ags_cclosure_marshal_POINTER__OBJECT_POINTER_UINT,
		 G_TYPE_POINTER, 3,
		 G_TYPE_OBJECT,
		 G_TYPE_POINTER,
		 G_TYPE_UINT);
}

void
ags_ipc_send_controller_init(AgsIPCSendController *ipc_send_controller)
{
  g_object_set(ipc_send_controller,
	       "context-path", "/send",
	       NULL);
}

void
ags_ipc_send_controller_set_property(GObject *gobject,
				     guint prop_id,
				     const GValue *value,
				     GParamSpec *param_spec)
{
  AgsIPCSendController *ipc_send_controller;

  GRecMutex *ipc_controller_mutex;

  ipc_send_controller = AGS_IPC_SEND_CONTROLLER(gobject);

  /* get ipc controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_send_controller);
  
  switch(prop_id){
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_send_controller_get_property(GObject *gobject,
				     guint prop_id,
				     GValue *value,
				     GParamSpec *param_spec)
{
  AgsIPCSendController *ipc_send_controller;

  GRecMutex *ipc_controller_mutex;

  ipc_send_controller = AGS_IPC_SEND_CONTROLLER(gobject);

  /* get ipc controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_send_controller);
  
  switch(prop_id){
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_send_controller_dispose(GObject *gobject)
{
  AgsIPCSendController *ipc_send_controller;

  ipc_send_controller = AGS_IPC_SEND_CONTROLLER(gobject);
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_send_controller_parent_class)->dispose(gobject);
}

void
ags_ipc_send_controller_finalize(GObject *gobject)
{
  AgsIPCSendController *ipc_send_controller;

  ipc_send_controller = AGS_IPC_SEND_CONTROLLER(gobject);
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_send_controller_parent_class)->finalize(gobject);
}

gpointer
ags_ipc_send_controller_real_send_data(AgsIPCSendController *ipc_send_controller,
				       AgsIPCConnection *ipc_connection,
				       guchar *message, guint message_size)
{
  AgsIPCResponse *ipc_response;
  
  GList *start_response;
  
  start_response = NULL;
  
  //TODO:JK: implement me
  
  return(start_response);
}

/**
 * ags_ipc_send_controller_send_data:
 * @ipc_send_controller: the #AgsIPCSendController
 * @ipc_connection: the #AgsIPCConnection
 * @message: the message received
 * @message_size: the message size
 * 
 * Send data.
 * 
 * Returns: the #GList-struct containing #AgsIPCResponse
 * 
 * Since: 9.5.1
 */
gpointer
ags_ipc_send_controller_send_data(AgsIPCSendController *ipc_send_controller,
				  AgsIPCConnection *ipc_connection,
				  guchar *message, guint message_size)
{
  gpointer ipc_response;
  
  g_return_val_if_fail(AGS_IS_IPC_SEND_CONTROLLER(ipc_send_controller), NULL);
  
  g_object_ref((GObject *) ipc_send_controller);
  g_signal_emit(G_OBJECT(ipc_send_controller),
		ipc_send_controller_signals[SEND_DATA], 0,
		ipc_connection,
		message, message_size,
		&ipc_response);
  g_object_unref((GObject *) ipc_send_controller);

  return(ipc_response);
}

/**
 * ags_ipc_send_controller_new:
 * 
 * Instantiate new #AgsIPCSendController
 * 
 * Returns: the #AgsIPCSendController
 * 
 * Since: 9.5.1
 */
AgsIPCSendController*
ags_ipc_send_controller_new()
{
  AgsIPCSendController *ipc_send_controller;

  ipc_send_controller = (AgsIPCSendController *) g_object_new(AGS_TYPE_IPC_SEND_CONTROLLER,
							      NULL);

  return(ipc_send_controller);
}
