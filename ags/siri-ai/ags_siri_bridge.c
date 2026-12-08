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

#include <ags/siri-ai/ags_siri_bridge.h>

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
  siri_bridge->flags = 0;
}

void
ags_siri_bridge_dispose(GObject *gobject)
{
  AgsSiriBridge *siri_bridge;

  siri_bridge = AGS_SIRI_BRIDGE(gobject);
  
  /* call parent */
  G_OBJECT_CLASS(ags_siri_bridge_parent_class)->dispose(gobject);
}

void
ags_siri_bridge_finalize(GObject *gobject)
{
  AgsSiriBridge *siri_bridge;

  siri_bridge = AGS_SIRI_BRIDGE(gobject);

  /* call parent */
  G_OBJECT_CLASS(ags_siri_bridge_parent_class)->finalize(gobject);
}

gboolean
ags_siri_bridge_open(gchar *filename)
{
  if(filename == NULL){
  }else{
  }
  
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_save(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_save_as(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_export(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_preferences(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_about_dialog(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_quit(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_panel(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_drum(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_spectrometer(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_equalizer(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_hybrid_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_hybrid_fm_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_stargazer_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_quantum_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_raven_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_modular_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_abyss_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_sf2_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_sfz_synth(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_add_audiorec(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_edit_notation(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_edit_automation(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_edit_wave(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_edit_tempo(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_start(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_stop(void)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gboolean
ags_siri_bridge_set_bpm(gdouble bpm)
{
  //TODO:JK: implement me
  
  return(TRUE);
}

gchar*
ags_siri_bridge_get_project_context(void)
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
  static GMutex mutex;

  g_mutex_lock(&mutex);
  
  if(ags_siri_bridge == NULL){
    ags_siri_bridge = ags_siri_bridge_new(NULL,
					  NULL);
  }

  g_mutex_unlock(&mutex);
  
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
