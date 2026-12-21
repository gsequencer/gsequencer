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

#ifndef __AGS_SIRI_BRIDGE_H__
#define __AGS_SIRI_BRIDGE_H__

#include <glib.h>
#include <glib-object.h>

#include <GSequencerSiriAI/integration/ags_siri_ai_ipc_client.h>

G_BEGIN_DECLS

#define AGS_TYPE_SIRI_BRIDGE                (ags_siri_bridge_get_type())
#define AGS_SIRI_BRIDGE(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_SIRI_BRIDGE, AgsSiriBridge))
#define AGS_SIRI_BRIDGE_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST(class, AGS_TYPE_SIRI_BRIDGE, AgsSiriBridgeClass))
#define AGS_IS_SIRI_BRIDGE(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_SIRI_BRIDGE))
#define AGS_IS_SIRI_BRIDGE_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_SIRI_BRIDGE))
#define AGS_SIRI_BRIDGE_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS(obj, AGS_TYPE_SIRI_BRIDGE, AgsSiriBridgeClass))

#define AGS_SIRI_BRIDGE_VERSION "9.6.0"
#define AGS_SIRI_BRIDGE_BUILD_ID "Fri Dec 11 06:00:50 UTC 2026"

typedef struct _AgsSiriBridge AgsSiriBridge;
typedef struct _AgsSiriBridgeClass AgsSiriBridgeClass;

struct _AgsSiriBridge
{
  GObject gobject;

  guint flags;

  AgsSiriAIIPCClient *ipc_client;
};

struct _AgsSiriBridgeClass
{
  GObjectClass gobject;
};

GType ags_siri_bridge_get_type();

gboolean ags_siri_bridge_open(AgsSiriBridge *siri_bridge,
			      gchar *filename);

gboolean ags_siri_bridge_save(AgsSiriBridge *siri_bridge);
gboolean ags_siri_bridge_save_as(AgsSiriBridge *siri_bridge,
				 gchar *filename);

gboolean ags_siri_bridge_export(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_preferences(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_about(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_quit(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_panel(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_spectrometer(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_equalizer(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_mixer(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_drum(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_hybrid_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_hybrid_fm_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_stargazer_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_quantum_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_raven_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_modular_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_abyss_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_sf2_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_sfz_synth(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_add_audiorec(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_show_notation_editor(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_show_automation_editor(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_show_wave_editor(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_show_tempo_editor(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_start(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_stop(AgsSiriBridge *siri_bridge);

gboolean ags_siri_bridge_position(AgsSiriBridge *siri_bridge,
				  gdouble position_tact, gdouble position_beat);

gboolean ags_siri_bridge_set_loop(AgsSiriBridge *siri_bridge,
				  gboolean do_loop);

gboolean ags_siri_bridge_loop_left(AgsSiriBridge *siri_bridge,
				   gdouble position_tact, gdouble position_beat);

gboolean ags_siri_bridge_loop_right(AgsSiriBridge *siri_bridge,
				    gdouble position_tact, gdouble position_beat);

gboolean ags_siri_bridge_set_bpm(AgsSiriBridge *siri_bridge,
				 gdouble bpm);

gboolean ags_siri_bridge_connect(AgsSiriBridge *siri_bridge);
void ags_siri_bridge_disconnect(AgsSiriBridge *siri_bridge);

gchar* ags_siri_bridge_get_project_context(AgsSiriBridge *siri_bridge);

/* singleton */
AgsSiriBridge* ags_siri_bridge_get_instance();

/* instantiate */
AgsSiriBridge* ags_siri_bridge_new();

G_END_DECLS

#endif /*__AGS_SIRI_BRIDGE_H__*/
