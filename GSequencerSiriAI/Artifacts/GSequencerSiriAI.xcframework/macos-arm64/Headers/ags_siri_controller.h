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

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface AgsSiriController : NSObject

+ (instancetype) sharedController;

- (BOOL) open:(NSString *)filename error:(NSError **)error;

- (BOOL) save:(NSError **)error;
- (BOOL) saveAs:(NSString *)filename error:(NSError **)error;

- (BOOL) export:(NSError **)error;

- (BOOL) preferences:(NSError **)error;

- (BOOL) aboutDialog:(NSError **)error;

- (BOOL) quit:(NSError **)error;

- (BOOL) addPanel:(NSError **)error;

- (BOOL) addDrum:(NSError **)error;

- (BOOL) addSpectrometer:(NSError **)error;

- (BOOL) addEqualizer:(NSError **)error;

- (BOOL) addHybridSynth:(NSError **)error;

- (BOOL) addHybridFMSynth:(NSError **)error;

- (BOOL) addStargazerSynth:(NSError **)error;

- (BOOL) addQuantumSynth:(NSError **)error;

- (BOOL) addRavenSynth:(NSError **)error;

- (BOOL) addModularSynth:(NSError **)error;

- (BOOL) addAbyssSynth:(NSError **)error;

- (BOOL) addSF2Synth:(NSError **)error;

- (BOOL) addSFZSynth:(NSError **)error;

- (BOOL) addAudiorec:(NSError **)error;

- (BOOL) editNotation:(NSError **)error;

- (BOOL) editAutomation:(NSError **)error;

- (BOOL) editWave:(NSError **)error;

- (BOOL) editTempo:(NSError **)error;

- (BOOL) start:(NSError **)error;

- (BOOL) stop:(NSError **)error;

- (BOOL) setBpm:(double)bpm error:(NSError **)error;

- (NSString *) projectContext:(NSError **)error;

@end

NS_ASSUME_NONNULL_END
