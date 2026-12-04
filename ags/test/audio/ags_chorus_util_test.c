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

#include <glib.h>
#include <glib-object.h>

#include <CUnit/CUnit.h>
#include <CUnit/Automated.h>
#include <CUnit/Basic.h>

#include <ags/libags.h>
#include <ags/libags-audio.h>

#include <string.h>

int ags_chorus_util_test_init_suite();
int ags_chorus_util_test_clean_suite();

void ags_chorus_util_test_alloc();
void ags_chorus_util_test_copy();
void ags_chorus_util_test_free();

void ags_chorus_util_test_get_source();
void ags_chorus_util_test_set_source();
void ags_chorus_util_test_get_source_stride();
void ags_chorus_util_test_set_source_stride();
void ags_chorus_util_test_get_destination();
void ags_chorus_util_test_set_destination();
void ags_chorus_util_test_get_destination_stride();
void ags_chorus_util_test_set_destination_stride();
void ags_chorus_util_test_get_buffer_length();
void ags_chorus_util_test_set_buffer_length();
void ags_chorus_util_test_get_format();
void ags_chorus_util_test_set_format();
void ags_chorus_util_test_get_samplerate();
void ags_chorus_util_test_set_samplerate();

void ags_chorus_util_test_get_offset();
void ags_chorus_util_test_set_offset();
void ags_chorus_util_test_get_base_key();
void ags_chorus_util_test_set_base_key();

void ags_chorus_util_test_get_input_volume();
void ags_chorus_util_test_set_input_volume();
void ags_chorus_util_test_get_output_volume();
void ags_chorus_util_test_set_output_volume();

void ags_chorus_util_test_get_lfo_oscillator();
void ags_chorus_util_test_set_lfo_oscillator();
void ags_chorus_util_test_get_lfo_frequency();
void ags_chorus_util_test_set_lfo_frequency();

void ags_chorus_util_test_get_depth();
void ags_chorus_util_test_set_depth();
void ags_chorus_util_test_get_mix();
void ags_chorus_util_test_set_mix();
void ags_chorus_util_test_get_delay();
void ags_chorus_util_test_set_delay();

void ags_chorus_util_test_get_note_256th_mode();
void ags_chorus_util_test_set_note_256th_mode();
void ags_chorus_util_test_get_offset_256th();
void ags_chorus_util_test_set_offset_256th();

void ags_chorus_util_test_compute_s8();
void ags_chorus_util_test_compute_s16();
void ags_chorus_util_test_compute_s24();
void ags_chorus_util_test_compute_s32();
void ags_chorus_util_test_compute_s64();
void ags_chorus_util_test_compute_float();
void ags_chorus_util_test_compute_double();
void ags_chorus_util_test_compute_complex();
void ags_chorus_util_test_compute();

#define AGS_CHORUS_UTIL_TEST_AUDIO_CHANNELS (1)

#define AGS_CHORUS_UTIL_TEST_BUFFER_SIZE (1024)
#define AGS_CHORUS_UTIL_TEST_FORMAT (AGS_SOUNDCARD_SIGNED_16_BIT)
#define AGS_CHORUS_UTIL_TEST_SAMPLERATE (44100)

#define AGS_CHORUS_UTIL_TEST_FRAME_COUNT (3192)
#define AGS_CHORUS_UTIL_TEST_OFFSET (64)
#define AGS_CHORUS_UTIL_TEST_OFFSET_256TH (1024)

/* The suite initialization function.
 * Opens the temporary file used by the tests.
 * Returns zero on success, non-zero otherwise.
 */
int
ags_chorus_util_test_init_suite()
{ 
  return(0);
}

/* The suite cleanup function.
 * Closes the temporary file used by the tests.
 * Returns zero on success, non-zero otherwise.
 */
int
ags_chorus_util_test_clean_suite()
{
  return(0);
}

void
ags_chorus_util_test_alloc()
{
  AgsChorusUtil *chorus_util;

  chorus_util = ags_chorus_util_alloc();

  CU_ASSERT(chorus_util != NULL);

  CU_ASSERT(chorus_util->source == NULL);
  CU_ASSERT(chorus_util->source_stride == 1);

  CU_ASSERT(chorus_util->destination == NULL);
  CU_ASSERT(chorus_util->destination_stride == 1);
  
  CU_ASSERT(chorus_util->buffer_length == 0);
  CU_ASSERT(chorus_util->format == AGS_SOUNDCARD_DEFAULT_FORMAT);
  CU_ASSERT(chorus_util->samplerate == AGS_SOUNDCARD_DEFAULT_SAMPLERATE);

  CU_ASSERT(chorus_util->offset == 0);
  CU_ASSERT(chorus_util->base_key == 0.0);
  
  CU_ASSERT(chorus_util->input_volume == 1.0);
  CU_ASSERT(chorus_util->output_volume == 1.0);
  
  CU_ASSERT(chorus_util->lfo_oscillator == AGS_CHORUS_UTIL_DEFAULT_LFO_OSCILLATOR);
  CU_ASSERT(chorus_util->lfo_frequency == AGS_CHORUS_UTIL_DEFAULT_LFO_FREQUENCY);
  
  CU_ASSERT(chorus_util->depth == AGS_CHORUS_UTIL_DEFAULT_DEPTH);
  CU_ASSERT(chorus_util->mix == AGS_CHORUS_UTIL_DEFAULT_MIX);
  CU_ASSERT(chorus_util->delay == AGS_CHORUS_UTIL_DEFAULT_DELAY);

  CU_ASSERT(chorus_util->pitch_util != NULL);
  
  CU_ASSERT(chorus_util->note_256th_mode == TRUE);
  CU_ASSERT(chorus_util->offset_256th == 0);
}

void
ags_chorus_util_test_copy()
{
  AgsChorusUtil chorus_util = {0,};
  AgsChorusUtil *copy_chorus_util;

  chorus_util = AGS_CHORUS_UTIL_INITIALIZER;

  chorus_util.source = ags_stream_alloc(AGS_CHORUS_UTIL_TEST_AUDIO_CHANNELS * AGS_CHORUS_UTIL_TEST_BUFFER_SIZE,
					AGS_CHORUS_UTIL_TEST_FORMAT);
  
  chorus_util.destination = ags_stream_alloc(AGS_CHORUS_UTIL_TEST_AUDIO_CHANNELS * AGS_CHORUS_UTIL_TEST_BUFFER_SIZE,
					     AGS_CHORUS_UTIL_TEST_FORMAT);
  
  ags_chorus_util_set_buffer_length(&chorus_util,
				    AGS_CHORUS_UTIL_TEST_BUFFER_SIZE);
  
  copy_chorus_util = ags_chorus_util_copy(&chorus_util);
  
  CU_ASSERT(copy_chorus_util != NULL);
    
  CU_ASSERT(copy_chorus_util->source == chorus_util.source);
  CU_ASSERT(copy_chorus_util->source_stride == chorus_util.source_stride);
  
  CU_ASSERT(copy_chorus_util->destination == chorus_util.destination);
  CU_ASSERT(copy_chorus_util->destination_stride == chorus_util.destination_stride);
  
  CU_ASSERT(copy_chorus_util->buffer_length == chorus_util.buffer_length);
  CU_ASSERT(copy_chorus_util->format == chorus_util.format);
  CU_ASSERT(copy_chorus_util->samplerate == chorus_util.samplerate);

  CU_ASSERT(copy_chorus_util->base_key == chorus_util.base_key);
  CU_ASSERT(copy_chorus_util->input_volume == chorus_util.input_volume);
  CU_ASSERT(copy_chorus_util->output_volume == chorus_util.output_volume);
  
  CU_ASSERT(copy_chorus_util->lfo_oscillator == chorus_util.lfo_oscillator);
  CU_ASSERT(copy_chorus_util->lfo_frequency == chorus_util.lfo_frequency);
  
  CU_ASSERT(copy_chorus_util->depth == chorus_util.depth);
  CU_ASSERT(copy_chorus_util->mix == chorus_util.mix);
  CU_ASSERT(copy_chorus_util->delay == chorus_util.delay);
}

void
ags_chorus_util_test_free()
{
  AgsChorusUtil *chorus_util;
  
  chorus_util = (AgsChorusUtil *) g_new(AgsChorusUtil,
					1);

  chorus_util[0] = AGS_CHORUS_UTIL_INITIALIZER;
  
  CU_ASSERT(chorus_util != NULL);

  chorus_util->source = NULL;
  chorus_util->destination = NULL;
  
  ags_chorus_util_free(chorus_util);
  
  chorus_util = ags_chorus_util_alloc();

  CU_ASSERT(chorus_util != NULL);

  ags_chorus_util_free(chorus_util);
}

void
ags_chorus_util_test_get_source()
{
  AgsChorusUtil chorus_util = {0,};

  chorus_util.source = NULL;

  CU_ASSERT(ags_chorus_util_get_source(&chorus_util) == NULL);
  
  chorus_util.source = ags_stream_alloc(AGS_CHORUS_UTIL_TEST_BUFFER_SIZE,
					AGS_CHORUS_UTIL_TEST_FORMAT);

  CU_ASSERT(ags_chorus_util_get_source(&chorus_util) == chorus_util.source);
}

void
ags_chorus_util_test_set_source()
{
  AgsChorusUtil chorus_util = {0,};

  gpointer source;
  
  chorus_util.source = NULL;

  source = ags_stream_alloc(AGS_CHORUS_UTIL_TEST_BUFFER_SIZE,
			    AGS_CHORUS_UTIL_TEST_FORMAT);
  
  ags_chorus_util_set_source(&chorus_util,
			     source);
  
  CU_ASSERT(chorus_util.source == source);
}

void
ags_chorus_util_test_get_source_stride()
{
  AgsChorusUtil chorus_util = {0,};

  chorus_util.source_stride = 0;

  CU_ASSERT(ags_chorus_util_get_source_stride(&chorus_util) == 0);
  
  chorus_util.source_stride = 1;

  CU_ASSERT(ags_chorus_util_get_source_stride(&chorus_util) == chorus_util.source_stride);
}

void
ags_chorus_util_test_set_source_stride()
{
  AgsChorusUtil chorus_util = {0,};
  
  chorus_util.source_stride = 0;

  ags_chorus_util_set_source_stride(&chorus_util,
				    1);
  
  CU_ASSERT(chorus_util.source_stride == 1);
}

void
ags_chorus_util_test_get_destination()
{
  AgsChorusUtil chorus_util = {0,};

  chorus_util.destination = NULL;

  CU_ASSERT(ags_chorus_util_get_destination(&chorus_util) == NULL);
  
  chorus_util.destination = ags_stream_alloc(AGS_CHORUS_UTIL_TEST_BUFFER_SIZE,
					     AGS_CHORUS_UTIL_TEST_FORMAT);

  CU_ASSERT(ags_chorus_util_get_destination(&chorus_util) == chorus_util.destination);
}

void
ags_chorus_util_test_set_destination()
{
  AgsChorusUtil chorus_util = {0,};

  gpointer destination;
  
  chorus_util.destination = NULL;

  destination = ags_stream_alloc(AGS_CHORUS_UTIL_TEST_BUFFER_SIZE,
				 AGS_CHORUS_UTIL_TEST_FORMAT);
  
  ags_chorus_util_set_destination(&chorus_util,
				  destination);
  
  CU_ASSERT(chorus_util.destination == destination);
}

void
ags_chorus_util_test_get_destination_stride()
{
  AgsChorusUtil chorus_util = {0,};

  chorus_util.destination_stride = 0;

  CU_ASSERT(ags_chorus_util_get_destination_stride(&chorus_util) == 0);
  
  chorus_util.destination_stride = 1;

  CU_ASSERT(ags_chorus_util_get_destination_stride(&chorus_util) == chorus_util.destination_stride);
}

void
ags_chorus_util_test_set_destination_stride()
{
  AgsChorusUtil chorus_util = {0,};
  
  chorus_util.destination_stride = 0;

  ags_chorus_util_set_destination_stride(&chorus_util,
					 1);
  
  CU_ASSERT(chorus_util.destination_stride == 1);
}

void
ags_chorus_util_test_get_buffer_length()
{
  AgsChorusUtil chorus_util = {0,};

  chorus_util.buffer_length = 0;

  CU_ASSERT(ags_chorus_util_get_buffer_length(&chorus_util) == 0);
  
  chorus_util.buffer_length = 512;

  CU_ASSERT(ags_chorus_util_get_buffer_length(&chorus_util) == chorus_util.buffer_length);
}

void
ags_chorus_util_test_set_buffer_length()
{
  AgsChorusUtil chorus_util = {0,};
  
  chorus_util.buffer_length = 0;

  ags_chorus_util_set_buffer_length(&chorus_util,
				    512);
  
  CU_ASSERT(chorus_util.buffer_length == 512);
}

void
ags_chorus_util_test_get_format()
{
  AgsChorusUtil chorus_util = {0,};

  chorus_util.format = AGS_SOUNDCARD_SIGNED_16_BIT;

  CU_ASSERT(ags_chorus_util_get_format(&chorus_util) == AGS_SOUNDCARD_SIGNED_16_BIT);
  
  chorus_util.format = AGS_SOUNDCARD_FLOAT;

  CU_ASSERT(ags_chorus_util_get_format(&chorus_util) == chorus_util.format);
}

void
ags_chorus_util_test_set_format()
{
  AgsChorusUtil chorus_util = {0,};
  
  chorus_util.format = AGS_SOUNDCARD_SIGNED_16_BIT;

  ags_chorus_util_set_format(&chorus_util,
			     AGS_SOUNDCARD_FLOAT);
  
  CU_ASSERT(chorus_util.format == AGS_SOUNDCARD_FLOAT);
}

void
ags_chorus_util_test_get_samplerate()
{
  AgsChorusUtil chorus_util = {0,};

  chorus_util.samplerate = 44100;

  CU_ASSERT(ags_chorus_util_get_samplerate(&chorus_util) == 44100);
  
  chorus_util.samplerate = 48000;

  CU_ASSERT(ags_chorus_util_get_samplerate(&chorus_util) == 48000);
}

void
ags_chorus_util_test_set_samplerate()
{
  AgsChorusUtil chorus_util = {0,};
  
  chorus_util.samplerate = 44100;

  ags_chorus_util_set_samplerate(&chorus_util,
				 48000);
  
  CU_ASSERT(chorus_util.samplerate == 48000);
}

void
ags_chorus_util_test_get_base_key()
{
  AgsChorusUtil chorus_util = {0,};
  
  gdouble base_key;

  chorus_util.base_key = 2.0;

  base_key = ags_chorus_util_get_base_key(&chorus_util);

  CU_ASSERT(base_key == 2.0);
}

void
ags_chorus_util_test_set_base_key()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_base_key(&chorus_util,
			       2.0);

  CU_ASSERT(chorus_util.base_key == 2.0);
}

void
ags_chorus_util_test_get_input_volume()
{
  AgsChorusUtil chorus_util = {0,};
  
  gdouble input_volume;

  chorus_util.input_volume = 0.5;

  input_volume = ags_chorus_util_get_input_volume(&chorus_util);

  CU_ASSERT(input_volume == 0.5);
}

void
ags_chorus_util_test_set_input_volume()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_input_volume(&chorus_util,
				   0.5);

  CU_ASSERT(chorus_util.input_volume == 0.5);
}

void
ags_chorus_util_test_get_output_volume()
{
  AgsChorusUtil chorus_util = {0,};
  
  gdouble output_volume;

  chorus_util.output_volume = 0.5;

  output_volume = ags_chorus_util_get_output_volume(&chorus_util);

  CU_ASSERT(output_volume == 0.5);
}

void
ags_chorus_util_test_set_output_volume()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_output_volume(&chorus_util,
				    0.5);

  CU_ASSERT(chorus_util.output_volume == 0.5);
}

void
ags_chorus_util_test_get_lfo_oscillator()
{
  AgsChorusUtil chorus_util = {0,};
  
  guint lfo_oscillator;

  chorus_util.lfo_oscillator = AGS_SYNTH_OSCILLATOR_SAWTOOTH;

  lfo_oscillator = ags_chorus_util_get_lfo_oscillator(&chorus_util);

  CU_ASSERT(lfo_oscillator == AGS_SYNTH_OSCILLATOR_SAWTOOTH);
}

void
ags_chorus_util_test_set_lfo_oscillator()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_lfo_oscillator(&chorus_util,
				    AGS_SYNTH_OSCILLATOR_SAWTOOTH);

  CU_ASSERT(chorus_util.lfo_oscillator == AGS_SYNTH_OSCILLATOR_SAWTOOTH);
}

void
ags_chorus_util_test_get_lfo_frequency()
{
  AgsChorusUtil chorus_util = {0,};
  
  gdouble lfo_frequency;

  chorus_util.lfo_frequency = 6.0;

  lfo_frequency = ags_chorus_util_get_lfo_frequency(&chorus_util);

  CU_ASSERT(lfo_frequency == 6.0);
}

void
ags_chorus_util_test_set_lfo_frequency()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_lfo_frequency(&chorus_util,
				    6.0);

  CU_ASSERT(chorus_util.lfo_frequency == 6.0);
}

void
ags_chorus_util_test_get_depth()
{
  AgsChorusUtil chorus_util = {0,};
  
  gdouble depth;

  chorus_util.depth = 0.5;

  depth = ags_chorus_util_get_depth(&chorus_util);

  CU_ASSERT(depth == 0.5);
}

void
ags_chorus_util_test_set_depth()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_depth(&chorus_util,
			    0.5);

  CU_ASSERT(chorus_util.depth == 0.5);
}

void
ags_chorus_util_test_get_mix()
{
  AgsChorusUtil chorus_util = {0,};
  
  gdouble mix;

  chorus_util.mix = 1.0;

  mix = ags_chorus_util_get_mix(&chorus_util);

  CU_ASSERT(mix == 1.0);
}

void
ags_chorus_util_test_set_mix()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_mix(&chorus_util,
			  1.0);

  CU_ASSERT(chorus_util.mix == 1.0);
}

void
ags_chorus_util_test_get_delay()
{
  AgsChorusUtil chorus_util = {0,};
  
  gdouble delay;

  chorus_util.delay = 0.25;

  delay = ags_chorus_util_get_delay(&chorus_util);

  CU_ASSERT(delay == 0.25);
}

void
ags_chorus_util_test_set_delay()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_delay(&chorus_util,
			    0.25);

  CU_ASSERT(chorus_util.delay == 0.25);
}


void
ags_chorus_util_test_get_offset()
{
  AgsChorusUtil chorus_util = {0,};
  
  guint offset;

  chorus_util.offset = AGS_CHORUS_UTIL_TEST_OFFSET;

  offset = ags_chorus_util_get_offset(&chorus_util);

  CU_ASSERT(offset == AGS_CHORUS_UTIL_TEST_OFFSET);
}

void
ags_chorus_util_test_set_offset()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_offset(&chorus_util,
			     AGS_CHORUS_UTIL_TEST_OFFSET);

  CU_ASSERT(chorus_util.offset == AGS_CHORUS_UTIL_TEST_OFFSET);
}

void
ags_chorus_util_test_get_note_256th_mode()
{
  AgsChorusUtil chorus_util = {0,};
  
  gboolean note_256th_mode;

  chorus_util.note_256th_mode = TRUE;

  note_256th_mode = ags_chorus_util_get_note_256th_mode(&chorus_util);

  CU_ASSERT(note_256th_mode == TRUE);
}

void
ags_chorus_util_test_set_note_256th_mode()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_note_256th_mode(&chorus_util,
				      TRUE);

  CU_ASSERT(chorus_util.note_256th_mode == TRUE);
}

void
ags_chorus_util_test_get_offset_256th()
{
  AgsChorusUtil chorus_util = {0,};
  
  guint offset_256th;

  chorus_util.offset_256th = AGS_CHORUS_UTIL_TEST_OFFSET_256TH;

  offset_256th = ags_chorus_util_get_offset_256th(&chorus_util);

  CU_ASSERT(offset_256th == AGS_CHORUS_UTIL_TEST_OFFSET_256TH);
}

void
ags_chorus_util_test_set_offset_256th()
{
  AgsChorusUtil chorus_util = {0,};

  ags_chorus_util_set_offset_256th(&chorus_util,
				   AGS_CHORUS_UTIL_TEST_OFFSET_256TH);

  CU_ASSERT(chorus_util.offset_256th == AGS_CHORUS_UTIL_TEST_OFFSET_256TH);
}

void
ags_chorus_util_test_compute_s8()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_SIGNED_8_BIT);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_SIGNED_8_BIT);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute_s8(chorus_util);
}

void
ags_chorus_util_test_compute_s16()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_SIGNED_16_BIT);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_SIGNED_16_BIT);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute_s16(chorus_util);
}

void
ags_chorus_util_test_compute_s24()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_SIGNED_24_BIT);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_SIGNED_24_BIT);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute_s24(chorus_util);
}

void
ags_chorus_util_test_compute_s32()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_SIGNED_32_BIT);

  chorus_util = ags_chorus_util_alloc();
  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_SIGNED_32_BIT);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute_s32(chorus_util);
}

void
ags_chorus_util_test_compute_s64()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_SIGNED_64_BIT);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_SIGNED_64_BIT);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute_s64(chorus_util);
}

void
ags_chorus_util_test_compute_float()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_FLOAT);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_FLOAT);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute_float(chorus_util);
}

void
ags_chorus_util_test_compute_double()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_DOUBLE);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_DOUBLE);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute_double(chorus_util);
}

void
ags_chorus_util_test_compute_complex()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_COMPLEX);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_COMPLEX);
  
  chorus_util->input_volume = 0.5;

  ags_chorus_util_compute_complex(chorus_util);
}

void
ags_chorus_util_test_compute()
{
  AgsChorusUtil *chorus_util;

  gpointer source;

  source = ags_stream_alloc(1024,
			    AGS_SOUNDCARD_SIGNED_16_BIT);

  chorus_util = ags_chorus_util_alloc();

  chorus_util->source = source;
  chorus_util->destination = source;

  ags_chorus_util_set_buffer_length(chorus_util,
				    1024);
  
  ags_chorus_util_set_format(chorus_util, AGS_SOUNDCARD_SIGNED_16_BIT);
  
  chorus_util->input_volume = 0.5;
  
  ags_chorus_util_compute(chorus_util);
}

int
main(int argc, char **argv)
{
  CU_pSuite pSuite = NULL;
  
  /* initialize the CUnit test registry */
  if(CUE_SUCCESS != CU_initialize_registry()){
    return CU_get_error();
  }

  /* add a suite to the registry */
  pSuite = CU_add_suite("AgsChorusUtilTest", ags_chorus_util_test_init_suite, ags_chorus_util_test_clean_suite);
  
  if(pSuite == NULL){
    CU_cleanup_registry();
    
    return CU_get_error();
  }

  /* add the tests to the suite */
  if((CU_add_test(pSuite, "test of AgsChorusUtil alloc", ags_chorus_util_test_alloc) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil copy", ags_chorus_util_test_copy) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil free", ags_chorus_util_test_free) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get source", ags_chorus_util_test_get_source) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set source", ags_chorus_util_test_set_source) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get source stride", ags_chorus_util_test_get_source_stride) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set source stride", ags_chorus_util_test_set_source_stride) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get destination", ags_chorus_util_test_get_destination) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set destination", ags_chorus_util_test_set_destination) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get destination stride", ags_chorus_util_test_get_destination_stride) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set destination stride", ags_chorus_util_test_set_destination_stride) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get buffer length", ags_chorus_util_test_get_buffer_length) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set buffer length", ags_chorus_util_test_set_buffer_length) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get format", ags_chorus_util_test_get_format) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set format", ags_chorus_util_test_set_format) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get samplerate", ags_chorus_util_test_get_samplerate) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set samplerate", ags_chorus_util_test_set_samplerate) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get offset", ags_chorus_util_test_get_offset) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set offset", ags_chorus_util_test_set_offset) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get base key", ags_chorus_util_test_get_base_key) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set base key", ags_chorus_util_test_set_base_key) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get input volume", ags_chorus_util_test_get_input_volume) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set input volume", ags_chorus_util_test_set_input_volume) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get output volume", ags_chorus_util_test_get_output_volume) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set outputt volume", ags_chorus_util_test_set_output_volume) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get LFO oscillator", ags_chorus_util_test_get_lfo_oscillator) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set LFO oscillator", ags_chorus_util_test_set_lfo_oscillator) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get LFO frequency", ags_chorus_util_test_get_lfo_frequency) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set LFO frequency", ags_chorus_util_test_set_lfo_frequency) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get depth", ags_chorus_util_test_get_depth) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set depth", ags_chorus_util_test_set_depth) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get mix", ags_chorus_util_test_get_mix) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set mix", ags_chorus_util_test_set_mix) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get delay", ags_chorus_util_test_get_delay) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set delay", ags_chorus_util_test_set_delay) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get note 256th mode", ags_chorus_util_test_get_note_256th_mode) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set note 256th mode", ags_chorus_util_test_set_note_256th_mode) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil get offset 256th", ags_chorus_util_test_get_offset_256th) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil set offset 256th", ags_chorus_util_test_set_offset_256th) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute s8", ags_chorus_util_test_compute_s8) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute s16", ags_chorus_util_test_compute_s16) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute s24", ags_chorus_util_test_compute_s24) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute s32", ags_chorus_util_test_compute_s32) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute s64", ags_chorus_util_test_compute_s64) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute float", ags_chorus_util_test_compute_float) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute double", ags_chorus_util_test_compute_double) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute complex", ags_chorus_util_test_compute_complex) == NULL) ||
     (CU_add_test(pSuite, "test of AgsChorusUtil compute", ags_chorus_util_test_compute) == NULL)){
    CU_cleanup_registry();
      
    return CU_get_error();
  }
  
  /* Run all tests using the CUnit Basic interface */
  CU_basic_set_mode(CU_BRM_VERBOSE);
  CU_basic_run_tests();
  
  CU_cleanup_registry();
  
  return(CU_get_error());
}
