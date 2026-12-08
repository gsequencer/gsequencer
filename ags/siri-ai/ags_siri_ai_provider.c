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

#include <ags/siri-ai/ags_siri_ai_provider.h>

static void ags_siri_ai_provider_class_init(AgsSiriAIProviderInterface *ginterface);

/**
 * SECTION:ags_siri_ai_provider
 * @short_description: provide Siri AI interface
 * @title: AgsSiriAIProvider
 * @section_id: AgsSiriAIProvider
 * @include: ags/siri-ai/ags_siri_ai_provider.h
 *
 * The #AgsSiriAIProvider provides you the window capabilities.
 */

enum {
  CHECK_MESSAGE,
  CLEAN_MESSAGE,
  LAST_SIGNAL,
};

static gsiri_aint siri_ai_provider_signals[LAST_SIGNAL];

GType
ags_siri_ai_provider_get_type()
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_siri_ai_provider = 0;
    
    ags_type_siri_ai_provider = g_type_register_static_simple(G_TYPE_INTERFACE,
							      "AgsSiriAIProvider",
							      sizeof(AgsSiriAIProviderInterface),
							      (GClassInitFunc) ags_siri_ai_provider_class_init,
							      0, NULL, 0);

    g_once_init_leave(&g_define_type_id__static, ags_type_siri_ai_provider);
  }

  return(g_define_type_id__static);
}

void
ags_siri_ai_provider_class_init(AgsSiriAIProviderInterface *ginterface)
{
  /**
   * AgsSiriAIProvider::check-message:
   * @siri_ai_provider: the #AgsSiriAIProvider object
   *
   * The ::check-message signal is emitted every check message of the Siri AI provider. This notifies
   * about to check for messages from message delivery.
   *
   * Since: 9.5.1
   */
  siri_ai_provider_signals[CHECK_MESSAGE] =
    g_signal_new("check-message",
		 G_TYPE_FROM_INTERFACE(ginterface),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsSiriAIProviderInterface, check_message),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);

  /**
   * AgsSiriAIProvider::clean-message:
   * @siri_ai_provider: the #AgsSiriAIProvider object
   *
   * The ::clean-message signal is emitted every clean message of the Siri AI provider. This notifies
   * about to clean messages from message delivery.
   *
   * Since: 9.5.1
   */
  siri_ai_provider_signals[CLEAN_MESSAGE] =
    g_signal_new("clean-message",
		 G_TYPE_FROM_INTERFACE(ginterface),
		 G_SIGNAL_RUN_LAST,
		 G_STRUCT_OFFSET(AgsSiriAIProviderInterface, clean_message),
		 NULL, NULL,
		 g_cclosure_marshal_VOID__VOID,
		 G_TYPE_NONE, 0);
}

/**
 * ags_siri_ai_provider_get_ipc_message_queue:
 * @siri_ai_provider: the #AgsSiriAIProvider
 * 
 * Get show animation.
 * 
 * Returns: the #AgsIPCMessageQueue
 * 
 * Since: 9.5.1
 */
GObject*
ags_siri_ai_provider_get_ipc_message_queue(AgsSiriAIProvider *siri_ai_provider)
{
  AgsSiriAIProviderInterface *siri_ai_provider_interface;

  g_return_val_if_fail(AGS_IS_SIRI_AI_PROVIDER(siri_ai_provider), FALSE);
  siri_ai_provider_interface = AGS_SIRI_AI_PROVIDER_GET_INTERFACE(siri_ai_provider);
  g_return_val_if_fail(siri_ai_provider_interface->get_ipc_message_queue, FALSE);

  return(siri_ai_provider_interface->get_ipc_message_queue(siri_ai_provider));
}

/**
 * ags_siri_ai_provider_set_ipc_message_queue:
 * @siri_ai_provider: the #AgsSiriAIProvider
 * @ipc_message_queue: the #AgsIPCMessageQueue
 * 
 * Set show animation.
 * 
 * Since: 9.5.1
 */
void
ags_siri_ai_provider_set_ipc_message_queue(AgsSiriAIProvider *siri_ai_provider,
					   GObject *ipc_message_queue)
{
  AgsSiriAIProviderInterface *siri_ai_provider_interface;

  g_return_if_fail(AGS_IS_SIRI_AI_PROVIDER(siri_ai_provider));
  siri_ai_provider_interface = AGS_SIRI_AI_PROVIDER_GET_INTERFACE(siri_ai_provider);
  g_return_if_fail(siri_ai_provider_interface->set_ipc_message_queue);

  siri_ai_provider_interface->set_ipc_message_queue(siri_ai_provider,
						    ipc_message_queue);
}

/**
 * ags_siri_ai_provider_check_message:
 * @siri_ai_provider: the #AgsSiriAIProvider
 *
 * Check messages the Siri AI provider needs to consume.
 *
 * Since: 9.5.1
 */
void
ags_siri_ai_provider_check_message(AgsSiriAIProvider *siri_ai_provider)
{
  g_signal_emit(siri_ai_provider, siri_ai_provider_signals[CHECK_MESSAGE], 0);
}

/**
 * ags_siri_ai_provider_clean_message:
 * @siri_ai_provider: the #AgsSiriAIProvider
 *
 * Clean messages the Siri AI provider needs to consume.
 *
 * Since: 9.5.1
 */
void
ags_siri_ai_provider_clean_message(AgsSiriAIProvider *siri_ai_provider)
{
  g_signal_emit(siri_ai_provider, siri_ai_provider_signals[CLEAN_MESSAGE], 0);
}
