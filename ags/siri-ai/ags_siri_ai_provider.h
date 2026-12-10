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

#ifndef __AGS_SIRI_AI_PROVIDER_H__
#define __AGS_SIRI_AI_PROVIDER_H__

#include <glib.h>
#include <glib-object.h>

#include <gtk/gtk.h>

#include <ags/libags.h>

G_BEGIN_DECLS

#define AGS_TYPE_SIRI_AI_PROVIDER                    (ags_siri_ai_provider_get_type())
#define AGS_SIRI_AI_PROVIDER(obj)                    (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_SIRI_AI_PROVIDER, AgsSiriAIProvider))
#define AGS_SIRI_AI_PROVIDER_INTERFACE(vtable)       (G_TYPE_CHECK_CLASS_CAST((vtable), AGS_TYPE_SIRI_AI_PROVIDER, AgsSiriAIProviderInterface))
#define AGS_IS_SIRI_AI_PROVIDER(obj)                 (G_TYPE_CHECK_INSTANCE_TYPE((obj), AGS_TYPE_SIRI_AI_PROVIDER))
#define AGS_IS_SIRI_AI_PROVIDER_INTERFACE(vtable)    (G_TYPE_CHECK_CLASS_TYPE((vtable), AGS_TYPE_SIRI_AI_PROVIDER))
#define AGS_SIRI_AI_PROVIDER_GET_INTERFACE(obj)      (G_TYPE_INSTANCE_GET_INTERFACE((obj), AGS_TYPE_SIRI_AI_PROVIDER, AgsSiriAIProviderInterface))

typedef struct _AgsSiriAIProvider AgsSiriAIProvider;
typedef struct _AgsSiriAIProviderInterface AgsSiriAIProviderInterface;

struct _AgsSiriAIProviderInterface
{
  GTypeInterface ginterface;

  GObject* (*get_ipc_message_queue)(AgsSiriAIProvider *siri_ai_provider);
  void (*set_ipc_message_queue)(AgsSiriAIProvider *siri_ai_provider,
				GObject *ipc_message_queue);
  
  void (*check_message)(AgsSiriAIProvider *siri_ai_provider);
  void (*clean_message)(AgsSiriAIProvider *siri_ai_provider);
};

GType ags_siri_ai_provider_get_type();

GObject* ags_siri_ai_provider_get_ipc_message_queue(AgsSiriAIProvider *siri_ai_provider);
void ags_siri_ai_provider_set_ipc_message_queue(AgsSiriAIProvider *siri_ai_provider,
						GObject *ipc_message_queue);

void ags_siri_ai_provider_check_message(AgsSiriAIProvider *siri_ai_provider);
void ags_siri_ai_provider_clean_message(AgsSiriAIProvider *siri_ai_provider);

G_END_DECLS

#endif /*__AGS_SIRI_AI_PROVIDER_H__*/
