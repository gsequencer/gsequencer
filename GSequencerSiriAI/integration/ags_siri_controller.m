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

#import "GSequencerSiriAI/integration/ags_siri_controller.h"

#include <GSequencerSiriAI/integration/ags_siri_bridge.h>

@implementation AgsSiriController {
  AgsSiriBridge *_bridge;
}

+ (instancetype) sharedController {
  static AgsSiriController *controller;
  static dispatch_once_t onceToken;

  dispatch_once(&onceToken, ^{
      controller = [[AgsSiriController alloc] init];
    });

  return controller;
}

- (instancetype) init {
  self = [super init];

  if (self) {
    /*
     * Obtain the bridge from the
     * GSequencer application runtime.
     *
     * The runtime must be initialized
     * before this controller is used.
     */
    _bridge = ags_siri_bridge_get_instance();
  }

  return self;
}

- (BOOL) open:(NSString *)filename error:(NSError **)error
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_open(_bridge,
		       [filename UTF8String]);

  return result;
}

- (BOOL) save:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_save(_bridge);

  return result;
}

- (BOOL) saveAs:(NSString *)filename error:(NSError **)error
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_save_as(_bridge,
			  [filename UTF8String]);

  return result;
}

- (BOOL) export:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_export(_bridge);

  return result;
}

- (BOOL) preferences:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_preferences(_bridge);

  return result;
}

- (BOOL) about:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_about(_bridge);

  return result;
}

- (BOOL) addSpectrometer:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_spectrometer(_bridge);

  return result;
}

- (BOOL) addEqualizer:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_equalizer(_bridge);

  return result;
}

- (BOOL) addHybridSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_hybrid_synth(_bridge);

  return result;
}

- (BOOL) addHybridFMSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_hybrid_fm_synth(_bridge);

  return result;
}

- (BOOL) addStargazerSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_stargazer_synth(_bridge);

  return result;
}

- (BOOL) addQuantumSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_quantum_synth(_bridge);

  return result;
}

- (BOOL) addRavenSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_raven_synth(_bridge);

  return result;
}

- (BOOL) addModularSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_modular_synth(_bridge);

  return result;
}

- (BOOL) addAbyssSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_abyss_synth(_bridge);

  return result;
}

- (BOOL) addSF2Synth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_sf2_synth(_bridge);

  return result;
}

- (BOOL) addSFZSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_sfz_synth(_bridge);

  return result;
}
- (BOOL) addAudiorec:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_audiorec(_bridge);

  return result;
}

- (BOOL) showNotationEditor:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_show_notation_editor(_bridge);

  return result;
}

- (BOOL) showAutomationEditor:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_show_automation_editor(_bridge);

  return result;
}

- (BOOL) showWaveEditor:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_show_wave_editor(_bridge);

  return result;
}

- (BOOL) showTempoEditor:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_show_tempo_editor(_bridge);

  return result;
}

- (BOOL) setBpm:(double)bpm error:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_set_bpm(_bridge,
			  bpm);

  return result;
}

- (BOOL) play:(NSError **)error
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_start(_bridge);

  return result;
}

- (BOOL) stop:(NSError **)error {
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_stop(_bridge);

  return result;
}

- (NSString *) projectContext:(NSError **)error {
  if (_bridge == NULL)
    return @"GSequencer is not initialized.";

  GError *gerror = NULL;

  gchar *context =
    ags_siri_bridge_get_project_context(_bridge);

  if (context == NULL) {
    g_clear_error(&gerror);
    return @"Project context unavailable.";
  }

  NSString *result =
    [NSString stringWithUTF8String:context];

  g_free(context);

  return result;
}

@end
