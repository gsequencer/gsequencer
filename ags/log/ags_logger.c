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

#include <ags/log/ags_logger.h>

#include <ags/config.h>

#include <stdlib.h>

#if defined(__linux__)
#include <fcntl.h>
#elif defined(_WIN32)
#include <windows.h>
#elif defined(__APPLE__)
#include <Foundation/Foundation.h>

#include <fcntl.h>
#endif

#include <string.h>

#include <time.h>
#include <unistd.h>

#include <sys/time.h>

#include <ags/i18n.h>

static void ags_logger_class_init(AgsLoggerClass *logger);
static void ags_logger_init (AgsLogger *logger);
static void ags_logger_set_property(GObject *gobject,
				    guint prop_id,
				    const GValue *value,
				    GParamSpec *param_spec);
static void ags_logger_get_property(GObject *gobject,
				    guint prop_id,
				    GValue *value,
				    GParamSpec *param_spec);
static void ags_logger_finalize(GObject *gobject);

static gchar* ags_logger_get_prefix_date_and_time(AgsLogger *logger,
						  AgsLoggerSeverity severity);

/**
 * SECTION:ags_logger
 * @short_description: Logger
 * @title: AgsLogger
 * @section_id:
 * @include: ags/log/ags_logger.h
 *
 * The #AgsLogger.
 */

enum{
  PROP_0,
  PROP_FILENAME,
  PROP_SCOPE,
  PROP_LOG_LEVEL,
  PROP_PROGRAM_NAME,
  PROP_GTYPE_LOGGER,
  PROP_LOG,
};

static gpointer ags_logger_parent_class = NULL;

#if defined(__has_attribute)
#if __has_attribute(visibility)
#define AGS_HAVE_ATTRIBUTE_VISIBILITY 1
#endif
#endif

#if defined(AGS_HAVE_ATTRIBUTE_VISIBILITY)
__attribute__((visibility("default"))) AgsLogger *ags_logger = NULL;
#else
AgsLogger *ags_logger = NULL;
#endif

GType
ags_logger_get_type(void)
{
  static gsize g_define_type_id__static = 0;

  if(g_once_init_enter(&g_define_type_id__static)){
    GType ags_type_logger = 0;

    static const GTypeInfo ags_logger_info = {
      sizeof (AgsLoggerClass),
      NULL, /* base_init */
      NULL, /* base_finalize */
      (GClassInitFunc) ags_logger_class_init,
      NULL, /* class_finalize */
      NULL, /* class_data */
      sizeof (AgsLogger),
      0,    /* n_preallocs */
      (GInstanceInitFunc) ags_logger_init,
    };

    ags_type_logger = g_type_register_static(G_TYPE_OBJECT,
					     "AgsLogger",
					     &ags_logger_info,
					     0);

    g_once_init_leave(&g_define_type_id__static, ags_type_logger);
  }

  return(g_define_type_id__static);
}

void
ags_logger_class_init(AgsLoggerClass *logger)
{
  GObjectClass *gobject;
  
  GParamSpec *param_spec;

  ags_logger_parent_class = g_type_class_peek_parent(logger);

  /* GObjectClass */
  gobject = (GObjectClass *) logger;
  
  gobject->set_property = ags_logger_set_property;
  gobject->get_property = ags_logger_get_property;
  
  gobject->finalize = ags_logger_finalize;

  /* properties */
  /**
   * AgsLogger:filename:
   *
   * The assigned filename.
   * 
   * Since: 9.7.0
   */
  param_spec = g_param_spec_string("filename",
				   i18n_pspec("assigned filename"),
				   i18n_pspec("The filename of the log to use"),
				   NULL,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_FILENAME,
				  param_spec);
  
  /**
   * AgsLogger:scope:
   *
   * The assigned scope.
   * 
   * Since: 9.7.0
   */
  param_spec = g_param_spec_string("scope",
				   i18n_pspec("assigned scope"),
				   i18n_pspec("The scope of the log to use"),
				   NULL,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_SCOPE,
				  param_spec);

  /**
   * AgsLogger:log-level:
   *
   * The assigned log-level.
   * 
   * Since: 9.7.0
   */
  param_spec = g_param_spec_int("log-level",
				i18n_pspec("log level"),
				i18n_pspec("The logging level to use"),
				-1,
				G_MAXINT,
				AGS_LOGGER_DEFAULT_LOG_LEVEL,
				G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_LOG_LEVEL,
				  param_spec);
  
  /**
   * AgsLogger:program-name:
   *
   * The assigned program name.
   * 
   * Since: 9.7.0
   */
  param_spec = g_param_spec_string("program-name",
				   i18n_pspec("assigned program name"),
				   i18n_pspec("The program name to use with of the log"),
				   NULL,
				   G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_PROGRAM_NAME,
				  param_spec);

  /**
   * AgsLogger:gtype-logger:
   *
   * The assigned gtype logger.
   * 
   * Since: 9.7.0
   */
  param_spec = g_param_spec_gtype("gtype-logger",
				  i18n_pspec("logger type as GType"),
				  i18n_pspec("The logger type as GType"),
				  G_TYPE_NONE,
				  G_PARAM_READABLE | G_PARAM_WRITABLE);
  g_object_class_install_property(gobject,
				  PROP_GTYPE_LOGGER,
				  param_spec);
  
  /**
   * AgsLogger:log:
   *
   * The log buffer.
   * 
   * Since: 9.7.0
   */
  param_spec = g_param_spec_string("log",
				   i18n_pspec("log messages"),
				   i18n_pspec("The log messages as string"),
				   NULL,
				   G_PARAM_READABLE);
  g_object_class_install_property(gobject,
				  PROP_LOG,
				  param_spec);
}

void
ags_logger_init(AgsLogger *logger)
{
  AgsLogger *generic_logger;
  
  logger->flags = 0;
  logger->targets = AGS_LOGGER_CONSOLE_LOG;

  /* create mutex */
  g_rec_mutex_init(&(logger->obj_mutex));
  
  logger->fd = -1;
  
  logger->filename = NULL;
  logger->scope = NULL;

  logger->log_level = AGS_LOGGER_DEFAULT_LOG_LEVEL;

  logger->program_name = NULL;

  logger->gtype_logger = G_TYPE_NONE;

  logger->log_formatter = NULL; //NOTE:JK: not used yet

  logger->offset = 0;
  logger->length = 0;
  
  logger->log = NULL;

  logger->application_log = NULL;
  logger->application_log_func = NULL;

  /* generic logger singleton */
  if(ags_logger != NULL){
    generic_logger = ags_logger_get_instance();
  
    ags_logger_set_flags(logger,
			 generic_logger->flags);
    
    ags_logger_set_targets(logger,
			   generic_logger->targets);

    g_object_set(logger,
		 "program-name", generic_logger->program_name,
		 NULL);

    ags_logger_set_filename(logger,
			    generic_logger->filename);
  }
}

void
ags_logger_set_property(GObject *gobject,
			guint prop_id,
			const GValue *value,
			GParamSpec *param_spec)
{
  AgsLogger *logger;

  GRecMutex *logger_mutex;
  
  logger = AGS_LOGGER(gobject);

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);
  
  switch(prop_id){
  case PROP_FILENAME:
    {
      gchar *filename;

      filename = g_value_get_string(value);

      g_rec_mutex_lock(logger_mutex);

      if(logger->filename == filename){
	g_rec_mutex_unlock(logger_mutex);
	
	return;
      }

      if(logger->fd != -1){
	close(logger->fd);
      }

      g_free(logger->filename);

      logger->filename = g_strdup(filename);

      logger->fd = open(logger->filename,
			(O_WRONLY | O_CREAT | O_APPEND),
			0644);
      
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_SCOPE:
    {
      gchar *scope;

      scope = g_value_get_string(value);

      g_rec_mutex_lock(logger_mutex);

      if(logger->scope == scope){
	g_rec_mutex_unlock(logger_mutex);
	
	return;
      }
      
      g_free(logger->scope);

      logger->scope = g_strdup(scope);
      
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_LOG_LEVEL:
    {
      gint log_level;
      
      log_level = g_value_get_int(value);

      g_rec_mutex_lock(logger_mutex);
      
      if(log_level == logger->log_level){  
	g_rec_mutex_unlock(logger_mutex);

	return;
      }

      logger->log_level = log_level;
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_GTYPE_LOGGER:
    {
      GType gtype_logger;
      
      gtype_logger = g_value_get_gtype(value);

      g_rec_mutex_lock(logger_mutex);
      
      if(gtype_logger == logger->gtype_logger){  
	g_rec_mutex_unlock(logger_mutex);

	return;
      }

      logger->gtype_logger = gtype_logger;
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_PROGRAM_NAME:
    {
      gchar *program_name;

      program_name = g_value_get_string(value);

      g_rec_mutex_lock(logger_mutex);

      if(logger->program_name == program_name){
	g_rec_mutex_unlock(logger_mutex);
	
	return;
      }
      
      g_free(logger->program_name);

      logger->program_name = g_strdup(program_name);
      
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_logger_get_property(GObject *gobject,
			guint prop_id,
			GValue *value,
			GParamSpec *param_spec)
{
  AgsLogger *logger;

  GRecMutex *logger_mutex;
  
  logger = AGS_LOGGER(gobject);

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);

  switch(prop_id){
  case PROP_FILENAME:
    {
      g_rec_mutex_lock(logger_mutex);

      g_value_set_string(value, logger->filename);
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_SCOPE:
    {
      g_rec_mutex_lock(logger_mutex);

      g_value_set_string(value, logger->scope);
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_LOG_LEVEL:
    {
      g_rec_mutex_lock(logger_mutex);

      g_value_set_int(value, logger->log_level);
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_PROGRAM_NAME:
    {
      g_rec_mutex_lock(logger_mutex);

      g_value_set_string(value, logger->program_name);
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_GTYPE_LOGGER:
    {
      g_rec_mutex_lock(logger_mutex);

      g_value_set_gtype(value, logger->gtype_logger);
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  case PROP_LOG:
    {
      g_rec_mutex_lock(logger_mutex);

      g_value_set_string(value, logger->log);
  
      g_rec_mutex_unlock(logger_mutex);
    }
    break;
  default:
    G_OBJECT_WARN_INVALID_PROPERTY_ID(gobject, prop_id, param_spec);
    break;
  }
}

void
ags_logger_finalize(GObject *gobject)
{
  AgsLogger *logger;

  logger = AGS_LOGGER(gobject);

  if(logger->fd != -1){
    close(logger->fd);
  }
  
  g_free(logger->filename);
  g_free(logger->scope);

  g_free(logger->program_name);
  
  if(logger->log_formatter != NULL){
    g_object_unref(logger->log_formatter);
  }
  
  /* free messages and list */
  g_free(logger->log);
  
  if(logger == ags_logger){
    ags_logger = NULL;
  }
  
  /* call parent */
  G_OBJECT_CLASS(ags_logger_parent_class)->finalize(gobject);
}

gchar*
ags_logger_get_prefix_date_and_time(AgsLogger *logger,
				    AgsLoggerSeverity severity)
{
  struct timeval tv = {0,};
  struct tm tm_info = {0,};

  gchar *str;
  gchar *severity_str;
  
  gchar date_buf[64];
  gchar prefix_buf[64];

  static const gchar *message_str = "Message";
  static const gchar *info_str = "Info";
  static const gchar *warning_str = "Warning";
  static const gchar *critical_str = "Critical";
  static const gchar *error_str = "Error";

  /* get prefix string */
  gettimeofday(&tv, NULL);

  localtime_r(&tv.tv_sec, &tm_info);

  strftime(date_buf, sizeof(date_buf), "%H:%M:%S", &tm_info);

  severity_str = message_str;

  if(severity == AGS_LOGGER_INFO){
    severity_str = info_str;
  }else if(severity == AGS_LOGGER_WARNING){
    severity_str = warning_str;
  }else if(severity == AGS_LOGGER_CRITICAL){
    severity_str = critical_str;
  }else if(severity == AGS_LOGGER_ERROR){
    severity_str = error_str;
  }
  
  snprintf(prefix_buf, sizeof(prefix_buf), "** %s: %s.%03ld: ", severity_str, &(date_buf[0]), (long) tv.tv_usec / 1000);

  str = g_strdup(prefix_buf);
  
  return(str);
}

/**
 * ags_logger_test_flags:
 * @logger: the #AgsLogger
 * @flags: the flags
 *
 * Test @flags to be set on @logger.
 * 
 * Returns: %TRUE if flags are set, else %FALSE
 *
 * Since: 9.7.0
 */
gboolean
ags_logger_test_flags(AgsLogger *logger, AgsLoggerFlags flags)
{
  gboolean retval;  
  
  GRecMutex *logger_mutex;

  if(!AGS_IS_LOGGER(logger)){
    return(FALSE);
  }

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);
    
  /* test */
  g_rec_mutex_lock(logger_mutex);

  retval = ((flags & (logger->flags)) != 0) ? TRUE: FALSE;
  
  g_rec_mutex_unlock(logger_mutex);

  return(retval);
}

/**
 * ags_logger_set_flags:
 * @logger: the #AgsLogger
 * @flags: see enum AgsLoggerFlags
 *
 * Enable a feature of #AgsLogger.
 *
 * Since: 9.7.0
 */
void
ags_logger_set_flags(AgsLogger *logger, AgsLoggerFlags flags)
{
  GRecMutex *logger_mutex;

  if(!AGS_IS_LOGGER(logger)){
    return;
  }

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);

  /* set flags */
  g_rec_mutex_lock(logger_mutex);

  logger->flags = (logger->flags) | flags;
  
  g_rec_mutex_unlock(logger_mutex);
}
    
/**
 * ags_logger_unset_flags:
 * @logger: the #AgsLogger
 * @flags: see enum AgsLoggerFlags
 *
 * Disable a feature of AgsLogger.
 *
 * Since: 9.7.0
 */
void
ags_logger_unset_flags(AgsLogger *logger, AgsLoggerFlags flags)
{
  GRecMutex *logger_mutex;

  if(!AGS_IS_LOGGER(logger)){
    return;
  }

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);

  /* unset flags */
  g_rec_mutex_lock(logger_mutex);

  logger->flags = (logger->flags) & (~flags);
  
  g_rec_mutex_unlock(logger_mutex);
}

/**
 * ags_logger_test_targets:
 * @logger: the #AgsLogger
 * @targets: the targets
 *
 * Test @targets to be set on @logger.
 * 
 * Returns: %TRUE if targets are set, else %FALSE
 *
 * Since: 9.7.0
 */
gboolean
ags_logger_test_targets(AgsLogger *logger, AgsLoggerTargets targets)
{
  gboolean retval;  
  
  GRecMutex *logger_mutex;

  if(!AGS_IS_LOGGER(logger)){
    return(FALSE);
  }

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);
    
  /* test */
  g_rec_mutex_lock(logger_mutex);

  retval = ((targets & (logger->targets)) != 0) ? TRUE: FALSE;
  
  g_rec_mutex_unlock(logger_mutex);

  return(retval);
}

/**
 * ags_logger_set_targets:
 * @logger: the #AgsLogger
 * @targets: see enum AgsLoggerTargets
 *
 * Enable a feature of #AgsLogger.
 *
 * Since: 9.7.0
 */
void
ags_logger_set_targets(AgsLogger *logger, AgsLoggerTargets targets)
{
  GRecMutex *logger_mutex;

  if(!AGS_IS_LOGGER(logger)){
    return;
  }

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);

  /* set targets */
  g_rec_mutex_lock(logger_mutex);

  logger->targets = (logger->targets) | targets;
  
  g_rec_mutex_unlock(logger_mutex);
}
    
/**
 * ags_logger_unset_targets:
 * @logger: the #AgsLogger
 * @targets: see enum AgsLoggerTargets
 *
 * Disable a feature of AgsLogger.
 *
 * Since: 9.7.0
 */
void
ags_logger_unset_targets(AgsLogger *logger, AgsLoggerTargets targets)
{
  GRecMutex *logger_mutex;

  if(!AGS_IS_LOGGER(logger)){
    return;
  }

  /* get logger mutex */
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);

  /* unset targets */
  g_rec_mutex_lock(logger_mutex);

  logger->targets = (logger->targets) & (~targets);
  
  g_rec_mutex_unlock(logger_mutex);
}

/**
 * ags_logger_set_filename:
 * @logger: the #AgsLogger
 * @filename: the filename
 *
 * Set @filename of #AgsLogger.
 *
 * Since: 9.7.1
 */
void
ags_logger_set_filename(AgsLogger *logger,
			gchar *filename)
{
  if(!AGS_IS_LOGGER(logger)){
    return;
  }
  
  g_object_set(logger,
	       "filename", filename,
	       NULL);
}

/**
 * ags_logger_get_log:
 * @logger: the #AgsLogger
 * @current_length: (out): return location of current length
 *
 * Get log of #AgsLogger.
 *
 * Since: 9.7.1
 */
gchar*
ags_logger_get_log(AgsLogger *logger,
		   gint64 *current_length)
{
  gchar *log;
  
  if(!AGS_IS_LOGGER(logger)){
    if(current_length != NULL){
      current_length[0] = 0;
    }
    
    return(NULL);
  }

  log = NULL;
  
  g_object_get(logger,
	       "log", &log,
	       NULL);

  if(current_length != NULL){
    current_length[0] = logger->offset;
  }

  return(log);
}
    
/**
 * ags_logger_message:
 * @logger: the #AgsLogger
 * @message: the message string
 *
 * Log @message.
 *
 * Since: 9.7.0
 */
void
ags_logger_message(AgsLogger *logger,
		   gchar *message)
{
  g_return_if_fail(AGS_IS_LOGGER(logger));
  g_return_if_fail(message != NULL);
  
  ags_logger_log(logger,
		 AGS_LOGGER_GENERIC_SCOPE,
		 AGS_LOGGER_MESSAGE,
		 message);
}

/**
 * ags_logger_info:
 * @logger: the #AgsLogger
 * @message: the message string
 *
 * Log @message.
 *
 * Since: 9.7.0
 */
void
ags_logger_info(AgsLogger *logger,
		gchar *message)
{
  g_return_if_fail(AGS_IS_LOGGER(logger));
  g_return_if_fail(message != NULL);
  
  ags_logger_log(logger,
		 AGS_LOGGER_GENERIC_SCOPE,
		 AGS_LOGGER_INFO,
		 message);
}

/**
 * ags_logger_warning:
 * @logger: the #AgsLogger
 * @message: the message string
 *
 * Log @message.
 *
 * Since: 9.7.0
 */
void
ags_logger_warning(AgsLogger *logger,
		   gchar *message)
{
  g_return_if_fail(AGS_IS_LOGGER(logger));
  g_return_if_fail(message != NULL);
  
  ags_logger_log(logger,
		 AGS_LOGGER_GENERIC_SCOPE,
		 AGS_LOGGER_WARNING,
		 message);
}

/**
 * ags_logger_critical:
 * @logger: the #AgsLogger
 * @message: the message string
 *
 * Log @message.
 *
 * Since: 9.7.0
 */
void
ags_logger_critical(AgsLogger *logger,
		    gchar *message)
{
  g_return_if_fail(AGS_IS_LOGGER(logger));
  g_return_if_fail(message != NULL);
  
  ags_logger_log(logger,
		 AGS_LOGGER_GENERIC_SCOPE,
		 AGS_LOGGER_CRITICAL,
		 message);
}

/**
 * ags_logger_error:
 * @logger: the #AgsLogger
 * @message: the message string
 *
 * Log @message.
 *
 * Since: 9.7.0
 */
void
ags_logger_error(AgsLogger *logger,
		 gchar *message)
{
  g_return_if_fail(AGS_IS_LOGGER(logger));
  g_return_if_fail(message != NULL);
  
  ags_logger_log(logger,
		 AGS_LOGGER_GENERIC_SCOPE,
		 AGS_LOGGER_ERROR,
		 message);
}

/**
 * ags_logger_log:
 * @logger: the #AgsLogger
 * @scope: the scope
 * @severity: the severity
 * @message: the message string
 *
 * Log @message.
 *
 * Since: 9.7.0
 */
void
ags_logger_log(AgsLogger *logger,
	       gchar *scope,
	       AgsLoggerSeverity severity,
	       gchar *message)
{
  gchar *str;
  gchar *prefix_str;
  
  gint64 message_length;
  gint64 prev_length;
  gint64 prefix_length;

  gboolean short_message;
  
  GRecMutex *logger_mutex;

  static const gchar *short_buf = "...\n";

  g_return_if_fail(AGS_IS_LOGGER(logger));
  g_return_if_fail(message != NULL);
  
  logger_mutex = AGS_LOGGER_GET_OBJ_MUTEX(logger);

  /* open file if not yet opened */
  if(ags_logger_test_targets(logger, AGS_LOGGER_FILE_LOG)){
    if(logger->fd == -1 &&
       logger->filename != NULL){
      logger->fd = open(logger->filename,
			(O_WRONLY | O_CREAT | O_APPEND),
			0644);
    }
  }
  
  /* check message length */
  message_length = strlen(message);

  short_message = FALSE;
  
  if(message_length > AGS_LOGGER_MAXIMUM_MESSAGE_LENGTH){
    message_length > AGS_LOGGER_MAXIMUM_MESSAGE_LENGTH - 4;
    
    short_message = TRUE;
  }

  /* get prefix string */
  prefix_str = ags_logger_get_prefix_date_and_time(logger,
						   AGS_LOGGER_MESSAGE);
  
  prefix_length = strlen(prefix_str);

  /* lock */
  g_rec_mutex_lock(logger_mutex);

  /* memory log */
  if(ags_logger_test_targets(logger, AGS_LOGGER_MEMORY_LOG)){
    prev_length = logger->length;
  
    if(logger->offset + message_length + prefix_length + 2 >= logger->length){
      logger->length += AGS_LOGGER_LOG_MESSAGE_CHUNK_LENGTH;

      if(logger->log == NULL){
	logger->log = (gchar *) g_malloc(logger->length * sizeof(gchar));

	memset(logger->log, 0, logger->length * sizeof(gchar));
      }else{
	logger->log = (gchar *) g_realloc(logger->log,
					  logger->length * sizeof(gchar));
	
	memset(logger->log + prev_length, 0, sizeof(AGS_LOGGER_LOG_MESSAGE_CHUNK_LENGTH));
      }
    }
  
    memcpy(logger->log + logger->offset, prefix_str, prefix_length * sizeof(gchar));

    logger->offset += prefix_length;
  
    memcpy(logger->log + logger->offset, message, message_length * sizeof(gchar));

    logger->offset += message_length;

    logger->log[logger->offset] = '\n';
  
    logger->offset += 1;
  
    if(short_message){
      memcpy(logger->log + logger->offset, short_buf, 4 * sizeof(gchar));

      logger->offset += 4;
    }
    
    logger->log[logger->offset] = '\0';
  }

  /* system log */
  if(ags_logger_test_targets(logger, AGS_LOGGER_SYSTEM_LOG)){
#if defined(__APPLE__)
    if(!short_message){
      NSLog(@"%.*s", message_length, message);
    }else{
      NSLog(@"%.*s...", message_length, message);
    }
#endif
  }

  /* file log */
  if(logger->fd != -1 &&
     ags_logger_test_targets(logger, AGS_LOGGER_FILE_LOG)){
    write(logger->fd, prefix_str, prefix_length * sizeof(gchar));

    write(logger->fd, message, message_length * sizeof(gchar));

    write(logger->fd, "\n", sizeof(gchar));

    if(short_message){
      write(logger->fd, short_buf, 4 * sizeof(gchar));
    }
  }

  /* application log */
  if(ags_logger_test_targets(logger, AGS_LOGGER_APPLICATION_LOG)){
    if(logger->application_log_func != NULL &&
       !g_ascii_strncasecmp(scope, AGS_LOGGER_APPLICATION_SCOPE, strlen(AGS_LOGGER_APPLICATION_SCOPE))){
      str = NULL;
      
      if(!short_message){
	str = g_strdup_printf("%s%s",
			      prefix_str,
			      message);
      }else{
	str = g_strdup_printf("%s%.*s...",
			      prefix_str,
			      message_length,
			      message);
      }
      
      logger->application_log_func(logger->application_log,
				   str);

      g_free(str);
    }
  }

  /* console log */
  if(ags_logger_test_targets(logger, AGS_LOGGER_CONSOLE_LOG)){
    if(ags_logger_test_flags(logger, AGS_LOGGER_IS_PROGRAM_LOGGER) &&
       ags_logger_test_flags(logger, AGS_LOGGER_IS_GTYPE_LOGGER)){
      g_message("%s - %s: %.*s",
		logger->program_name,
		g_type_name(logger->gtype_logger),
		message_length,
		message);
    }else if(ags_logger_test_flags(logger, AGS_LOGGER_IS_PROGRAM_LOGGER)){
      g_message("%s: %.*s",
		logger->program_name,
		message_length,
		message);
    }else if(ags_logger_test_flags(logger, AGS_LOGGER_IS_GTYPE_LOGGER)){
      g_message("%s: %.*s",
		g_type_name(logger->gtype_logger),
		message_length,
		message);
    }else{
      g_message("%.*s",
		message_length,
		message);
    }
  }

  /* unlock */
  g_rec_mutex_unlock(logger_mutex);
}

/**
 * ags_logger_flog:
 * @logger: the #AgsLogger
 * @scope: the scope
 * @severity: the severity
 * @format_message: the message string with format
 * @...: format args
 *
 * Formatted log @format_message.
 *
 * Since: 9.7.0
 */
void
ags_logger_flog(AgsLogger *logger,
		gchar *scope,
		AgsLoggerSeverity severity,
		gchar *format_message, ...)
{
  gchar *message;

  va_list args;

  g_return_if_fail(AGS_IS_LOGGER(logger));
  g_return_if_fail(format_message != NULL);

  va_start(args, format_message);

  message = g_strdup_vprintf(format_message,
			     args);

  va_end(args);

  ags_logger_log(logger,
		 scope,
		 severity,
		 message);
  
  g_free(message);
}

/**
 * ags_logger_get_instance:
 * 
 * Get your loggerging instance.
 *
 * Returns: (transfer none): the #AgsLogger instance
 *
 * Since: 9.7.0
 */
AgsLogger*
ags_logger_get_instance()
{
  gchar *program_name;
  
  static GMutex mutex = {0,};

  g_mutex_lock(&mutex);
  
  if(ags_logger == NULL){
    program_name = NULL;

#if defined(__linux__)
    program_name = NULL; // program_invocation_short_name
#elif defined(_WIN32)
    static char path[MAX_PATH];
    
    DWORD length = GetModuleFileNameA(NULL, path, MAX_PATH);

    if(length > 0 &&
       length != MAX_PATH){
      program_name = strrchr(path, '\\');

      program_name = (program_name != NULL) ? program_name + 1: path;
    }
#elif defined(__APPLE__)
    program_name = getprogname();
#endif
    
    ags_logger = ags_logger_new(NULL,
				AGS_LOGGER_GENERIC_SCOPE,
				program_name,
				G_TYPE_NONE);
  }

  g_mutex_unlock(&mutex);

  return(ags_logger);
}

/**
 * ags_logger_new:
 * @filename: the filename to log to, if %NULL defaults to singleton
 * @scope: the scope to use for logging
 * @program_name: the program name, if %NULL defaults to singleton
 * @gtype_logger: the GType to use for logging
 *
 * Instantiate a new #AgsLogger.
 *
 * Returns: the new instance
 *
 * Since: 9.7.0
 */
AgsLogger*
ags_logger_new(gchar *filename,
	       gchar *scope,
	       gchar *program_name,
	       GType gtype_logger)
{
  AgsLogger *logger;
  
  logger = g_object_new(AGS_TYPE_LOGGER,
			"scope", scope,
			"gtype-logger", gtype_logger,
			NULL);

  if(filename != NULL){
    g_object_set(logger,
		 "filename", filename,
		 NULL);
  }

  if(program_name != NULL){
    g_object_set(logger,
		 "program-name", program_name,
		 NULL);
  }
		 
  return(logger);
}
