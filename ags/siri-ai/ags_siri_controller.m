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

#import "ags/siri-ai/ags_siri_controller.h"

#include <ags/siri-ai/ags_siri_bridge.h>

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
    _bridge = NULL;
  }

  return self;
}

- (BOOL) open:(NSString *)filename (NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_open([filename utf8String]);

  return result;
}

- (BOOL) save:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_save();

  return result;
}

- (BOOL) saveAs:(NSString *)filename (NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_save_as([filename utf8String]);

  return result;
}

- (BOOL) export:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_export();

  return result;
}

- (BOOL) preferences:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_preferences();

  return result;
}

- (BOOL) aboutDialog:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_about();

  return result;
}

- (BOOL) addSpectrometer:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_spectrometer();

  return result;
}

- (BOOL) addEqualizer:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_equalizer();

  return result;
}

- (BOOL) addHybridSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_hybrid_synth();

  return result;
}

- (BOOL) addHybridFMSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_hybrid_fm_synth();

  return result;
}

- (BOOL) addStargazerSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_stargazer_synth();

  return result;
}

- (BOOL) addQuantumSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_quantum_synth();

  return result;
}

- (BOOL) addRavenSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_raven_synth();

  return result;
}

- (BOOL) addModularSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_modular_synth();

  return result;
}

- (BOOL) addAbyssSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_abyss_synth();

  return result;
}

- (BOOL) addSF2Synth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_sf2_synth();

  return result;
}

- (BOOL) addSFZSynth:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_sfz_synth();

  return result;
}

- (BOOL) addAudiorec:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_add_audiorec();

  return result;
}

- (BOOL) editNotation:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_edit_notation();

  return result;
}

- (BOOL) editAutomation:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_edit_automation();

  return result;
}

- (BOOL) editWave:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_edit_wave();

  return result;
}

- (BOOL) editTempo:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  ags_siri_bridge_edit_tempo();

  return result;
}

- (BOOL) setBpm:(double)bpm error:(NSError **)error 
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  //TODO:JK: implement me

  return result;
}

- (BOOL) play:(NSError **)error
{
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  //TODO:JK: implement me

  return result;
}

- (BOOL) stop:(NSError **)error {
  gboolean result;
    
  result = TRUE;
    
  if (_bridge == NULL) {
    return NO;
  }

  //TODO:JK: implement me

  return result;
}

- (NSString *) projectContext:(NSError **)error {
  if (_bridge == NULL)
    return @"GSequencer is not initialized.";

  GError *gerror = NULL;

  gchar *context =
    ags_siri_bridge_get_project_context(
					_bridge,
					&gerror
					);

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
