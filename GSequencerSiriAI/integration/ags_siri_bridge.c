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

#include <GSequencerSiriAI/integration/ags_siri_bridge.h>

#include <ags/libags-log.h>

#include <Foundation/Foundation.h>

#include <libxml/tree.h>
#include <libxml/parser.h>
#include <libxml/xlink.h>
#include <libxml/xpath.h>
#include <libxml/valid.h>
#include <libxml/xmlIO.h>
#include <libxml/xmlmemory.h>
#include <libxml/xmlsave.h>

#include <unistd.h>

#include <sys/types.h>
#include <pwd.h>

static void ags_siri_bridge_class_init(AgsSiriBridgeClass *siri_bridge);
static void ags_siri_bridge_init(AgsSiriBridge *siri_bridge);
static void ags_siri_bridge_dispose(GObject *gobject);
static void ags_siri_bridge_finalize(GObject *gobject);

/**
 * SECTION:ags_siri_bridge
 * @short_description: the siri bridge
 * @title: AgsSiriBridge
 * @section_id:
 * @include: ags/siri-ai/ags_siri_bridge.h
 *
 * #AgsSiriBridge is a thread-safe way to call actions with GSequencer from a different process.
 */

static gpointer ags_siri_bridge_parent_class = NULL;

static const gchar *mime_header = "MIME-Version: 1.0\nContent-type: application/ipc;\nframing=slip\nversion=1.0\n";
static const gchar *method = "POST";
static const gchar *context_path = "/send-to-message-queue";
static const gchar *encoding = "UTF-8";

#if defined(__has_attribute)
#if __has_attribute(visibility)
#define AGS_HAVE_ATTRIBUTE_VISIBILITY 1
#endif
#endif

#if defined(AGS_HAVE_ATTRIBUTE_VISIBILITY)
__attribute__((visibility("default"))) AgsSiriBridge *ags_siri_bridge = NULL;
#else
AgsSiriBridge *ags_siri_bridge = NULL;
#endif

static AgsLogger *logger = NULL;

GType
ags_siri_bridge_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_siri_bridge = 0;

    static const GTypeInfo ags_siri_bridge_info = {
      sizeof (AgsSiriBridgeClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_siri_bridge_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsSiriBridge),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_siri_bridge_init,
    };

    ags_type_siri_bridge = g_type_register_static(G_TYPE_OBJECT,
						  "AgsSiriBridge",
						  &ags_siri_bridge_info,
						  0);

    g_once_init_leave(&g_define_type_id__static, ags_type_siri_bridge);
  }

  return(g_define_type_id__static);
}

void
ags_siri_bridge_class_init(AgsSiriBridgeClass *siri_bridge)
{
  GObjectClass *gobject;

  ags_siri_bridge_parent_class = g_type_class_peek_parent(siri_bridge);

  /* GObjectClass */
  gobject = (GObjectClass *) siri_bridge;
  
  gobject->dispose = ags_siri_bridge_dispose;
  gobject->finalize = ags_siri_bridge_finalize;
}

void
ags_siri_bridge_init(AgsSiriBridge *siri_bridge)
{
  NSURL *container_url;
  
  NSString *app_group_id;

  struct passwd *pw;

  uid_t uid;

  gchar *container_path;
  
  gchar *socket_path;
  gchar *env_str;
  
  if(logger == NULL){
    logger = ags_logger_new(NULL,
			    AGS_LOGGER_GENERIC_SCOPE,
			    NULL,
			    AGS_TYPE_SIRI_BRIDGE);
  }

  ags_logger_log(logger,
		 AGS_LOGGER_GENERIC_SCOPE,
		 AGS_LOGGER_MESSAGE,
		 "Instantiate Siri Bridge");
  
  siri_bridge->flags = 0;
  
  siri_bridge->ipc_client = NULL;

  /* working directory */
  uid = getuid();
  pw = getpwuid(uid);
  
  container_path = g_strdup_printf("%s/Library/Group Containers/group.com.gsequencer.GSequencer",
				   pw->pw_dir);
      
  chdir(container_path);

  g_free(container_path);

  /* socket path */
  socket_path = g_strdup("./Library/Caches/siri-ai.sock");
  
  if((env_str = getenv("GSEQUENCER_IPC_SOCKET")) != NULL){
    socket_path = env_str;
  } 

  /* IPC client */
  siri_bridge->ipc_client = ags_siri_ai_ipc_client_new(socket_path);
}

void
ags_siri_bridge_dispose(GObject *gobject)
{
  AgsSiriBridge *siri_bridge;

  siri_bridge = AGS_SIRI_BRIDGE(gobject);

  if(siri_bridge->ipc_client != NULL){
    ags_siri_ai_ipc_client_close(siri_bridge->ipc_client);

    g_object_unref(siri_bridge->ipc_client);
    
    siri_bridge->ipc_client = NULL;
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_siri_bridge_parent_class)->dispose(gobject);
}

void
ags_siri_bridge_finalize(GObject *gobject)
{
  AgsSiriBridge *siri_bridge;

  siri_bridge = AGS_SIRI_BRIDGE(gobject);

  if(siri_bridge->ipc_client != NULL){
    ags_siri_ai_ipc_client_close(siri_bridge->ipc_client);

    g_object_unref(siri_bridge->ipc_client);
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_siri_bridge_parent_class)->finalize(gobject);
}

gboolean
ags_siri_bridge_open(AgsSiriBridge *siri_bridge,
		     gchar *filename)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  gchar *param;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "open");

  param = g_strdup_printf("filename=%s",
			  filename);
  
  xmlNewProp(message_node,
	     BAD_CAST "parameter",
	     BAD_CAST param);

  g_free(param);
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_save(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "save");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_save_as(AgsSiriBridge *siri_bridge,
			gchar *filename)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  gchar *param;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "save-as");

  param = g_strdup_printf("filename=%s",
			  filename);
  
  xmlNewProp(message_node,
	     BAD_CAST "parameter",
	     BAD_CAST param);

  g_free(param);
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_export(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "export");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_preferences(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "preferences");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_about(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;
  
  ags_logger_log(logger,
		 AGS_LOGGER_GENERIC_SCOPE,
		 AGS_LOGGER_MESSAGE,
		 "Siri Bridge - About GSequencer");  

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "about");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_quit(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "quit");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_panel(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-panel");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_spectrometer(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-spectrometer");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_equalizer(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-equalizer");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_mixer(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-mixer");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_drum(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-drum");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_hybrid_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-hybrid-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_hybrid_fm_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-hybrid-fm-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_stargazer_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-stargazer-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_quantum_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-quantum-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_raven_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-raven-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_modular_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-modular-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_abyss_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-abyss-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_sf2_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-sf2-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_sfz_synth(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-sfz-synth");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_audiorec(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "add-audiorec");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_show_notation_editor(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "show-notation-editor");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_show_automation_editor(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "show-automation-editor");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_show_wave_editor(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "show-wave-editor");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_show_tempo_editor(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "show-tempo-editor");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_start(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "start");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_stop(AgsSiriBridge *siri_bridge)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "stop");
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_position(AgsSiriBridge *siri_bridge,
			 gdouble position_tact, gdouble position_beat)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  gchar *param;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "position");

  param = g_strdup_printf("position-tact=%Lf position-beat=%Lf",
			  position_tact,
			  position_beat);
  
  xmlNewProp(message_node,
	     BAD_CAST "parameter",
	     BAD_CAST param);

  g_free(param);
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_set_loop(AgsSiriBridge *siri_bridge,
			 gboolean do_loop)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  gchar *param;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "set-loop");

  param = g_strdup_printf("do-loop=%d",
			  do_loop);
  
  xmlNewProp(message_node,
	     BAD_CAST "parameter",
	     BAD_CAST param);

  g_free(param);
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }

  return(TRUE);
}

gboolean
ags_siri_bridge_loop_left(AgsSiriBridge *siri_bridge,
			  gdouble position_tact, gdouble position_beat)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  gchar *param;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "loop-left");

  param = g_strdup_printf("position-tact=%Lf position-beat=%Lf",
			  position_tact,
			  position_beat);
  
  xmlNewProp(message_node,
	     BAD_CAST "parameter",
	     BAD_CAST param);

  g_free(param);
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }

  return(TRUE);
}

gboolean
ags_siri_bridge_loop_right(AgsSiriBridge *siri_bridge,
			   gdouble position_tact, gdouble position_beat)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  gchar *param;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "loop-right");

  param = g_strdup_printf("position-tact=%Lf position-beat=%Lf",
			  position_tact,
			  position_beat);
  
  xmlNewProp(message_node,
	     BAD_CAST "parameter",
	     BAD_CAST param);

  g_free(param);
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }

  return(TRUE);
}

gboolean
ags_siri_bridge_set_bpm(AgsSiriBridge *siri_bridge,
			gdouble bpm)
{
  xmlDoc *doc;
  xmlNode *root_node;
  xmlNode *message_list_node;
  xmlNode *message_node;

  xmlChar *buffer;
  gchar *param;
  
  int buffer_length;

  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);
  g_return_val_if_fail(siri_bridge->ipc_client != NULL, FALSE);
  g_return_val_if_fail(ags_siri_ai_ipc_client_test_flags(siri_bridge->ipc_client, AGS_SIRI_AI_IPC_CLIENT_CONNECTED), FALSE);
  
  xmlInitParser();
  
  doc = xmlNewDoc(BAD_CAST "1.0");

  root_node = xmlNewNode(NULL,
			 BAD_CAST "ags-ipc-send");

  xmlNewProp(root_node,
	     BAD_CAST "version",
	     BAD_CAST AGS_SIRI_BRIDGE_VERSION);
  
  xmlNewProp(root_node,
	     BAD_CAST "build-id",
	     BAD_CAST AGS_SIRI_BRIDGE_BUILD_ID);
  
  xmlDocSetRootElement(doc, root_node);
  
  message_list_node = xmlNewNode(NULL,
				 BAD_CAST "ags-ipc-message-list");
  xmlAddChild(root_node,
	      message_list_node);

  message_node = xmlNewNode(NULL,
			    BAD_CAST "ags-ipc-message");
  xmlAddChild(message_list_node,
	      message_node);
  
  xmlNewProp(message_node,
	     BAD_CAST "action",
	     BAD_CAST "set-bpm");

  param = g_strdup_printf("bpm=%Lf",
			  bpm);
  
  xmlNewProp(message_node,
	     BAD_CAST "parameter",
	     BAD_CAST param);

  g_free(param);
  
  buffer = NULL;
  buffer_length = 0;
  
  xmlDocDumpFormatMemoryEnc(doc, &buffer, &buffer_length, encoding, TRUE);

  ags_siri_ai_ipc_client_write(siri_bridge->ipc_client,
			       mime_header,
			       method,
			       context_path,
			       buffer,
			       strlen(buffer));
  
  if(doc != NULL){
    xmlFreeDoc(doc);
  }

  if(buffer != NULL){
    xmlFree(buffer);
  }
  
  return(TRUE);
}

gboolean
ags_siri_bridge_connect(AgsSiriBridge *siri_bridge)
{
  g_return_val_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge), FALSE);

  ags_logger_flog(logger,
		  AGS_LOGGER_GENERIC_SCOPE,
		  AGS_LOGGER_MESSAGE,
		  "Open IPC client with socket path %s", siri_bridge->ipc_client->socket_path);
  
  ags_siri_ai_ipc_client_open(siri_bridge->ipc_client);
  
  return(TRUE);
}

void
ags_siri_bridge_disconnect(AgsSiriBridge *siri_bridge)
{
  g_return_if_fail(AGS_IS_SIRI_BRIDGE(siri_bridge));

  ags_siri_ai_ipc_client_close(siri_bridge->ipc_client);
}

gchar*
ags_siri_bridge_get_project_context(AgsSiriBridge *siri_bridge)
{
  //TODO:JK: implement me
  
  return(NULL);
}

/**
 * ags_siri_bridge_get_instance:
 * 
 * Get your application context instance.
 *
 * Returns: (transfer none): the #AgsSiriBridge instance
 *
 * Since: 9.5.1
 */
AgsSiriBridge*
ags_siri_bridge_get_instance()
{
  static GMutex mutex = {0,};

  if(ags_siri_bridge == NULL){
    ags_siri_bridge = ags_siri_bridge_new();

    ags_siri_bridge_connect(ags_siri_bridge);
  }
  
  return(ags_siri_bridge);
}

/**
 * ags_siri_bridge_new:
 *
 * Create a new instance of #AgsSiriBridge
 * 
 * Returns: the #AgsSiriBridge instance
 *
 * Since: 9.5.1
 */
AgsSiriBridge*
ags_siri_bridge_new()
{
  AgsSiriBridge *siri_bridge;

  siri_bridge = (AgsSiriBridge *) g_object_new(AGS_TYPE_SIRI_BRIDGE,
					       NULL);

  return(siri_bridge);
}
