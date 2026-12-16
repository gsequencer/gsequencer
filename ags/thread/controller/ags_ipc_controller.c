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

#include <ags/thread/controller/ags_ipc_controller.h>

#include <ags/thread/ags_ipc_server.h>

#include <ags/i18n.h>

#include <stdlib.h>

static void ags_ipc_controller_class_init(AgsIPCControllerClass *ipc_controller);
static void ags_ipc_controller_init(AgsIPCController *ipc_controller);
static void ags_ipc_controller_set_property(GObject *gobject,
					    guint prop_id,
					    const GValue *value,
					    GParamSpec *param_spec);
static void ags_ipc_controller_get_property(GObject *gobject,
					    guint prop_id,
					    GValue *value,
					    GParamSpec *param_spec);
static void ags_ipc_controller_dispose(GObject *gobject);
static void ags_ipc_controller_finalize(GObject *gobject);

/**
 * SECTION:ags_ipc_controller
 * @short_description: base IPC controller
 * @title: AgsIPCController
 * @section_id:
 * @include: ags/audio/ipc/controller/ags_ipc_controller.h
 *
 * The #AgsIPCController is a base object to implement IPC controllers.
 */

enum{
  PROP_0,
  PROP_IPC_SERVER,
  PROP_CONTEXT_PATH,
};

static gpointer ags_ipc_controller_parent_class = NULL;

GType
ags_ipc_controller_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_ipc_controller = 0;

    static const GTypeInfo ags_ipc_controller_info = {
      sizeof (AgsIPCControllerClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_ipc_controller_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsIPCController),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_ipc_controller_init,
    };
    
    ags_type_ipc_controller = g_type_register_static(G_TYPE_OBJECT,
						     "AgsIPCController",
						     &ags_ipc_controller_info,
						     0);

    g_once_init_leave(&g_define_type_id__static, ags_type_ipc_controller);
  }

  return(g_define_type_id__static);
}

void
ags_ipc_controller_class_init(AgsIPCControllerClass *ipc_controller)
{
  GObjectClass *gobject;

  GParamSpec *param_spec;
  
  ags_ipc_controller_parent_class = g_type_class_peek_parent(ipc_controller);

  /* GObjectClass */
  gobject = (GObjectClass *) ipc_controller;

  gobject->set_property = ags_ipc_controller_set_property;
  gobject->get_property = ags_ipc_controller_get_property;

  gobject->dispose = ags_ipc_controller_dispose;
  gobject->finalize = ags_ipc_controller_finalize;

  /* properties */
  /**
   * AgsIPCController:ipc-server:
   *
   * The assigned #AgsIPCServer
   * 
   * Since: 9.6.0
   */
  param_spec = g_param_spec_object("ipc-server",
				   i18n("assigned ipc server"),
				   i18n("The assigned ipc server"),
				   AGS_TYPE_IPC_SERVER,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_IPC_SERVER,
				  param_spec);

  /**
   * AgsIPCController:context-path:
   *
   * The context path provided.
   * 
   * Since: 9.6.0
   */
  param_spec = g_param_spec_string("context-path",
				   i18n_pspec("context path to provide"),
				   i18n_pspec("The context path provided by this controller"),
				   NULL,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_CONTEXT_PATH,
				  param_spec);
}

void
ags_ipc_controller_init(AgsIPCController *ipc_controller)
{
  /* ipc controller mutex */
  g_rec_mutex_init(&(ipc_controller->obj_mutex));

  ipc_controller->ipc_server = NULL;

  ipc_controller->context_path = NULL;
}

void
ags_ipc_controller_set_property(GObject *gobject,
				guint prop_id,
				const GValue *value,
				GParamSpec *param_spec)
{
  AgsIPCController *ipc_controller;

  GRecMutex *ipc_controller_mutex;

  ipc_controller = AGS_IPC_CONTROLLER(gobject);

  /* get ipc controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_controller);
  
  switch(prop_id){
  case PROP_IPC_SERVER:
    {
      AgsIPCServer *ipc_server;

      ipc_server = (AgsIPCServer *) g_value_get_object(value);

      g_rec_mutex_lock(ipc_controller_mutex);

      if(ipc_controller->ipc_server == (GObject *) ipc_server){
	g_rec_mutex_unlock(ipc_controller_mutex);

	return;
      }

      if(ipc_controller->ipc_server != NULL){
	g_object_unref(G_OBJECT(ipc_controller->ipc_server));
      }

      if(ipc_server != NULL){
	g_object_ref(G_OBJECT(ipc_server));
      }
      
      ipc_controller->ipc_server = (GObject *) ipc_server;

      g_rec_mutex_unlock(ipc_controller_mutex);
    }
    break;
  case PROP_CONTEXT_PATH:
    {
      char *context_path;

      context_path = (char *) g_value_get_string(value);

      g_rec_mutex_lock(ipc_controller_mutex);
      
      if(ipc_controller->context_path == context_path){
	g_rec_mutex_unlock(ipc_controller_mutex);

	return;
      }

      g_free(ipc_controller->context_path);
      
      ipc_controller->context_path = g_strdup(context_path);

      g_rec_mutex_unlock(ipc_controller_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_controller_get_property(GObject *gobject,
				guint prop_id,
				GValue *value,
				GParamSpec *param_spec)
{
  AgsIPCController *ipc_controller;

  GRecMutex *ipc_controller_mutex;

  ipc_controller = AGS_IPC_CONTROLLER(gobject);

  /* get ipc controller mutex */
  ipc_controller_mutex = AGS_IPC_CONTROLLER_GET_OBJ_MUTEX(ipc_controller);
  
  switch(prop_id){
  case PROP_IPC_SERVER:
    {
      g_rec_mutex_lock(ipc_controller_mutex);

      g_value_set_object(value, ipc_controller->ipc_server);

      g_rec_mutex_unlock(ipc_controller_mutex);
    }
    break;
  case PROP_CONTEXT_PATH:
    {
      g_rec_mutex_lock(ipc_controller_mutex);
      
      g_value_set_string(value, ipc_controller->context_path);

      g_rec_mutex_unlock(ipc_controller_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_ipc_controller_dispose(GObject *gobject)
{
  AgsIPCController *ipc_controller;

  ipc_controller = AGS_IPC_CONTROLLER(gobject);

  if(ipc_controller->ipc_server != NULL){
    g_object_unref(ipc_controller->ipc_server);

    ipc_controller->ipc_server = NULL;
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_controller_parent_class)->dispose(gobject);
}

void
ags_ipc_controller_finalize(GObject *gobject)
{
  AgsIPCController *ipc_controller;

  ipc_controller = AGS_IPC_CONTROLLER(gobject);

  if(ipc_controller->ipc_server != NULL){
    g_object_unref(ipc_controller->ipc_server);
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_ipc_controller_parent_class)->finalize(gobject);
}

/**
 * ags_ipc_controller_new:
 * 
 * Instantiate new #AgsIPCController
 * 
 * Returns: the #AgsIPCController
 * 
 * Since: 9.6.0
 */
AgsIPCController*
ags_ipc_controller_new()
{
  AgsIPCController *ipc_controller;

  ipc_controller = (AgsIPCController *) g_object_new(AGS_TYPE_IPC_CONTROLLER,
						     NULL);

  return(ipc_controller);
}
