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

#ifndef __AGS_LOGGER_H__
#define __AGS_LOGGER_H__

#include <glib.h>
#include <glib-object.h>

#include <stdarg.h>
#include <stdio.h>

G_BEGIN_DECLS

#define AGS_TYPE_LOGGER                (ags_logger_get_type())
#define AGS_LOGGER(obj)                (G_TYPE_CHECK_INSTANCE_CAST((obj), AGS_TYPE_LOGGER, AgsLogger))
#define AGS_LOGGER_CLASS(class)        (G_TYPE_CHECK_CLASS_CAST((class), AGS_TYPE_LOGGER, AgsLoggerClass))
#define AGS_IS_LOGGER(obj)             (G_TYPE_CHECK_INSTANCE_TYPE ((obj), AGS_TYPE_LOGGER))
#define AGS_IS_LOGGER_CLASS(class)     (G_TYPE_CHECK_CLASS_TYPE ((class), AGS_TYPE_LOGGER))
#define AGS_LOGGER_GET_CLASS(obj)      (G_TYPE_INSTANCE_GET_CLASS (obj, AGS_TYPE_LOGGER, AgsLoggerClass))

#define AGS_LOGGER_GET_OBJ_MUTEX(obj) (&(((AgsLogger *) obj)->obj_mutex))

#define AGS_LOGGER_DEFAULT_LOG_LEVEL (5)

#define AGS_LOGGER_MAXIMUM_MESSAGE_LENGTH (16320)

#define AGS_LOGGER_GENERIC_SCOPE "generic"
#define AGS_LOGGER_APPLICATION_SCOPE "application"

#define AGS_LOGGER_ANSI_RESET   "\x1b[0m"
#define AGS_LOGGER_ANSI_BOLD    "\x1b[1m"
#define AGS_LOGGER_ANSI_GRAY    "\x1b[90m"
#define AGS_LOGGER_ANSI_CYAN    "\x1b[36m"
#define AGS_LOGGER_ANSI_GREEN   "\x1b[32m"
#define AGS_LOGGER_ANSI_YELLOW  "\x1b[33m"
#define AGS_LOGGER_ANSI_RED     "\x1b[31m"
#define AGS_LOGGER_ANSI_BG_RED  "\x1b[41;97m" // White text on Red background

#define AGS_LOGGER_LOG_MESSAGE_CHUNK_LENGTH (65536)

typedef void (*AgsApplicationLogFunc)(gpointer log, gchar *message);

typedef struct _AgsLogger AgsLogger;
typedef struct _AgsLoggerClass AgsLoggerClass;

typedef enum{
  AGS_LOGGER_USE_FORMATTER        = 1,
  AGS_LOGGER_USE_XTERM_COLORS     = 1 <<  1,
  AGS_LOGGER_USE_MARKUP           = 1 <<  2,
  AGS_LOGGER_IS_PROGRAM_LOGGER    = 1 <<  3,
  AGS_LOGGER_IS_GTYPE_LOGGER      = 1 <<  4,
}AgsLoggerFlags;

typedef enum{
  AGS_LOGGER_SYSTEM_LOG       = 1,
  AGS_LOGGER_FILE_LOG         = 1 <<  1,
  AGS_LOGGER_APPLICATION_LOG  = 1 <<  2,
  AGS_LOGGER_CONSOLE_LOG      = 1 <<  3,
  AGS_LOGGER_MEMORY_LOG       = 1 <<  4,
}AgsLoggerTargets;

typedef enum{
  AGS_LOGGER_MESSAGE,
  AGS_LOGGER_INFO,
  AGS_LOGGER_WARNING,
  AGS_LOGGER_CRITICAL,
  AGS_LOGGER_ERROR,
}AgsLoggerSeverity;

struct _AgsLogger
{
  GObject gobject;

  AgsLoggerFlags flags;
  AgsLoggerTargets targets;

  GRecMutex obj_mutex;

  int fd;
  
  gchar *filename;
  gchar *scope;
  
  gint log_level;

  gchar *program_name;
  
  GType gtype_logger;
  
  GObject *log_formatter;

  gchar current_message[16384];
  
  gint64 length;
  gint64 offset;
  
  gchar *log;

  gpointer application_log;
  AgsApplicationLogFunc application_log_func;
};

struct _AgsLoggerClass
{
  GObjectClass gobject;
};

GType ags_logger_get_type(void);

/* flags */
gboolean ags_logger_test_flags(AgsLogger *logger,
			      AgsLoggerFlags flags);
void ags_logger_set_flags(AgsLogger *logger,
			  AgsLoggerFlags flags);
void ags_logger_unset_flags(AgsLogger *logger,
			    AgsLoggerFlags flags);

/* targets */
gboolean ags_logger_test_targets(AgsLogger *logger,
				 AgsLoggerTargets targets);
void ags_logger_set_targets(AgsLogger *logger,
			    AgsLoggerTargets targets);
void ags_logger_unset_targets(AgsLogger *logger,
			      AgsLoggerTargets targets);

/* fields */
void ags_logger_set_filename(AgsLogger *logger,
			     gchar *filename);

gchar* ags_logger_get_log(AgsLogger *logger,
			  gint64 *current_length);

/* generic scope log */
void ags_logger_message(AgsLogger *logger,
			gchar *message);

void ags_logger_info(AgsLogger *logger,
		     gchar *message);

void ags_logger_warning(AgsLogger *logger,
			gchar *message);

void ags_logger_critical(AgsLogger *logger,
			 gchar *message);

void ags_logger_error(AgsLogger *logger,
		      gchar *message);

/* log and formatted log */
void ags_logger_log(AgsLogger *logger,
		    gchar *scope,
		    AgsLoggerSeverity severity,
		    gchar *message);

void ags_logger_flog(AgsLogger *logger,
		     gchar *scope,
		     AgsLoggerSeverity severity,
		     gchar *format_message, ...);

/* fields */

/* singleton */
AgsLogger* ags_logger_get_instance();

/* new instance */
AgsLogger* ags_logger_new(gchar *filename,
			  gchar *scope,
			  gchar *program_name,
			  GType gtype_logger);

G_END_DECLS

#endif /*__AGS_LOGGER_H__*/
