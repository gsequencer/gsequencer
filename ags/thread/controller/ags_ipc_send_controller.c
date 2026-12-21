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

#include <ags/log/ags_logger.h>

#include <ags/lib/ags_regex_util.h>

#include <ags/object/ags_marshal.h>

#include <ags/thread/ags_message_delivery.h>
#include <ags/thread/ags_message_queue.h>
#include <ags/thread/ags_message_envelope.h>

#include <libxml/tree.h>

#include <libxml/parser.h>
#include <libxml/xlink.h>
#include <libxml/xpath.h>

#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include <sys/types.h>
#include <regex.h>

#include <ags/config.h>

#include <ags/i18n.h>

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

#if !defined(HAVE_STRNSTR)
static char* strnstr(char *haystack, char *needle, size_t length);
#endif
  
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

static GMutex regex_mutex = {0,};

static AgsLogger *logger = NULL;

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
   * Since: 9.6.0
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
  if(logger == NULL){
    logger = ags_logger_new(NULL,
			    AGS_LOGGER_GENERIC_SCOPE,
			    NULL,
			    AGS_TYPE_IPC_SEND_CONTROLLER);
  }
  
  g_object_set(ipc_send_controller,
	       "context-path", "/send-to-message-queue",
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

#if !defined(HAVE_STRNSTR)
char*
strnstr(char *haystack, char *needle, size_t length)
{
  int needle_length;
  int offset;
  int i, j;
  
  if(haystack == NULL){
    return(NULL);
  }

  if(needle == NULL){
    return(NULL);
  }

  if(length <= 0){
    return(NULL);
  }

  needle_length = strlen(needle);

  if(needle_length == 0){
    return(NULL);
  }

  offset = -1;
  
  for(i = 0, j = 0; haystack[i] != '\0' && i < length; i++){
    if(haystack[i] == needle[j]){
      if(j == 0){
	offset = i;
      }
      
      j++;
    }else{
      offset = -1;
      
      j == 0;
    }

    if(j == needle_length){
      break;
    }
  }

  if(offset < 0 ||
     j != needle_length){
    return(NULL);
  }

  return(haystack + offset);
}
#endif

gpointer
ags_ipc_send_controller_real_send_data(AgsIPCSendController *ipc_send_controller,
				       AgsIPCConnection *ipc_connection,
				       guchar *message, guint message_size)
{
  AgsIPCResponse *ipc_response;

  AgsMessageDelivery *message_delivery;
  
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;
  
  AgsRegexMatch match_arr[16];
		  
  GList *start_response;
  GList *start_message_queue, *message_queue;

  guchar *xml_start;

  gsize xml_length;
  gboolean success;

  GError *error;
		  
  static AgsRegexUtil *parameter_regex_util = NULL;
		
  static gboolean regex_compiled = FALSE;
		
  static const char *parameter_pattern = "[?&]([^=&#]+)=([^&#]*)";
		
  static const size_t max_matches = 16;

  start_response = NULL;

  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,		      
		  "AgsIPCSendController: send data and forward to message queue");
  
  g_mutex_lock(&regex_mutex);

  if(!regex_compiled){
    regex_compiled = TRUE;

    parameter_regex_util = ags_regex_util_alloc(NULL,
						"UTF-8",
						FALSE, FALSE);

    error = NULL;
    ags_regex_util_compile(parameter_regex_util,
			   parameter_pattern, AGS_REGEX_UTIL_POSIX_EXTENDED_SYNTAX,
			   &error);

    if(error != NULL){
      ags_logger_flog(logger,
		      AGS_LOGGER_GENERIC_SCOPE,
		      AGS_LOGGER_WARNING,		      
		      "AgsIPCSendController: failed to compile regex");

      g_error_free(error);
    }
  }

  g_mutex_unlock(&regex_mutex);
  
  xml_start = strnstr(message,
		      "<?xml version=\"1.0\" encoding=\"UTF-8\"?>",
		      message_size);

  if(xml_start == NULL){
    return(NULL);
  }
  
  xml_length = message_size - (xml_start - message);

  if(xml_length <= 0){
    return(NULL);
  }
  
  doc = xmlReadMemory(xml_start,
		      (int) xml_length,
		      NULL,
		      "UTF-8",
		      0);

  if(doc == NULL){
    return(NULL);
  }
  
  root_node = xmlDocGetRootElement(doc);

  if(root_node == NULL){
    return(NULL);
  }

  if(root_node->type != XML_ELEMENT_NODE ||
     (!xmlStrncmp(root_node->name, "ags-ipc-send", 13)) == FALSE){
    return(NULL);
  }

  message_delivery = ags_message_delivery_get_instance();

  message_queue = 
    start_message_queue = ags_message_delivery_find_sender_namespace(message_delivery,
								     "libags");
  
  message_list_node = root_node->children;

  while(message_list_node != NULL){
    if(message_list_node->type == XML_ELEMENT_NODE){
      if(!xmlStrncmp(message_list_node->name,
		     "ags-ipc-message-list",
		     20)){
	message_node = message_list_node->children;
	
	while(message_node != NULL){
	  if(message_node->type == XML_ELEMENT_NODE){
	    if(!xmlStrncmp(message_node->name,
			   "ags-ipc-message",
			   15)){
	      AgsMessageEnvelope *message;

	      xmlDoc *message_doc;
	      xmlNode *command_root_node;

	      xmlChar *action;
	      xmlChar *parameter;
	      xmlChar *iter, *tmp;
	      
	      gchar *str;
	      
	      gint start_offset;
	      gsize parameter_length;
	      
	      action = xmlGetProp(message_node,
				  BAD_CAST "action");

	      parameter = xmlGetProp(message_node,
				     BAD_CAST "parameter");

	      parameter_length = 0;
	      
	      if(parameter != NULL){
		parameter_length = strlen(parameter);
	      }
	      
	      if(message_queue == NULL || action == NULL){
		message_node = message_node->next;

		xmlFree(action);
		xmlFree(parameter);

		continue;
	      }
 
	      /* parameter */
	      error = NULL;
	      success = ags_regex_util_execute(parameter_regex_util,
					       parameter, max_matches,
					       match_arr,
					       0,
					       &error);
  
	      if(error != NULL){
		ags_logger_flog(logger,
				AGS_LOGGER_GENERIC_SCOPE,
				AGS_LOGGER_WARNING,		      
				"AgsIPCSendController: failed to execute regex");

		g_error_free(error);
	      }
		
	      /* specify message body */
	      message_doc = xmlNewDoc("1.0");

	      command_root_node = xmlNewNode(NULL,
					     "ags-command");
		
	      xmlDocSetRootElement(message_doc,
				   command_root_node);    

	      str = g_strdup_printf("AgsIPCSendController::%s",
				    action);
		
	      xmlNewProp(command_root_node,
			 "method",
			 str);
		
	      g_free(str);
		
	      /* add message */
	      message = ags_message_envelope_new((GObject *) ipc_send_controller,
						 NULL,
						 message_doc);

	      if(!xmlStrncmp(action, "open", 5)){
		gchar *filename;

		guint i;
		  
		/* set parameter */
		message->n_params = 1;

		message->parameter_name = (gchar **) malloc(2 * sizeof(gchar *));
		message->value = g_new0(GValue,
					1);

		/* filename */
		filename = NULL;

		if(parameter != NULL){
		  for(i = 0; i < 16; i++){
		    start_offset = match_arr[i].start_match_offset;
		      
		    if(start_offset < 0 ||
		       (gsize) start_offset >= parameter_length){
		      continue;
		    }
		      
		    if(filename == NULL &&
		       (gsize) start_offset + 9 <= parameter_length &&
		       !g_ascii_strncasecmp(parameter + start_offset, "filename=", 9)){
		      gint length;
			
		      length = -1;
		      
		      if(i + 1 < 16 &&
			 match_arr[i + 1].start_match_offset >= 0 &&
			 match_arr[i + 1].start_match_offset > start_offset &&
			 (gsize) match_arr[i + 1].start_match_offset <= parameter_length &&
			 match_arr[i + 1].start_match_offset > (start_offset + 9)){
			length = match_arr[i + 1].start_match_offset - (start_offset + 9) - 1;
		      }
		      
		      filename = g_strndup(parameter + match_arr[i].start_match_offset + 9,
					   length);
		      
		      break;
		    }
		  }
		}
		  
		message->parameter_name[0] = "filename";
		g_value_init(&(message->value[0]),
			     G_TYPE_STRING);
		g_value_set_string(&(message->value[0]),
				   filename);
		  
		/* terminate string vector */
		message->parameter_name[1] = NULL;
	      }else if(!xmlStrncmp(action, "save-as", 7)){
		gchar *filename;

		guint i;
		  
		/* set parameter */
		message->n_params = 1;

		message->parameter_name = (gchar **) malloc(2 * sizeof(gchar *));
		message->value = g_new0(GValue,
					1);

		/* filename */
		filename = NULL;

		if(parameter != NULL){
		  for(i = 0; i < 16; i++){
		    if(filename == NULL &&
		       !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "filename=", 9)){
		      gint length;
		      gint value_start;

		      value_start = match_arr[i].start_match_offset + 9;

		      if(i + 1 < 16 &&
			 match_arr[i + 1].start_match_offset > match_arr[i].start_match_offset){
			length = match_arr[i + 1].start_match_offset - value_start - 1;
		      }else{
			length = (gint) strlen(parameter + value_start);
		      }

		      if(length < 0){
			length = 0;
		      }	

		      filename = g_strndup(parameter + value_start,
					   length);
		      
		      break;
		    }
		  }
		}
		  
		message->parameter_name[0] = "filename";
		g_value_init(&(message->value[0]),
			     G_TYPE_STRING);
		g_value_set_string(&(message->value[0]),
				   filename);
		  
		/* terminate string vector */
		message->parameter_name[1] = NULL;
	      }else if(!xmlStrncmp(action, "set-bpm", 8)){
		gdouble bpm;
		guint i;
		gboolean bpm_matched;
		  
		/* set parameter */
		message->n_params = 1;

		message->parameter_name = (gchar **) malloc(2 * sizeof(gchar *));
		message->value = g_new0(GValue,
					1);

		/* BPM */
		bpm = 120.0;

		bpm_matched = FALSE;

		if(parameter != NULL){
		  for(i = 0; i < 16; i++){
		    if(!bpm_matched &&
		       !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "bpm=", 4)){
		      bpm_matched = TRUE;
		      
		      bpm = g_strtod(parameter + match_arr[i].start_match_offset + 4,
				     NULL);
		      
		      break;
		    }
		  }
		}
		  
		message->parameter_name[0] = "bpm";
		g_value_init(&(message->value[0]),
			     G_TYPE_DOUBLE);
		g_value_set_double(&(message->value[0]),
				   bpm);
		  
		/* terminate string vector */
		message->parameter_name[1] = NULL;
	      }else if(!xmlStrncmp(action, "position", 8)){
		gdouble position_tact;
		gdouble position_beat;
		guint i;
		gboolean position_tact_matched;
		gboolean position_beat_matched;
		  
		/* set parameter */
		message->n_params = 2;

		message->parameter_name = (gchar **) malloc(3 * sizeof(gchar *));
		message->value = g_new0(GValue,
					2);

		/* position */
		position_tact = 0.0;
		position_beat = 0.0;

		position_tact_matched = FALSE;
		position_beat_matched = FALSE;

		if(parameter != NULL){
		  for(i = 0; i < 16; i++){
		    if(!position_tact_matched &&
		       !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "position-tact=", 14)){
		      position_tact_matched = TRUE;
		      
		      position_tact = g_strtod(parameter + match_arr[i].start_match_offset + 14,
					       NULL);
		      
		      break;
		    }else if(!position_beat_matched &&
			     !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "position-beat=", 14)){
		      position_beat_matched = TRUE;
		      
		      position_beat = g_strtod(parameter + match_arr[i].start_match_offset + 14,
					       NULL);
		      
		      break;
		    }
		  }
		}
		  
		message->parameter_name[0] = "position-tact";
		g_value_init(&(message->value[0]),
			     G_TYPE_DOUBLE);
		g_value_set_double(&(message->value[0]),
				   position_tact);
		  		  
		message->parameter_name[1] = "position-beat";
		g_value_init(&(message->value[1]),
			     G_TYPE_DOUBLE);
		g_value_set_double(&(message->value[1]),
				   position_beat);
		  
		/* terminate string vector */
		message->parameter_name[2] = NULL;

	      }else if(!xmlStrncmp(action, "set-loop", 9)){
		gboolean do_loop;
		guint i;
		gboolean do_loop_matched;
		  
		/* set parameter */
		message->n_params = 1;

		message->parameter_name = (gchar **) malloc(2 * sizeof(gchar *));
		message->value = g_new0(GValue,
					1);

		/* loop */
		do_loop = FALSE;

		do_loop_matched = FALSE;

		if(parameter != NULL){
		  for(i = 0; i < 16; i++){
		    if(!do_loop_matched &&
		       !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "loop=", 5)){
		      do_loop_matched = TRUE;
		      
		      do_loop = g_ascii_strtoull(parameter + match_arr[i].start_match_offset + 5,
						 NULL,
						 10);
		      
		      break;
		    }
		  }
		}
		  
		message->parameter_name[0] = "loop";
		g_value_init(&(message->value[0]),
			     G_TYPE_BOOLEAN);
		g_value_set_boolean(&(message->value[0]),
				    do_loop);
		  
		/* terminate string vector */
		message->parameter_name[1] = NULL;
	      }else if(!xmlStrncmp(action, "loop-left", 9)){
		gdouble loop_left_tact;
		gdouble loop_left_beat;
		guint i;
		gboolean loop_left_tact_matched;
		gboolean loop_left_beat_matched;
		  
		/* set parameter */
		message->n_params = 2;

		message->parameter_name = (gchar **) malloc(3 * sizeof(gchar *));
		message->value = g_new0(GValue,
					2);

		/* loop left */
		loop_left_tact = 0.0;
		loop_left_beat = 0.0;

		loop_left_tact_matched = FALSE;
		loop_left_beat_matched = FALSE;

		if(parameter != NULL){
		  for(i = 0; i < 16; i++){
		    if(!loop_left_tact_matched &&
		       !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "loop-left-tact=", 15)){
		      loop_left_tact_matched = TRUE;
		      
		      loop_left_tact = g_strtod(parameter + match_arr[i].start_match_offset + 14,
						NULL);
		      
		      break;
		    }else if(!loop_left_beat_matched &&
			     !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "loop-left-beat=", 15)){
		      loop_left_beat_matched = TRUE;
		      
		      loop_left_beat = g_strtod(parameter + match_arr[i].start_match_offset + 14,
						NULL);
		      
		      break;
		    }
		  }
		}
		  
		message->parameter_name[0] = "loop-left-tact";
		g_value_init(&(message->value[0]),
			     G_TYPE_DOUBLE);
		g_value_set_double(&(message->value[0]),
				   loop_left_tact);
		  		  
		message->parameter_name[1] = "loop-left-beat";
		g_value_init(&(message->value[1]),
			     G_TYPE_DOUBLE);
		g_value_set_double(&(message->value[1]),
				   loop_left_beat);
		  
		/* terminate string vector */
		message->parameter_name[2] = NULL;
	      }else if(!xmlStrncmp(action, "loop-right", 10)){
		gdouble loop_right_tact;
		gdouble loop_right_beat;
		guint i;
		gboolean loop_right_tact_matched;
		gboolean loop_right_beat_matched;
		  
		/* set parameter */
		message->n_params = 2;

		message->parameter_name = (gchar **) malloc(3 * sizeof(gchar *));
		message->value = g_new0(GValue,
					2);

		/* loop right */
		loop_right_tact = 0.0;
		loop_right_beat = 0.0;

		loop_right_tact_matched = FALSE;
		loop_right_beat_matched = FALSE;

		if(parameter != NULL){
		  for(i = 0; i < 16; i++){
		    if(!loop_right_tact_matched &&
		       !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "loop-right-tact=", 15)){
		      loop_right_tact_matched = TRUE;
		      
		      loop_right_tact = g_strtod(parameter + match_arr[i].start_match_offset + 14,
						 NULL);
		      
		      break;
		    }else if(!loop_right_beat_matched &&
			     !g_ascii_strncasecmp(parameter + match_arr[i].start_match_offset, "loop-right-beat=", 15)){
		      loop_right_beat_matched = TRUE;
		      
		      loop_right_beat = g_strtod(parameter + match_arr[i].start_match_offset + 14,
						 NULL);
		      
		      break;
		    }
		  }
		}
		  
		message->parameter_name[0] = "loop-right-tact";
		g_value_init(&(message->value[0]),
			     G_TYPE_DOUBLE);
		g_value_set_double(&(message->value[0]),
				   loop_right_tact);
		  		  
		message->parameter_name[1] = "loop-right-beat";
		g_value_init(&(message->value[1]),
			     G_TYPE_DOUBLE);
		g_value_set_double(&(message->value[1]),
				   loop_right_beat);
		  
		/* terminate string vector */
		message->parameter_name[2] = NULL;
	      }
    
	      /* add message */
	      ags_logger_flog(logger,
			      AGS_LOGGER_GENERIC_SCOPE,
			      AGS_LOGGER_MESSAGE,		      
			      "AgsIPCSendController: add message envelope to delivery");
		
	      ags_message_delivery_add_message_envelope(message_delivery,
							"libags",
							(GObject *) message);

	      xmlFree(action);
	      xmlFree(parameter);
	    }
	  }
	  
	  message_node = message_node->next;
	}
      }
    }
    
    message_list_node = message_list_node->next;
  }

  if(doc != NULL){
    xmlFreeDoc(doc);
  }
  
  g_list_free_full(start_message_queue,
		   (GDestroyNotify) g_object_unref);
  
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
 * Since: 9.6.0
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
 * Since: 9.6.0
 */
AgsIPCSendController*
ags_ipc_send_controller_new()
{
  AgsIPCSendController *ipc_send_controller;

  ipc_send_controller = (AgsIPCSendController *) g_object_new(AGS_TYPE_IPC_SEND_CONTROLLER,
							      NULL);

  return(ipc_send_controller);
}
