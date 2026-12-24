#Copyright (C) 2005-2026 Joel Kraehemann
# 
# Copying and distribution of this file, with or without modification,
# are permitted in any medium without royalty provided the copyright
# notice and this notice are preserved.  This file is offered as-is,
# without any warranty.

AUTOMAKE_OPTIONS = foreign

SUBDIRS = m4 po lib

AM_DISTCHECK_CONFIGURE_FLAGS = --enable-introspection --with-poppler --with-gtk-unix-print

ACLOCAL_AMFLAGS = -I m4 ${ACLOCAL_FLAGS}

DISTCLEANFILES =

# what flags you want to pass to the C compiler & linker
# AM_CPPFLAGS += -march=native -O3 -ftree-vectorize -ftree-slp-vectorize -ffast-math -ftree-vectorizer-verbose=2
CPPFLAGS = @CPPFLAGS@

if AGS_WITH_DEBUG
CPPFLAGS += -g
endif

CPPFLAGS += -DAGS_SRC_DIR=\"$(srcdir)\" -DAGS_DATA_DIR=\"$(datadir)\" -DAGS_DOC_DIR=\"$(docdir)\" -DPACKAGE_VERSION=\"$(PACKAGE_VERSION)\" -DAGS_REDUCE_RT_EVENTS=1

if WITH_W32API
CPPFLAGS += -D_WINSOCK_H
else
if WITH_OSXAPI
else
CPPFLAGS += -D_FORTIFY_SOURCE=2 -Wall -Wformat -Werror=format-security -Werror=return-type -Werror=uninitialized -Werror=maybe-uninitialized -Werror=missing-parameter-type -Werror=int-conversion -Werror=implicit-function-declaration
endif
endif

if WITH_LIBINSTPATCH
CPPFLAGS += -DAGS_WITH_LIBINSTPATCH=1
endif

CFLAGS =  @CFLAGS@
CXXFLAGS =  @CXXFLAGS@

CFLAGS += -include errno.h

if WITH_VST3
CXXFLAGS += -include cstdio -include limits
endif

LDFLAGS = @LDFLAGS@ $(LTLIBINTL)
LIBTOOL_DEPS = @LIBTOOL_DEPS@

PICFLAGS = @PICFLAGS@

if WITH_W32API
PICFLAGS += -shared -DDLL_EXPORT -DPIC
else
PICFLAGS += -shared -fPIC
endif

gsequencer_CFLAGS = @GSEQUENCER_CFLAGS@
gsequencer_CXXFLAGS = @GSEQUENCER_CXXFLAGS@
gsequencer_LDFLAGS = @GSEQUENCER_LDFLAGS@

midi2xml_CFLAGS = @MIDI2XML_CFLAGS@
midi2xml_CXXFLAGS = @MIDI2XML_CXXFLAGS@
midi2xml_LDFLAGS = @MIDI2XML_LDFLAGS@

gsequencer_audio_unit_test_CFLAGS = @GSEQUENCER_AUDIO_UNIT_TEST_CFLAGS@
gsequencer_audio_unit_test_CXXFLAGS = @GSEQUENCER_AUDIO_UNIT_TEST_CXXFLAGS@
gsequencer_audio_unit_test_LDFLAGS = @GSEQUENCER_AUDIO_UNIT_TEST_LDFLAGS@

libags_vst3_RELEASE_TYPE = @LIBAGS_VST3_RELEASE_TYPE@
libags_vst3_CPPFLAGS = @LIBAGS_VST3_CPPFLAGS@
libags_vst3_CXXFLAGS = @LIBAGS_VST3_CXXFLAGS@
libags_vst3_LDFLAGS = @LIBAGS_VST3_LDFLAGS@
libags_vst3_LIBDIR = @LIBAGS_VST3_LIBDIR@
libags_vst3_LIBS = @LIBAGS_VST3_LIBS@

libags_audio_unit_plugins_CPPFLAGS = @LIBAGS_AUDIO_UNIT_PLUGINS_CPPFLAGS@
libags_audio_unit_plugins_OBJCFLAGS = @LIBAGS_AUDIO_UNIT_PLUGINS_OBJCFLAGS@
libags_audio_unit_plugins_LDFLAGS = @LIBAGS_AUDIO_UNIT_PLUGINS_LDFLAGS@
libags_audio_unit_plugins_LIBDIR = @LIBAGS_AUDIO_UNIT_PLUGINS_LIBDIR@
libags_audio_unit_plugins_LIBS = @LIBAGS_AUDIO_UNIT_PLUGINS_LIBS@

if WITH_W32API
LDFLAGS += -no-undefined -L$(top_builddir)/lib -lgnu -L/usr/lib -luuid -Wl,-subsystem,windows

gsequencer_LDFLAGS += -L/usr/lib -luuid -Wl,-subsystem,windows

midi2xml_LDFLAGS += -L/usr/lib -luuid -Wl,-subsystem,windows
endif

# 
# TARGETS = gsequencer

localedir = $(datadir)/locale
DEFS = -DLOCALEDIR=\"$(localedir)\" @DEFS@

# this lists the binaries to produce, the (non-PHONY, binary) targets in
# the previous manual Makefile
lib_LTLIBRARIES = libags_log.la libags.la libags_thread.la libags_server.la

if WITH_VST3
lib_LTLIBRARIES += libags_vst.la 
endif

lib_LTLIBRARIES += libags_audio.la libags_gui.la

# lib_LTLIBRARIES += libgsequencer.la

bin_PROGRAMS = gsequencer midi2xml

if WITH_AUDIO_UNIT_PLUGINS
bin_PROGRAMS += gsequencer_audio_unit_test
endif

HTMLHELP_XSL = @HTMLHELP_XSL@
FO_XSL = @FO_XSL@

if AGS_WITH_PUBLIC_LIBGSEQUENCER
libgsequencerdir = $(libdir)
else
libgsequencerdir = $(libdir)/gsequencer
endif

GOBJECT_API_DOC = @GOBJECT_API_DOC@
GTK_API_DOC = @GTK_API_DOC@

LIBAGS_LOG_API_DOC = @LIBAGS_LOG_API_DOC@
LIBAGS_API_DOC = @LIBAGS_API_DOC@
LIBAGS_AUDIO_API_DOC = @LIBAGS_AUDIO_API_DOC@
LIBAGS_GUI_API_DOC = @LIBAGS_GUI_API_DOC@
LIBGSEQUENCER_API_DOC = @LIBGSEQUENCER_API_DOC@

LIBAGS_LOG_API_DIR = @LIBAGS_LOG_API_DIR@
LIBAGS_API_DIR = @LIBAGS_API_DIR@
LIBAGS_AUDIO_API_DIR = @LIBAGS_AUDIO_API_DIR@
LIBAGS_GUI_API_DIR = @LIBAGS_GUI_API_DIR@
LIBGSEQUENCER_API_DIR = @LIBGSEQUENCER_API_DIR@

libgsequencer_LTLIBRARIES = libgsequencer.la

EXTRA_DIST = config.rpath \
	COPYING.server \
	COPYING.docs \
	COPYING.stk-4.3 \
	ags/config.h.in \
	ags/ags_api_config.h.in \
	ags/gsequencer_macos_install_main.c \
	gtk-doc.make \
	gsequencer.share \
	aclocal.m4 \
	gsequencer.1 \
	README \
	ags_example.xml \
	fop-a4.xml \
	fop-letter.xml \
	midi2xml.1 \
	ags_check_system_unit_programs \
	ags_check_system_valgrind_unit_programs \
	ags_check_system_functional_programs \
	ags_check_system_functional_programs_ui \
	ags_check_system_valgrind_functional_programs \
	conf/ags-alsa.conf \
	conf/ags-oss.conf \
	conf/ags-jack.conf \
	conf/ags-pulse.conf \
	conf/ags-core-audio.conf \
	ags_authentication_test.xml \
	ags_business_group_test.xml \
	ags_certificate_test.xml \
	ags_password_store_test.xml \
	ags_functional_server_test_authentication.xml \
	ags_functional_server_test_password_store.xml \
	ags_functional_osc_xmlrpc_server_test_authentication.xml \
	ags_functional_osc_xmlrpc_server_test_password_store.xml \
	ags_functional_notation_edit_test.xml \
	ags_functional_audio_config_test.xml \
	pot_exclude.txt \
	m4/Makefile.am \
	m4/Makefile.in \
	patches/libags_audio_xml-with-vst.patch \
	po/POTFILES.in \
	po/POTFILES.in.in \
	po/gsequencer.pot-header \
	lib/Makefile.am \
	ags/i18n.h \
	ags/gettext.h \
	ags/lib/AUTHORS \
	ags/server/security/AUTHORS \
	ags/audio/AUTHORS \
	ags/app/ags_gsequencer.gresource.xml \
	ags/app/ui/ags_add_menu.ui \
	ags/app/ui/ags_edit_menu.ui \
	ags/app/ui/ags_machine_menu.ui \
	ags/app/ui/ags_meta_data_window.ui \
	ags/app/ui/ags_primary_menu.ui \
	ags/test/app/examples/ags-loop-000.xml \
	ags/test/app/examples/ags-loop-001.xml \
	ags/test/app/examples/ags-loop-002.xml \
	ags/test/app/examples/ags-loop-003.xml \
	ags/test/app/examples/ags-loop-004.xml \
	ags/test/app/examples/ags-loop-005.xml \
	ags/test/app/examples/ags-loop-006.xml \
	ags/test/app/examples/ags-loop-007.xml \
	ags/test/app/examples/ags-loop-008.xml \
	ags/test/app/examples/ags-loop-010.xml \
	docs/images/README \
	gsequencer.share/gsequencer/icons/README \
	gsequencer.share/gsequencer/images/README \
	gsequencer.share/gsequencer/scripts/download_all.command

EXTRA_DIST += \
	ags_license_header \
	ags_gsequencer_resource_header \
	license-notice-gnu-agpl-3-0+-c.txt \
	license-notice-gnu-fdl-1-3-xml.txt \
	license-notice-gnu-gpl-3-0+-c.txt \
	license-notice-gnu-gpl-3-0+-sym.txt \
	license-notice-gnu-agpl-3-0+-sym.txt \
	license-notice-permissive-xml.txt

EXTRA_DIST += \
	unit-system-tests.mk.am \
	unit-system-tests.mk.in \
	functional-system-tests.mk.am \
	functional-system-tests.mk.in

EXTRA_DIST += \
	docs/reference/libags-log/AgsLog.conf.in \
	docs/reference/libags-log/version.xml.in \
	docs/reference/libags-log/libags_log.types.in \
	docs/reference/libags-log/libags_log.interfaces.in \
	docs/reference/libags/Ags.conf.in \
	docs/reference/libags/version.xml.in \
	docs/reference/libags/libags.types.in \
	docs/reference/libags/libags.interfaces.in \
	docs/reference/libags-audio/AgsAudio.conf.in \
	docs/reference/libags-audio/version.xml.in \
	docs/reference/libags-audio/libags_audio.types.in \
	docs/reference/libags-audio/libags_audio.interfaces.in \
	docs/reference/libags-audio/libags_audio_libinstpatch_file.xml \
	docs/reference/libags-audio/libags_audio_libinstpatch_sf2.xml \
	docs/reference/libags-audio/libags_audio_libinstpatch_thread.xml \
	docs/reference/libags-audio/libags_audio_libinstpatch_fx.xml \
	docs/reference/libags-audio/libags_audio_libinstpatch_task.xml \
	docs/reference/libags-audio/libags_audio_vst3_plugin.xml \
	docs/reference/libags-audio/libags_audio_vst3_fx.xml \
	docs/reference/libags-audio/libags_audio_vst3_task.xml \
	docs/reference/libags-audio/libags_audio_audio_unit_plugin.xml \
	docs/reference/libags-audio/libags_audio_audio_unit_fx.xml \
	docs/reference/libags-audio/libags_audio_audio_unit_task.xml \
	docs/reference/libags-gui/AgsGui.conf.in \
	docs/reference/libags-gui/version.xml.in \
	docs/reference/libags-gui/libags_gui.types.in \
	docs/reference/libags-gui/libags_gui.interfaces.in \
	docs/reference/libgsequencer/version.xml.in \
	docs/reference/libgsequencer/libgsequencer.types.in \
	docs/reference/libgsequencer/libgsequencer.interfaces.in \
	docs/reference/libgsequencer/libgsequencer_libinstpatch_machine.xml \
	docs/reference/libgsequencer/libgsequencer_vst3_browser.xml \
	docs/reference/libgsequencer/libgsequencer_vst3_machine.xml \
	docs/reference/libgsequencer/libgsequencer_audio_unit_browser.xml \
	docs/reference/libgsequencer/libgsequencer_audio_unit_machine.xml \
	clean-gtk-doc.sh

EXTRA_DIST += \
	docs/reference/libags-gui/meson.build \
	docs/reference/libags-audio/meson.build \
	docs/reference/libgsequencer/meson.build \
	docs/reference/libags/meson.build \
	docs/reference/meson.build \
	ags/test/app/meson.build \
	ags/test/audio/meson.build \
	ags/test/plugin/meson.build \
	ags/test/thread/meson.build \
	ags/test/lib/meson.build \
	ags/test/object/meson.build \
	ags/test/meson.build \
	ags/test/server/meson.build \
	ags/test/file/meson.build \
	po/meson.build \
	ags/meson.build \
	listing_script.py \
	meson.build \
	meson_options.txt

EXTRA_DIST += \
	lv2/lv2plug.in/ns/lv2ext/lv2_programs.h

#EXTRA_DIST += \
#	lv2.lib/mda/EPiano-presets.ttl

EXTRA_DIST += \
	apple_script.sh \
	prepare-distribution.sh

man1_MANS = gsequencer.1 midi2xml.1

CLEANFILES = \
	functional-system-tests.mk \
	m4/Makefile \
	lib/Makefile \
	ags/object/ags_marshallers.list \
	ags/widget/ags_widget_marshallers.list \
	docs/listings/add_pattern.c \
	docs/listings/application_mutex.c \
	docs/listings/audio.c \
	docs/listings/audio_application_context.c \
	docs/listings/complete_example.c \
	docs/listings/config.c \
	docs/listings/effects_chorus_audio.c \
	docs/listings/effects_chorus_audio_run.c \
	docs/listings/effects_chorus_channel.c \
	docs/listings/effects_chorus_channel_run.c \
	docs/listings/effects_recall_container.c \
	docs/listings/file_property.c \
	docs/listings/file_read.c \
	docs/listings/file_write.c \
	docs/listings/find_port.c \
	docs/listings/fx_factory.c \
	docs/listings/linking_prerequisites.c \
	docs/listings/linking_safe.c \
	docs/listings/linking_unsafe.c \
	docs/listings/notation_clipboard.c \
	docs/listings/pcm_info.c \
	docs/listings/port.c \
	docs/listings/pull_thread.c \
	docs/listings/recycling.c \
	docs/listings/sequencer_buffer.c \
	docs/listings/start_thread.c \
	docs/listings/soundcard_buffer.c \
	docs/listings/thread_application_context.c \
	docs/listings/thread_obj_mutex.c \
	docs/listings/wave_concat.c \
	docs/reference/libags-log/AgsLog.conf \
	docs/reference/libags-log/libags_log-sections.txt \
	docs/reference/libags-log/libags_log.types \
	docs/reference/libags-log/libags_log.interfaces \
	docs/reference/libags/Ags.conf \
	docs/reference/libags/libags-sections.txt \
	docs/reference/libags/libags.types \
	docs/reference/libags/libags.interfaces \
	docs/reference/libags-audio/AgsAudio.conf \
	docs/reference/libags-audio/libags_audio-sections.txt \
	docs/reference/libags-audio/libags_audio.types \
	docs/reference/libags-audio/libags_audio.interfaces \
	docs/reference/libags-gui/AgsGui.conf \
	docs/reference/libags-gui/libags_gui-sections.txt \
	docs/reference/libags-gui/libags_gui.types \
	docs/reference/libags-gui/libags_gui.interfaces \
	docs/reference/libgsequencer/libgsequencer-sections.txt \
	docs/reference/libgsequencer/libgsequencer.types \
	docs/reference/libgsequencer/libgsequencer.interfaces

# gir - gobject introspection
INTROSPECTION_SCANNER = @INTROSPECTION_SCANNER@
INTROSPECTION_COMPILER = @INTROSPECTION_COMPILER@

INTROSPECTION_GIRS =
INTROSPECTION_SCANNER_ARGS = --add-include-path=$(top_srcdir) --add-include-path=$(top_builddir) -I$(top_srcdir) -I$(top_builddir) --warn-all
INTROSPECTION_COMPILER_ARGS = --includedir=$(top_srcdir) --includedir=$(top_builddir)

include $(top_srcdir)/introspection.mk

if HAVE_INTROSPECTION
introspection_sources = $(libags_log_la_SOURCES) $(libags_la_SOURCES) $(libags_thread_la_SOURCES) $(libags_server_la_SOURCES) $(libags_audio_la_SOURCES) $(libags_gui_la_SOURCES)

AgsLog-9.0.gir: libags_log.la
AgsLog_9_0_gir_INCLUDES = GObject-2.0
AgsLog_9_0_gir_C_INCLUDES = ags/libags-log.h
AgsLog_9_0_gir_CFLAGS = $(INCLUDES) $(GOBJECT_CFLAGS) $(LIBXML2_CFLAGS)
AgsLog_9_0_gir_LIBS = libags_log.la
AgsLog_9_0_gir_FILES = $(libags_log_la_HEADERS_0) $(libags_log_la_SOURCES)
AgsLog_9_0_gir_NAMESPACE = AgsLog
AgsLog_9_0_gir_VERSION = 9.0
AgsLog_9_0_gir_SCANNERFLAGS = --add-include-path=$(top_srcdir) --add-include-path=$(top_builddir) -I$(top_srcdir) -I$(top_builddir) --warn-all --include=GObject-2.0 --include=libxml2-2.0 --namespace=AgsLog --nsversion=9.0 --identifier-prefix=Ags --symbol-prefix=ags_ --output=$(top_builddir)/AgsLog-9.0.gir
INTROSPECTION_GIRS += AgsLog-9.0.gir

Ags-9.0.gir: libags.la libags_thread.la libags_server.la $(top_builddir)/AgsLog-9.0.gir
Ags_9_0_gir_INCLUDES = libxml2-2.0 GObject-2.0 Soup-3.0
Ags_9_0_gir_C_INCLUDES = ags/libags.h
Ags_9_0_gir_CFLAGS = $(INCLUDES) $(UUID_CFLAGS) $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(GIO_CFLAGS) $(LIBSOUP_CFLAGS)
Ags_9_0_gir_LIBS = libags.la libags_thread.la libags_server.la
Ags_9_0_gir_FILES = $(libags_la_HEADERS_0) $(libags_la_SOURCES) $(libags_thread_la_HEADERS_0) $(libags_thread_la_SOURCES) $(libags_server_la_HEADERS_0) $(libags_server_la_SOURCES)
Ags_9_0_gir_NAMESPACE = Ags
Ags_9_0_gir_VERSION = 9.0
Ags_9_0_gir_SCANNERFLAGS = --add-include-path=$(top_srcdir) --add-include-path=$(top_builddir) -I$(top_srcdir) -I$(top_builddir) --warn-all --include=Soup-3.0 --include=GObject-2.0 --include=libxml2-2.0 --namespace=Ags --nsversion=9.0 --identifier-prefix=Ags --symbol-prefix=ags_ --output=$(top_builddir)/Ags-9.0.gir
INTROSPECTION_GIRS += Ags-9.0.gir

AgsAudio-9.0.gir: libags_audio.la $(top_builddir)/Ags-9.0.gir $(top_builddir)/AgsLog-9.0.gir
AgsAudio_9_0_gir_INCLUDES = libxml2-2.0 GObject-2.0 Soup-3.0 Gst-1.0 GstBase-1.0 GstAudio-1.0 Ags-9.0
AgsAudio_9_0_gir_C_INCLUDES = ags/libags-audio.h
AgsAudio_9_0_gir_CFLAGS = $(INCLUDES) $(LIBASOUND2_CFLAGS) $(LIBDSSIALSACOMPAT_CFLAGS) $(LIBXML2_CFLAGS) $(SAMPLERATE_CFLAGS) $(SNDFILE_CFLAGS) $(FFTW_CFLAGS) $(LIBINSTPATCH_CFLAGS) $(GOBJECT_CFLAGS) $(JSON_GLIB_CFLAGS) $(LIBSOUP_CFLAGS) $(JACK_CFLAGS) $(PULSE_CFLAGS) $(GSTREAMER_CFLAGS)
AgsAudio_9_0_gir_LIBS = libags_audio.la
AgsAudio_9_0_gir_FILES = $(libags_audio_la_HEADERS_0) $(libags_audio_la_SOURCES)

AgsAudio_9_0_gir_NAMESPACE = AgsAudio
AgsAudio_9_0_gir_VERSION = 9.0
AgsAudio_9_0_gir_SCANNERFLAGS = --add-include-path=$(top_srcdir) --add-include-path=$(top_builddir) -I$(top_srcdir) -I$(top_builddir) --warn-all --include=Gst-1.0 --include=GstBase-1.0 --include=GstAudio-1.0 --include=Soup-3.0 --include=GObject-2.0 --include=libxml2-2.0 --include=Ags-9.0 --namespace=AgsAudio --nsversion=9.0 --identifier-prefix=Ags --symbol-prefix=ags_ --output=$(top_builddir)/AgsAudio-9.0.gir
INTROSPECTION_GIRS += AgsAudio-9.0.gir

AgsGui-9.0.gir: libags_gui.la
AgsGui_9_0_gir_INCLUDES = GObject-2.0 Gtk-4.0
AgsGui_9_0_gir_C_INCLUDES = ags/libags-gui.h
AgsGui_9_0_gir_CFLAGS = $(INCLUDES) $(GTK_CFLAGS) $(LIBXML2_CFLAGS)
AgsGui_9_0_gir_LIBS = libags_gui.la
AgsGui_9_0_gir_FILES = $(libags_gui_la_HEADERS_0) $(libags_gui_la_SOURCES)
AgsGui_9_0_gir_NAMESPACE = AgsGui
AgsGui_9_0_gir_VERSION = 9.0
AgsGui_9_0_gir_SCANNERFLAGS = --add-include-path=$(top_srcdir) --add-include-path=$(top_builddir) -I$(top_srcdir) -I$(top_builddir) --warn-all --include=Gtk-4.0 --include=libxml2-2.0 --namespace=AgsGui --nsversion=9.0 --identifier-prefix=Ags --symbol-prefix=ags_ --output=$(top_builddir)/AgsGui-9.0.gir
INTROSPECTION_GIRS += AgsGui-9.0.gir

girdir = $(datadir)/gir-1.0
gir_DATA = $(INTROSPECTION_GIRS)

typelibdir = $(libdir)/girepository-1.0
typelib_DATA = $(INTROSPECTION_GIRS:.gir=.typelib)

CLEANFILES += $(gir_DATA) $(typelib_DATA)
endif

# pkg-config
pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = libags_log.pc libags.pc libags_audio.pc libags_gui.pc

if AGS_WITH_PUBLIC_LIBGSEQUENCER
pkgconfig_DATA += libgsequencer.pc
endif

EXTRA_DIST += libags_log.pc.in libags.pc.in libags_audio.pc.in libags_gui.pc.in libgsequencer.pc.in

# desktop file
appdatadir = $(datadir)/applications
appdata_DATA = gsequencer.desktop

EXTRA_DIST += gsequencer.desktop.in

# MIME specification
EXTRA_DIST += application-x-gsequencer.xml \
	org.nongnu.gsequencer.gsequencer.appdata.xml

# clean
CLEANFILES += $(appdata_DATA) $(pkgconfig_DATA)

# extra
EXTRA_DIST += Doxyfile.in

EXTRA_DIST += \
	docs/reference/libags-log/git.mk \
	docs/reference/libags-log/gtk-doc.make \
	docs/reference/libags-log/Makefile.am \
	docs/reference/libags-log/Makefile.in

EXTRA_DIST += \
	docs/reference/libags-log/libags_log-overrides.txt \
	docs/reference/libags-log/libags_log.types \
	docs/reference/libags-log/libags_log.xml.in

EXTRA_DIST += \
	docs/reference/libags-log/git.mk \
	docs/reference/libags-log/gtk-doc.make \
	docs/reference/libags-log/Makefile.am \
	docs/reference/libags-log/Makefile.in

EXTRA_DIST += \
	docs/reference/libags/git.mk \
	docs/reference/libags/gtk-doc.make \
	docs/reference/libags/Makefile.am \
	docs/reference/libags/Makefile.in

EXTRA_DIST += \
	docs/reference/libags/libags-overrides.txt \
	docs/reference/libags/libags.types \
	docs/reference/libags/libags.xml.in

EXTRA_DIST += \
	docs/reference/libags-audio/git.mk \
	docs/reference/libags-audio/gtk-doc.make \
	docs/reference/libags-audio/Makefile.am \
	docs/reference/libags-audio/Makefile.in

EXTRA_DIST += \
	docs/reference/libags-audio/libags_audio-overrides.txt \
	docs/reference/libags-audio/libags_audio.types \
	docs/reference/libags-audio/libags_audio.xml.in

EXTRA_DIST += \
	docs/reference/libags-gui/git.mk \
	docs/reference/libags-gui/gtk-doc.make \
	docs/reference/libags-gui/Makefile.am \
	docs/reference/libags-gui/Makefile.in

EXTRA_DIST += \
	docs/reference/libags-gui/libags_gui-overrides.txt \
	docs/reference/libags-gui/libags_gui.types \
	docs/reference/libags-gui/libags_gui.xml.in

EXTRA_DIST += docs/reference/libgsequencer/git.mk \
	docs/reference/libgsequencer/gtk-doc.make \
	docs/reference/libgsequencer/Makefile.am \
	docs/reference/libgsequencer/Makefile.in

EXTRA_DIST += \
	docs/reference/libgsequencer/libgsequencer-overrides.txt \
	docs/reference/libgsequencer/libgsequencer.types \
	docs/reference/libgsequencer/libgsequencer.xml.in

# EXTRA_DIST += docs/reference/libgsequencer

# include
otherincludedir = $(includedir)/ags
nobase_include_HEADERS = $(libags_log_la_HEADERS_0) $(libags_la_HEADERS_0) $(libags_thread_la_HEADERS_0) $(libags_server_la_HEADERS_0) $(libags_audio_la_HEADERS_0) $(libags_vst_la_HEADERS_0) $(libags_gui_la_HEADERS_0)
# nobase_include_HEADERS += $(libgsequencer_la_HEADERS_0)

# doc
# docdir = $(datadir)/doc/gsequencer
doc_DATA = README

# documentation
manpages = \
	gsequencer.1.xml \
	midi2xml.1.xml

EXTRA_DIST += \
	docs/custom.css

userdoc = \
	docs/usersBook.xml \
	docs/appa.xml \
	docs/usersBook/appb.xml \
	docs/usersBook/chap1.xml \
	docs/usersBook/chap2.xml \
	docs/usersBook/chap3.xml \
	docs/usersBook/chap4.xml \
	docs/usersBook/preface.xml

devdoc = \
	docs/developersBook.xml \
	docs/developersBook/preface.xml \
	docs/developersBook/chap1.xml \
	docs/developersBook/chap2.xml \
	docs/developersBook/chap3.xml \
	docs/developersBook/chap4.xml \
	docs/developersBook/chap5.xml \
	docs/developersBook/chap6.xml \
	docs/developersBook/chap7.xml \
	docs/developersBook/chap8.xml \
	docs/developersBook/chap9.xml \
	docs/developersBook/chap10.xml \
	docs/developersBook/chap11.xml \
	docs/developersBook/chap12.xml \
	docs/developersBook/appb.xml

oscdoc = \
	docs/oscBook.xml \
	docs/oscBook/appb.xml \
	docs/oscBook/chap1.xml \
	docs/oscBook/chap2.xml \
	docs/oscBook/chap3.xml \
	docs/oscBook/chap4.xml \
	docs/oscBook/chap5.xml \
	docs/oscBook/chap6.xml \
	docs/oscBook/chap7.xml \
	docs/oscBook/chap8.xml \
	docs/oscBook/appb.xml

devdoclistings = \
	docs/listings/add_pattern.c.in \
	docs/listings/application_mutex.c.in \
	docs/listings/audio_application_context.c.in \
	docs/listings/audio.c.in \
	docs/listings/complete_example.c.in \
	docs/listings/config.c.in \
	docs/listings/effects_chorus_audio.c.in \
	docs/listings/effects_chorus_audio_run.c.in \
	docs/listings/effects_chorus_channel.c.in \
	docs/listings/effects_chorus_channel_run.c.in \
	docs/listings/effects_recall_container.c.in \
	docs/listings/file_property.c.in \
	docs/listings/file_read.c.in \
	docs/listings/file_write.c.in \
	docs/listings/find_port.c.in \
	docs/listings/fx_factory.c.in \
	docs/listings/linking_prerequisites.c.in \
	docs/listings/linking_safe.c.in \
	docs/listings/linking_unsafe.c.in \
	docs/listings/notation_clipboard.c.in \
	docs/listings/pcm_info.c.in \
	docs/listings/pull_thread.c.in \
	docs/listings/port.c.in \
	docs/listings/recycling.c.in \
	docs/listings/soundcard_buffer.c.in \
	docs/listings/start_thread.c.in \
	docs/listings/sequencer_buffer.c.in \
	docs/listings/thread_obj_mutex.c.in \
	docs/listings/thread_application_context.c.in \
	docs/listings/wave_concat.c.in

devdocimages = \
	docs/images/AGS_iterator.png \
	docs/images/AGS_recall_lifecycle.png \
	docs/images/AGS_super-threaded.png \
	docs/images/AGS_linking.png \
	docs/images/ags-threading.png

userdocimages = \
	docs/images/ags_audiorec.png \
	docs/images/ags_automation_edit.png \
	docs/images/ags_equalizer10.png \
	docs/images/ags_export_window.png \
	docs/images/ags_hybrid_fm_synth.png \
	docs/images/ags_hybrid_synth.png \
	docs/images/ags_stargazer_synth.png \
	docs/images/ags_quantum_synth.png \
	docs/images/ags_raven_synth.png \
	docs/images/ags_modular_synth.png \
	docs/images/ags_abyss_synth.png \
	docs/images/ags_machine_properties-input.png \
	docs/images/ags_machine_properties-resize_channels.png \
	docs/images/ags_navigation.png \
	docs/images/ags_notation_edit.png \
	docs/images/ags_audio_preferences.png \
	docs/images/ags_audio_connection_output_bulk.png \
	docs/images/ags_audio_connection_output_line.png \
	docs/images/ags_audio_connection_input_bulk.png \
	docs/images/ags_audio_connection_input_line.png \
	docs/images/ags_midi_dialog.png \
	docs/images/ags_midi_export_wizard_no1.png \
	docs/images/ags_midi_export_wizard_no2.png \
	docs/images/ags_midi_import_wizard_no1.png \
	docs/images/ags_midi_import_wizard_no2.png \
	docs/images/ags_midi_preferences.png \
	docs/images/ags_ffplayer.png \
	docs/images/ags_file_open_dialog.png \
	docs/images/ags_fm_synth.png \
	docs/images/ags_fm_syncsynth.png \
	docs/images/ags_ladspa_browser.png \
	docs/images/ags_machine_properties-link_input.png \
	docs/images/ags_matrix.png \
	docs/images/ags_panel.png \
	docs/images/ags_spectrometer.png \
	docs/images/ags_synth.png \
	docs/images/ags_syncsynth.png \
	docs/images/ags-toolbar.png \
	docs/images/ags_drum.png \
	docs/images/ags_generic_preferences.png \
	docs/images/ags_machine_properties-output.png \
	docs/images/ags_mixer.png \
	docs/images/ags_pitch_sampler.png \
	docs/images/ags_performance_preferences.png \
	docs/images/ags_server_preferences.png \
	docs/images/ags_machine_envelope_editor.png \
	docs/images/ags_machine_envelope_info.png \
	docs/images/ags_machine_envelope_pattern.png \
	docs/images/ags_move_notes_dialog.png \
	docs/images/ags_crop_notes_dialog.png \
	docs/images/ags_position_notation_cursor_dialog.png \
	docs/images/ags_position_automation_cursor_dialog.png \
	docs/images/ags_position_wave_cursor_dialog.png \
	docs/images/ags_select_notes_dialog.png \
	docs/images/ags_select_accelerations_dialog.png \
	docs/images/ags_select_buffers_dialog.png \
	docs/images/ags_ramp_accelerations_dialog.png \
	docs/images/ags_sf2_synth.png \
	docs/images/ags_sfz_synth.png \
	docs/images/ags_time_stretch_buffers_dialog.png \
	docs/images/ags-wave-toolbar.png \
	docs/images/ags_wave_edit.png

userdocadwaitaimages = \
	docs/images/adwaita/accessories-text-editor.png \
	docs/images/adwaita/edit-clear-all.png \
	docs/images/adwaita/edit-copy.png \
	docs/images/adwaita/edit-cut.png \
	docs/images/adwaita/edit-paste.png \
	docs/images/adwaita/edit-select-all.png \
	docs/images/adwaita/go-jump.png \
	docs/images/adwaita/media-playback-start.png \
	docs/images/adwaita/media-playback-stop.png \
	docs/images/adwaita/media-seek-backward.png \
	docs/images/adwaita/media-seek-forward.png \
	docs/images/adwaita/media-skip-backward.png \
	docs/images/adwaita/media-skip-forward.png \
	docs/images/adwaita/object-flip-vertical.png \
	docs/images/adwaita/system-run.png

EXTRA_DIST += $(manpages) $(userdoc) $(userdocimages) $(userdocadwaitaimages) $(devdoc) $(devdocimages) $(devdoclistings) $(oscdoc)

EXTRA_DIST += \
	ags/server/security/ags_authentication.dtd \
	ags/server/security/ags_business_group.dtd \
	ags/server/security/ags_certificate.dtd \
	ags/server/security/ags_password_store.dtd \
	ags/audio/midi/ags_midi_file.dtd \
	ags/audio/osc/ags_osc_file.dtd \
	ags/file/ags_file.dtd \
	ags/app/file/ags_simple_file.dtd \
	ags.xsl \
	ags-simple.xsl \
	ags/object/ags_marshallers.list.in \
	ags/widget/ags_widget_marshallers.list.in

# conditional objects


# libraries and gsequencer
libags_log_la_SOURCES = \
	ags/log/ags_logger.c
libags_log_la_HEADERS_0 = \
	ags/libags-log.h \
	ags/log/ags_logger.h

libags_la_SOURCES = \
	$(libags_c_sources) \
	$(libags_util_c_sources) \
	$(libags_object_c_sources) \
	$(libags_file_c_sources) \
	$(libags_file_task_c_sources)
libags_la_HEADERS_0 = \
	ags/libags.h \
	ags/libags-globals.h \
	$(libags_h_sources) \
	$(libags_util_h_sources) \
	$(libags_object_h_sources) \
	$(libags_file_h_sources) \
	$(libags_file_task_h_sources)

libags_thread_la_SOURCES = \
	$(libags_thread_c_sources) \
	$(libags_thread_task_c_sources)
libags_thread_la_HEADERS_0 = \
	$(libags_thread_h_sources) \
	$(libags_thread_task_h_sources)
libags_server_la_SOURCES = \
	$(libags_server_c_sources) \
	$(libags_server_security_c_sources) \
	$(libags_server_controller_c_sources)
libags_server_la_HEADERS_0 = \
	$(libags_server_h_sources) \
	$(libags_server_security_h_sources) \
	$(libags_server_controller_h_sources)

libags_audio_la_SOURCES = \
	$(libags_audio_c_sources) \
	$(libags_audio_thread_c_sources) \
	$(libags_audio_file_c_sources) \
	$(libags_audio_midi_c_sources) \
	$(libags_audio_osc_c_sources) \
	$(libags_audio_osc_controller_c_sources) \
	$(libags_audio_osc_xmlrpc_c_sources) \
	$(libags_audio_gstreamer_c_sources) \
	$(libags_audio_alsa_c_sources) \
	$(libags_audio_oss_c_sources) \
	$(libags_audio_jack_c_sources) \
	$(libags_audio_pulse_c_sources) \
	$(libags_audio_core_audio_c_sources) \
	$(libags_audio_audio_unit_c_sources) \
	$(libags_audio_wasapi_c_sources) \
	$(libags_audio_task_c_sources) \
	$(libags_audio_task_recall_c_sources) \
	$(libags_audio_recall_c_sources) \
	$(libags_audio_fx_c_sources) \
	$(libags_plugin_c_sources)
libags_audio_la_HEADERS_0 = \
	ags/libags-audio.h \
	ags/libags-audio-globals.h \
	$(libags_audio_h_sources) \
	$(libags_audio_thread_h_sources) \
	$(libags_audio_file_h_sources) \
	$(libags_audio_midi_h_sources) \
	$(libags_audio_osc_h_sources) \
	$(libags_audio_osc_controller_h_sources) \
	$(libags_audio_osc_xmlrpc_h_sources) \
	$(libags_audio_gstreamer_h_sources) \
	$(libags_audio_alsa_h_sources) \
	$(libags_audio_oss_h_sources) \
	$(libags_audio_jack_h_sources) \
	$(libags_audio_pulse_h_sources) \
	$(libags_audio_core_audio_h_sources) \
	$(libags_audio_audio_unit_h_sources) \
	$(libags_audio_wasapi_h_sources) \
	$(libags_audio_task_h_sources) \
	$(libags_audio_task_recall_h_sources) \
	$(libags_audio_recall_h_sources) \
	$(libags_audio_fx_h_sources) \
	$(libags_plugin_h_sources)

libags_gui_la_SOURCES = \
	$(libags_gui_c_sources)
libags_gui_la_HEADERS_0 = \
	ags/libags-gui.h \
	$(libags_gui_h_sources)

libgsequencer_la_HEADERS_0 = \
	$(libgsequencer_h_sources) \
	$(libgsequencer_osc_controller_h_sources) \
	$(libgsequencer_file_h_sources) \
	$(libgsequencer_task_h_sources) \
	$(libgsequencer_import_h_sources) \
	$(libgsequencer_export_h_sources) \
	$(libgsequencer_machine_h_sources) \
	$(libgsequencer_editor_h_sources)
libgsequencer_la_SOURCES = \
	$(libgsequencer_la_HEADERS_0) \
	$(libgsequencer_c_sources) \
	$(libgsequencer_osc_controller_c_sources) \
	$(libgsequencer_file_c_sources) \
	$(libgsequencer_task_c_sources) \
	$(libgsequencer_import_c_sources) \
	$(libgsequencer_export_c_sources) \
	$(libgsequencer_machine_c_sources) \
	$(libgsequencer_editor_c_sources)

libags_vst_la_SOURCES = 
libags_vst_la_HEADERS_0 =

if WITH_VST3
libags_vst_la_SOURCES += \
	$(libags_vst_c_sources)
libags_vst_la_HEADERS_0 += \
	ags/libags-vst.h \
	$(libags_vst_h_sources)
endif

defexecdir = $(libdir)
defexec_DATA =

# library libags-log
if WITH_OSXAPI
libags_log_la_CPPFLAGS = -x objective-c -framework Cocoa
else
libags_log_la_CPPFLAGS = -std=gnu11
endif

libags_log_la_CPPFLAGS += $(CPPFLAGS) $(LIBAGS_LOG_CPPFLAGS)

libags_log_la_CFLAGS =  $(PICFLAGS) $(CFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(UUID_CFLAGS) $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(GIO_CFLAGS) $(W32API_CFLAGS)
libags_log_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(UUID_CFLAGS) $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(GIO_CFLAGS) $(W32API_CFLAGS)
libags_log_la_LDFLAGS = $(LDFLAGS) -version-info 9:0:0 -pthread
libags_log_la_LIBADD = -lc -lm
libags_log_la_LDFLAGS += $(UUID_LIBS) $(LIBXML2_LIBS) $(GOBJECT_LIBS) $(GIO_LIBS) $(W32API_LIBS)

if WITH_W32API
libags_log_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libags_log.dll.a

libags_log_la_LDFLAGS += -Wl,--output-def,libags_log-$(DLL_VERSION).def

libags_log-$(DLL_VERSION).def: libags_log.la
defexec_DATA += libags_log-$(DLL_VERSION).def
else
if WITH_OSXAPI
libags_log_la_LDFLAGS += -Wl,-headerpad_max_install_names -Wl,-install_name,libags_log.dylib
else
libags_log_la_LDFLAGS += -Wl,-soname,libags_log.so
libags_log_la_LIBADD += -ldl
endif
endif

# library libags
if WITH_OSXAPI
libags_la_CPPFLAGS = -x objective-c -framework Cocoa
else
libags_la_CPPFLAGS = -std=gnu11
endif

libags_la_CPPFLAGS += $(CPPFLAGS) $(LIBAGS_CPPFLAGS)

libags_la_CFLAGS =  $(PICFLAGS) $(CFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(UUID_CFLAGS) $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(GIO_CFLAGS) $(W32API_CFLAGS)
libags_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(UUID_CFLAGS) $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(GIO_CFLAGS) $(W32API_CFLAGS)
libags_la_LDFLAGS = $(LDFLAGS) -version-info 9:0:0 -pthread
libags_la_LIBADD = libags_log.la -lm
libags_la_LDFLAGS += $(UUID_LIBS) $(LIBXML2_LIBS) $(GOBJECT_LIBS) $(GIO_LIBS) $(W32API_LIBS)

if WITH_W32API
libags_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libags.dll.a

libags_la_LDFLAGS += -Wl,--output-def,libags-$(DLL_VERSION).def

libags-$(DLL_VERSION).def: libags.la
defexec_DATA += libags-$(DLL_VERSION).def
else
if WITH_OSXAPI
libags_la_LDFLAGS += -Wl,-headerpad_max_install_names -Wl,-install_name,libags.dylib
else
libags_la_LDFLAGS += -Wl,-soname,libags.so
libags_la_LIBADD += -ldl -lcrypt
endif
endif

# library libags-thread
if WITH_OSXAPI
libags_thread_la_CPPFLAGS = -x objective-c -framework Cocoa
else
libags_thread_la_CPPFLAGS = -std=gnu11
endif

libags_thread_la_CPPFLAGS += $(CPPFLAGS) $(LIBAGS_THREAD_CPPFLAGS)

libags_thread_la_CFLAGS = $(PICFLAGS) $(CFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(W32API_CFLAGS)
libags_thread_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(W32API_CFLAGS)
libags_thread_la_LDFLAGS = $(LDFLAGS) -version-info 9:0:0 -pthread
libags_thread_la_LIBADD = libags.la libags_log.la -lm
libags_thread_la_LDFLAGS += $(LIBXML2_LIBS) $(GOBJECT_LIBS) $(W32API_LIBS)

if WITH_W32API
libags_thread_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libags_thread.dll.a

libags_thread_la_LDFLAGS += -Wl,--output-def,libags_thread-$(DLL_VERSION).def

libags_thread-$(DLL_VERSION).def: libags_thread.la
defexec_DATA += libags_thread-$(DLL_VERSION).def
else
if WITH_OSXAPI
libags_thread_la_LDFLAGS += -Wl,-headerpad_max_install_names -Wl,-install_name,libags_thread.dylib
else
libags_thread_la_LDFLAGS += -Wl,-soname,libags_thread.so
libags_thread_la_LIBADD += -ldl -lcrypt
endif
endif

# library libags-server
if WITH_OSXAPI
libags_server_la_CPPFLAGS = -x objective-c -framework Cocoa
else
libags_server_la_CPPFLAGS = -std=gnu11
endif

libags_server_la_CPPFLAGS += $(CPPFLAGS) $(LIBAGS_SERVER_CPPFLAGS)

libags_server_la_CFLAGS = $(PICFLAGS) $(CFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(LIBSOUP_CFLAGS) $(W32API_CFLAGS)
libags_server_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(LIBXML2_CFLAGS) $(GOBJECT_CFLAGS) $(LIBSOUP_CFLAGS) $(W32API_CFLAGS)
libags_server_la_LDFLAGS = $(LDFLAGS) -version-info 9:0:0 -pthread
libags_server_la_LIBADD = -lm libags_thread.la libags.la libags_log.la
libags_server_la_LDFLAGS += $(LIBXML2_LIBS) $(GOBJECT_LIBS) $(LIBSOUP_LIBS) $(W32API_LIBS)

if WITH_W32API
libags_server_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libags_server.dll.a

libags_server_la_LDFLAGS += -Wl,--output-def,libags_server-$(DLL_VERSION).def

libags_server-$(DLL_VERSION).def: libags_server.la
defexec_DATA += libags_server-$(DLL_VERSION).def
else
if WITH_OSXAPI
libags_server_la_LDFLAGS += -Wl,-headerpad_max_install_names -Wl,-install_name,libags_server.dylib
else
libags_server_la_LDFLAGS += -Wl,-soname,libags_server.so
libags_server_la_LIBADD += -ldl -lcrypt
endif
endif

# library libags-audio
if WITH_OSXAPI
libags_audio_la_CPPFLAGS = -x objective-c -framework Cocoa
else
libags_audio_la_CPPFLAGS = -std=gnu11
endif

libags_audio_la_CPPFLAGS += $(CPPFLAGS) $(LIBAGS_AUDIO_CPPFLAGS)

libags_audio_la_CFLAGS = $(PICFLAGS) $(CFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(CORE_AUDIO_CFLAGS) $(WASAPI_CFLAGS) $(LIBASOUND2_CFLAGS) $(LIBDSSIALSACOMPAT_CFLAGS) $(LIBXML2_CFLAGS) $(SAMPLERATE_CFLAGS) $(SNDFILE_CFLAGS) $(FFTW_CFLAGS) $(LIBINSTPATCH_CFLAGS) $(GOBJECT_CFLAGS) $(JSON_GLIB_CFLAGS) $(LIBSOUP_CFLAGS) $(JACK_CFLAGS) $(PULSE_CFLAGS) $(GSTREAMER_CFLAGS) $(W32API_CFLAGS)
libags_audio_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(libags_vst3_CXXFLAGS) $(libags_audio_unit_plugins_OBJCFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(CORE_AUDIO_CFLAGS) $(WASAPI_CFLAGS) $(LIBASOUND2_CFLAGS) $(LIBDSSIALSACOMPAT_CFLAGS) $(LIBXML2_CFLAGS) $(SAMPLERATE_CFLAGS) $(SNDFILE_CFLAGS) $(FFTW_CFLAGS) $(LIBINSTPATCH_CFLAGS) $(JSON_GLIB_CFLAGS) $(GOBJECT_CFLAGS) $(LIBSOUP_CFLAGS) $(JACK_CFLAGS) $(PULSE_CFLAGS) $(GSTREAMER_CFLAGS) $(W32API_CFLAGS)
libags_audio_la_LDFLAGS = $(LDFLAGS) -version-info 9:0:0 -pthread $(libags_audio_unit_plugins_LDFLAGS)
libags_audio_la_LIBADD = -lm 

if WITH_VST3
libags_audio_la_LIBADD += $(libags_vst3_LIBDIR) $(libags_vst3_LIBS) libags_vst.la
endif

if WITH_AUDIO_UNIT_PLUGINS
libags_audio_la_LIBADD += $(libags_audio_unit_plugins_LIBDIR) $(libags_audio_unit_plugins_LIBS)
endif

if WITH_W32API
libags_audio_la_CPPFLAGS += -DAGS_VECTORIZED_BUILTIN_FUNCTIONS=1 -DAGS_VECTOR_256_FUNCTIONS=1 -DAGS_W32API=1 -DAGS_LIBRARY_SUFFIX=\".dll\" -include $(top_srcdir)/ags/config.h -I$(top_srcdir) -I$(top_srcdir)/lib -I/mingw64/include -I/mingw64/include/dssi -Werror=return-type -Werror=uninitialized -Werror=maybe-uninitialized
libags_audio_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libags_audio.dll.a

libags_audio_la_LDFLAGS += -Wl,--output-def,libags_audio-$(DLL_VERSION).def

libags_audio-$(DLL_VERSION).def: libags_audio.la
defexec_DATA += libags_audio-$(DLL_VERSION).def
else
if WITH_OSXAPI
libags_audio_la_CPPFLAGS += -DAGS_VECTORIZED_BUILTIN_FUNCTIONS=1 -DAGS_OSXAPI=1 -I/usr/include -I/opt/local/include -I/opt/local/include/dssi -DAGS_LIBRARY_SUFFIX=\".dylib\"
libags_audio_la_LDFLAGS += -Wl,-headerpad_max_install_names -Wl,-install_name,libags_audio.dylib
else
libags_audio_la_CPPFLAGS += -DAGS_VECTORIZED_BUILTIN_FUNCTIONS=1 -DAGS_VECTOR_256_FUNCTIONS=1 -DAGS_LIBRARY_SUFFIX=\".so\" -Werror=return-type -Werror=uninitialized -Werror=maybe-uninitialized
libags_audio_la_LDFLAGS += -Wl,-soname,libags_audio.so
libags_audio_la_LIBADD += -ldl
endif
endif

libags_audio_la_LIBADD += libags_server.la libags_thread.la libags.la libags_log.la

libags_audio_la_LIBADD += -lm
libags_audio_la_LDFLAGS += $(CORE_AUDIO_LIBS) $(WASAPI_LIBS) $(LIBASOUND2_LIBS) $(LIBDSSIALSACOMPAT_LIBS) $(LIBXML2_LIBS) $(SAMPLERATE_LIBS) $(SNDFILE_LIBS) $(LIBINSTPATCH_LIBS) $(FFTW_LIBS) $(GOBJECT_LIBS) $(JSON_GLIB_LIBS) $(LIBSOUP_LIBS) $(JACK_LIBS) $(PULSE_LIBS) $(GSTREAMER_LIBS) $(W32API_LIBS)

# library libags-gui
libags_gui_la_CPPFLAGS = -std=gnu11 $(CPPFLAGS) $(LIBAGS_GUI_CPPFLAGS)
libags_gui_la_CFLAGS = $(PICFLAGS) $(CFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(GOBJECT_CFLAGS) $(LIBXML2_CFLAGS) $(CAIRO_CFLAGS) $(GTK_CFLAGS) $(W32API_CFLAGS)
libags_gui_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(GOBJECT_CFLAGS) $(CAIRO_CFLAGS) $(GTK_CFLAGS) $(W32API_CFLAGS)
libags_gui_la_LDFLAGS = $(LDFLAGS) -version-info 9:0:0 -pthread
libags_gui_la_LIBADD = -lm
libags_gui_la_LDFLAGS += $(GOBJECT_LIBS) $(LIBXML2_LIBS) $(CAIRO_LIBS) $(GTK_LIBS) $(W32API_LIBS)

if WITH_W32API
libags_gui_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libags_gui.dll.a

libags_gui_la_LDFLAGS += -Wl,--output-def,libags_gui-$(DLL_VERSION).def

libags_gui-$(DLL_VERSION).def: libags_gui.la
defexec_DATA += libags_gui-$(DLL_VERSION).def
else
if WITH_OSXAPI
libags_gui_la_LDFLAGS += -Wl,-headerpad_max_install_names -Wl,-install_name,libags_gui.dylib
else
libags_gui_la_LDFLAGS += -Wl,-soname,libags_gui.so
libags_gui_la_LIBADD += -ldl
endif
endif

# library libgsequencer
if WITH_OSXAPI
libgsequencer_la_CPPFLAGS = -x objective-c -framework Cocoa
else
libgsequencer_la_CPPFLAGS = -std=gnu11
endif

libgsequencer_la_CPPFLAGS += $(CPPFLAGS) $(LIBGSEQUENCER_CPPFLAGS)
libgsequencer_la_CFLAGS = $(PICFLAGS) $(CFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(CORE_AUDIO_CFLAGS) $(WASAPI_CFLAGS) $(LIBASOUND2_CFLAGS) $(LIBDSSIALSACOMPAT_CFLAGS) $(LIBXML2_CFLAGS) $(SNDFILE_CFLAGS) $(FFTW_CFLAGS) $(JACK_CFLAGS) $(PULSE_CFLAGS) $(GSTREAMER_CFLAGS) $(LIBINSTPATCH_CFLAGS) $(GOBJECT_CFLAGS) $(JSON_GLIB_CFLAGS) $(LIBSOUP_CFLAGS) $(CAIRO_CFLAGS) $(GTK_CFLAGS) $(GTK_UNIX_PRINT_CFLAGS) $(POPPLER_CFLAGS) $(VTE_CFLAGS) $(W32API_CFLAGS)
libgsequencer_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(libags_vst3_CXXFLAGS) $(libags_audio_unit_plugins_OBJCFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ $(CORE_AUDIO_CFLAGS) $(WASAPI_CFLAGS) $(LIBASOUND2_CFLAGS) $(LIBDSSIALSACOMPAT_CFLAGS) $(LIBXML2_CFLAGS) $(SNDFILE_CFLAGS) $(FFTW_CFLAGS) $(JACK_CFLAGS) $(PULSE_CFLAGS) $(GSTREAMER_CFLAGS) $(LIBINSTPATCH_CFLAGS) $(GOBJECT_CFLAGS) $(JSON_GLIB_CFLAGS) $(LIBSOUP_CFLAGS) $(CAIRO_CFLAGS) $(GTK_CFLAGS) $(GTK_UNIX_PRINT_CFLAGS) $(POPPLER_CFLAGS) $(VTE_CFLAGS) $(W32API_CFLAGS)
libgsequencer_la_LDFLAGS = $(LDFLAGS) -version-info 0:1:0 -pthread $(libags_audio_unit_plugins_LDFLAGS)
libgsequencer_la_LIBADD = -lm

if WITH_VST3
libgsequencer_la_LIBADD += $(libags_vst3_LIBDIR) $(libags_vst3_LIBS) libags_vst.la
endif

if WITH_AUDIO_UNIT_PLUGINS
libgsequencer_la_LIBADD += $(libags_audio_unit_plugins_LIBDIR) $(libags_audio_unit_plugins_LIBS)
endif

if WITH_W32API
libgsequencer_la_CPPFLAGS += -DAGS_LIBRARY_SUFFIX=\".dll\"
libgsequencer_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libgsequencer.dll.a

libgsequencer_la_LDFLAGS += -Wl,--output-def,libgsequencer-$(DLL_VERSION).def

libgsequencer-$(DLL_VERSION).def: libgsequencer.la
defexec_DATA += libgsequencer-$(DLL_VERSION).def
else
if WITH_OSXAPI
libgsequencer_la_CPPFLAGS += -DAGS_LIBRARY_SUFFIX=\".dylib\"
libgsequencer_la_LDFLAGS += -Wl,-headerpad_max_install_names -Wl,-install_name,libgsequencer.dylib
else
libgsequencer_la_CPPFLAGS += -DAGS_LIBRARY_SUFFIX=\".so\"
libgsequencer_la_LIBADD += -ldl
endif
endif

libgsequencer_la_LIBADD += libags_audio.la libags_server.la libags_gui.la libags_thread.la libags.la libags_log.la
libgsequencer_la_LDFLAGS += $(CORE_AUDIO_LIBS) $(WASAPI_LIBS) $(LIBASOUND2_LIBS) $(LIBDSSIALSACOMPAT_LIBS) $(LIBXML2_LIBS) $(FFTW_LIBS) $(SNDFILE_LIBS) $(JACK_LIBS) $(PULSE_LIBS) $(GSTREAMER_LIBS) $(LIBINSTPATCH_LIBS) $(GOBJECT_LIBS) $(JSON_GLIB_LIBS) $(LIBSOUP_LIBS) $(CAIRO_LIBS) $(GTK_LIBS) $(GTK_UNIX_PRINT_LIBS) $(POPPLER_LIBS) $(VTE_LIBS) $(W32API_LIBS)

# library libags-vst
if WITH_VST3
libags_vst_la_CPPFLAGS = -std=c++2a $(libags_vst3_RELEASE_TYPE) $(libags_vst3_CPPFLAGS) -Wall -Wformat -Werror=format-security -Werror=return-type -Werror=uninitialized -Werror=maybe-uninitialized
libags_vst_la_CXXFLAGS = $(PICFLAGS) $(CXXFLAGS) $(COMPILER_FLAGS) $(WARN_FLAGS) -O -I./ --include string --include codecvt $(GLIB_CFLAGS) $(libags_vst3_CXXFLAGS) $(W32API_CFLAGS)
libags_vst_la_LDFLAGS = $(LDFLAGS) $(libags_vst3_LDFLAGS) -version-info 9:0:0 -pthread 
libags_vst_la_LIBADD = -lm

if WITH_W32API
libags_vst_la_LDFLAGS += -Wl,--export-all-symbols,--out-implib=libags_vst.dll.a
else
if WITH_OSXAPI
libags_vst_la_LDFLAGS += -Wl,-install_name,libags_vst.dylib
else
libags_vst_la_LDFLAGS += -Wl,-soname,libags_vst.so
libags_vst_la_LIBADD += -ldl
endif
endif

libags_vst_la_LDFLAGS += $(libags_vst3_LIBDIR) $(libags_vst3_LIBS) $(GLIB_LIBS) $(W32API_LIBS)
endif

# gsequencer
gsequencer_SOURCES = $(gsequencer_c_sources) $(gsequencerheaders)

if WITH_OSXAPI
gsequencer_CPPFLAGS = -x objective-c -framework Cocoa
else
if WITH_W32API
gsequencer_CPPFLAGS = -std=c++20
else
gsequencer_CPPFLAGS = -std=gnu11
endif
endif

DISTCLEANFILES += $(defexec_DATA)

gsequencer_CPPFLAGS += $(CPPFLAGS) $(libags_vst3_RELEASE_TYPE)

gsequencer_CFLAGS += $(CFLAGS) $(LIBASOUND2_CFLAGS) $(LIBDSSIALSACOMPAT_CFLAGS) $(LIBAO_CFLAGS) $(LIBXML2_CFLAGS) $(LIBSOUP_CFLAGS) $(SNDFILE_CFLAGS) $(JACK_CFLAGS) $(PULSE_CFLAGS) $(GSTREAMER_CFLAGS) $(LIBINSTPATCH_CFLAGS) $(GOBJECT_CFLAGS) $(JSON_GLIB_CFLAGS) $(CAIRO_CFLAGS) $(GTK_CFLAGS) $(GTK_UNIX_PRINT_CFLAGS) $(POPPLER_CFLAGS) $(VTE_CFLAGS) $(W32API_CFLAGS)
gsequencer_LDFLAGS += -pthread $(libags_audio_unit_plugins_LDFLAGS)
gsequencer_LDADD = -lm

if WITH_VST3
gsequencer_LDADD += $(libags_vst3_LIBDIR) $(libags_vst3_LIBS) libags_vst.la
endif

if WITH_AUDIO_UNIT_PLUGINS
gsequencer_LDADD += $(libags_audio_unit_plugins_LIBDIR) $(libags_audio_unit_plugins_LIBS)
endif

gsequencer_LDADD += libgsequencer.la libags_audio.la libags_server.la libags_gui.la libags_thread.la libags.la libags_log.la
gsequencer_LDFLAGS +=  $(RT_LIBS) $(X11_LIBS) $(CORE_AUDIO_LIBS) $(WASAPI_LIBS) $(LIBASOUND2_LIBS) $(LIBDSSIALSACOMPAT_LIBS) $(LIBAO_LIBS) $(LIBXML2_LIBS) $(LIBSOUP_LIBS) $(SNDFILE_LIBS) $(JACK_LIBS) $(PULSE_LIBS) $(GSTREAMER_LIBS) $(LIBINSTPATCH_LIBS) $(GOBJECT_LIBS) $(JSON_GLIB_LIBS) $(CAIRO_LIBS) $(GTK_LIBS) $(GTK_UNIX_PRINT_LIBS) $(POPPLER_LIBS) $(VTE_LIBS) $(W32API_LIBS)

if WITH_OSXAPI
gsequencer_LDFLAGS += -framework Cocoa
endif

if WITH_W32API
else
if WITH_OSXAPI
else
gsequencer_LDADD += -ldl
endif
endif

midi2xml_SOURCES = ags/midi2xml_main.c

if WITH_OSXAPI
midi2xml_CPPFLAGS = -x objective-c -framework Cocoa
else
midi2xml_CPPFLAGS = -std=gnu11
endif

midi2xml_CPPFLAGS += $(CPPFLAGS) $(libags_vst3_RELEASE_TYPE)

midi2xml_CFLAGS += $(CFLAGS) $(LIBASOUND2_CFLAGS) $(LIBDSSIALSACOMPAT_CFLAGS) $(LIBAO_CFLAGS) $(LIBXML2_CFLAGS) $(LIBSOUP_CFLAGS) $(SNDFILE_CFLAGS) $(JACK_CFLAGS) $(PULSE_CFLAGS) $(GSTREAMER_CFLAGS) $(LIBINSTPATCH_CFLAGS) $(GOBJECT_CFLAGS) $(JSON_GLIB_CFLAGS) $(CAIRO_CFLAGS) $(GTK_CFLAGS) $(GTK_UNIX_PRINT_CFLAGS) $(POPPLER_CFLAGS) $(VTE_CFLAGS) $(W32API_CFLAGS)
midi2xml_LDFLAGS += -pthread $(libags_audio_unit_plugins_LDFLAGS)
midi2xml_LDADD = -lm

if WITH_VST3
midi2xml_LDADD += $(libags_vst3_LIBDIR) $(libags_vst3_LIBS) libags_vst.la
endif

if WITH_AUDIO_UNIT_PLUGINS
midi2xml_LDADD += $(libags_audio_unit_plugins_LIBDIR) $(libags_audio_unit_plugins_LIBS)
endif

midi2xml_LDADD += libags_audio.la libags_server.la libags_thread.la libags.la libags_log.la
midi2xml_LDFLAGS += $(RT_LIBS) $(CORE_AUDIO_CFLAGS) $(WASAPI_CFLAGS) $(LIBASOUND2_LIBS) $(LIBDSSIALSACOMPAT_LIBS) $(LIBAO_LIBS) $(LIBXML2_LIBS) $(LIBSOUP_LIBS) $(SNDFILE_LIBS) $(JACK_LIBS) $(PULSE_LIBS) $(GSTREAMER_LIBS) $(LIBINSTPATCH_LIBS) $(GOBJECT_LIBS) $(JSON_GLIB_LIBS) $(W32API_LIBS)

if WITH_W32API
else
if WITH_OSXAPI
else
midi2xml_LDADD += -ldl
endif
endif

gsequencer_audio_unit_test_SOURCES = $(gsequencer_audio_unit_test_c_sources)

gsequencer_audio_unit_test_CPPFLAGS = -x objective-c -framework Cocoa

gsequencer_audio_unit_test_CPPFLAGS += $(CPPFLAGS)

gsequencer_audio_unit_test_CFLAGS += $(CFLAGS) $(GOBJECT_CFLAGS)
gsequencer_audio_unit_test_LDFLAGS += -pthread $(libags_audio_unit_plugins_LDFLAGS) -framework CoreFoundation -framework AVFoundation -framework AVKit -framework CoreAudio -framework AudioToolbox -framework CoreMIDI $(GOBJECT_LIBS)
gsequencer_audio_unit_test_LDADD = -lm

if WITH_AUDIO_UNIT_PLUGINS
gsequencer_audio_unit_test_LDADD += $(libags_audio_unit_plugins_LIBDIR) $(libags_audio_unit_plugins_LIBS)
endif

# unit and functional tests
check_PROGRAMS = 

include $(top_srcdir)/unit-tests.mk

if RUN_FUNCTIONAL_TESTS
include $(top_srcdir)/functional-tests.mk
endif

TESTS = $(check_PROGRAMS)

# internationalization
noinst_HEADERS = ags/i18n.h

# libags all files
deprecated_libags_h_sources =

libags_h_sources = \
	$(deprecated_libags_h_sources) \
	ags/lib/ags_buffer_util.h \
	ags/lib/ags_complex.h \
	ags/lib/ags_conversion.h \
	ags/lib/ags_endian.h \
	ags/lib/ags_function.h \
	ags/lib/ags_log.h \
	ags/lib/ags_math_util.h \
	ags/lib/ags_regex.h \
	ags/lib/ags_regex_util.h \
	ags/lib/ags_solver_matrix.h \
	ags/lib/ags_solver_path.h \
	ags/lib/ags_solver_polynomial.h \
	ags/lib/ags_solver_vector.h \
	ags/lib/ags_string_util.h \
	ags/lib/ags_time.h \
	ags/lib/ags_turtle.h \
	ags/lib/ags_turtle_manager.h \
	ags/lib/ags_uuid.h

deprecated_libags_c_sources =

libags_c_sources = \
	$(deprecated_libags_c_sources) \
	ags/lib/ags_buffer_util.c \
	ags/lib/ags_complex.c \
	ags/lib/ags_conversion.c \
	ags/lib/ags_endian.c \
	ags/lib/ags_function.c \
	ags/lib/ags_log.c \
	ags/lib/ags_math_util.c \
	ags/lib/ags_regex.c \
	ags/lib/ags_regex_util.c \
	ags/lib/ags_solver_matrix.c \
	ags/lib/ags_solver_path.c \
	ags/lib/ags_solver_polynomial.c \
	ags/lib/ags_solver_vector.c \
	ags/lib/ags_string_util.c \
	ags/lib/ags_time.c \
	ags/lib/ags_turtle.c \
	ags/lib/ags_turtle_manager.c \
	ags/lib/ags_uuid.c

deprecated_libags_util_h_sources =

# libags - util
libags_util_h_sources = \
	$(deprecated_libags_util_h_sources) \
	ags/util/ags_destroy_util.h \
	ags/util/ags_id_generator.h \
	ags/util/ags_list_util.h \
	ags/util/ags_soundcard_helper.h

deprecated_libags_util_c_sources =

libags_util_c_sources = \
	$(deprecated_libags_util_c_sources) \
	ags/util/ags_destroy_util.c \
	ags/util/ags_id_generator.c \
	ags/util/ags_list_util.c \
	ags/util/ags_soundcard_helper.c

deprecated_libags_object_h_sources =

# libags - object
libags_object_h_sources =  \
	$(deprecated_libags_object_h_sources) \
	ags/object/ags_applicable.h \
	ags/object/ags_application_context.h \
	ags/object/ags_config.h \
	ags/object/ags_connectable.h \
	ags/object/ags_countable.h \
	ags/object/ags_cursor.h \
	ags/object/ags_globals.h \
	ags/object/ags_macros.h \
	ags/object/ags_main_loop.h \
	ags/object/ags_marshal.h \
	ags/object/ags_mutable.h \
	ags/object/ags_plugin.h \
	ags/object/ags_portlet.h \
	ags/object/ags_priority.h \
	ags/object/ags_seekable.h \
	ags/object/ags_sequencer.h \
	ags/object/ags_soundcard.h \
	ags/object/ags_sound_server.h \
	ags/object/ags_tactable.h

deprecated_libags_object_c_sources =

libags_object_c_sources = \
	$(deprecated_libags_object_c_sources) \
	ags/object/ags_applicable.c \
	ags/object/ags_application_context.c \
	ags/object/ags_config.c \
	ags/object/ags_connectable.c \
	ags/object/ags_countable.c \
	ags/object/ags_cursor.c \
	ags/object/ags_globals.c \
	ags/object/ags_main_loop.c \
	ags/object/ags_marshal.c \
	ags/object/ags_mutable.c \
	ags/object/ags_plugin.c \
	ags/object/ags_portlet.c \
	ags/object/ags_priority.c \
	ags/object/ags_seekable.c \
	ags/object/ags_sequencer.c \
	ags/object/ags_soundcard.c \
	ags/object/ags_sound_server.c \
	ags/object/ags_tactable.c

deprecated_libags_file_h_sources =

# libags - file
libags_file_h_sources = \
	$(deprecated_libags_file_h_sources) \
	ags/file/ags_file.h \
	ags/file/ags_file_id_ref.h \
	ags/file/ags_file_launch.h \
	ags/file/ags_file_link.h \
	ags/file/ags_file_lookup.h \
	ags/file/ags_file_util.h

deprecated_libags_file_c_sources =

libags_file_c_sources = \
	$(deprecated_libags_file_c_sources) \
	ags/file/ags_file.c \
	ags/file/ags_file_id_ref.c \
	ags/file/ags_file_launch.c \
	ags/file/ags_file_link.c \
	ags/file/ags_file_lookup.c \
	ags/file/ags_file_util.c

# libags-thread all files
deprecated_libags_thread_h_sources =

libags_thread_h_sources = \
	$(deprecated_libags_thread_h_sources) \
	ags/thread/ags_atomic.h \
	ags/thread/ags_concurrency_provider.h \
	ags/thread/ags_destroy_worker.h \
	ags/thread/ags_frame_clock.h \
	ags/thread/ags_generic_main_loop.h \
	ags/thread/ags_ipc_server.h \
	ags/thread/ags_ipc_connection.h \
	ags/thread/ags_ipc_message.h \
	ags/thread/ags_ipc_response.h \
	ags/thread/ags_ipc_util.h \
	ags/thread/controller/ags_ipc_controller.h \
	ags/thread/controller/ags_ipc_front_controller.h \
	ags/thread/controller/ags_ipc_send_controller.h \
	ags/thread/ags_message_delivery.h \
	ags/thread/ags_message_envelope.h \
	ags/thread/ags_message_queue.h \
	ags/thread/ags_returnable_thread.h \
	ags/thread/ags_task_completion.h \
	ags/thread/ags_task.h \
	ags/thread/ags_task_launcher.h \
	ags/thread/ags_thread_application_context.h \
	ags/thread/ags_thread_pool.h \
	ags/thread/ags_thread.h \
	ags/thread/ags_timestamp.h \
	ags/thread/ags_worker_thread.h

deprecated_libags_thread_c_sources =

libags_thread_c_sources = \
	$(deprecated_libags_thread_c_sources) \
	ags/thread/ags_concurrency_provider.c \
	ags/thread/ags_destroy_worker.c \
	ags/thread/ags_frame_clock.c \
	ags/thread/ags_generic_main_loop.c \
	ags/thread/ags_ipc_server.c \
	ags/thread/ags_ipc_connection.c \
	ags/thread/ags_ipc_message.c \
	ags/thread/ags_ipc_response.c \
	ags/thread/ags_ipc_util.c \
	ags/thread/controller/ags_ipc_controller.c \
	ags/thread/controller/ags_ipc_front_controller.c \
	ags/thread/controller/ags_ipc_send_controller.c \
	ags/thread/ags_message_delivery.c \
	ags/thread/ags_message_envelope.c \
	ags/thread/ags_message_queue.c \
	ags/thread/ags_returnable_thread.c \
	ags/thread/ags_task_completion.c \
	ags/thread/ags_task.c \
	ags/thread/ags_task_launcher.c \
	ags/thread/ags_thread_application_context.c \
	ags/thread/ags_thread_pool.c \
	ags/thread/ags_thread.c \
	ags/thread/ags_timestamp.c \
	ags/thread/ags_worker_thread.c

# libags-server all files
deprecated_libags_server_h_sources =

libags_server_h_sources = \
	$(deprecated_libags_server_h_sources) \
	ags/server/ags_registry.h \
	ags/server/ags_server.h \
	ags/server/ags_server_application_context.h \
	ags/server/ags_server_status.h \
	ags/server/ags_service_provider.h

deprecated_libags_server_c_sources =

libags_server_c_sources = \
	$(deprecated_libags_server_c_sources) \
	ags/server/ags_registry.c \
	ags/server/ags_server.c \
	ags/server/ags_server_application_context.c \
	ags/server/ags_server_status.c \
	ags/server/ags_service_provider.c

# libags-server - security
deprecated_libags_server_security_h_sources =

libags_server_security_h_sources = \
	$(deprecated_libags_server_security_h_sources) \
	ags/server/security/ags_auth_security_context.h \
	ags/server/security/ags_authentication.h \
	ags/server/security/ags_authentication_manager.h \
	ags/server/security/ags_business_group.h \
	ags/server/security/ags_business_group_manager.h \
	ags/server/security/ags_certificate.h \
	ags/server/security/ags_certificate_manager.h \
	ags/server/security/ags_password_store.h \
	ags/server/security/ags_password_store_manager.h \
	ags/server/security/ags_security_context.h \
	ags/server/security/ags_xml_authentication.h \
	ags/server/security/ags_xml_business_group.h \
	ags/server/security/ags_xml_certificate.h \
	ags/server/security/ags_xml_password_store.h

deprecated_libags_server_security_c_sources =

libags_server_security_c_sources = \
	$(deprecated_libags_server_security_c_sources) \
	ags/server/security/ags_auth_security_context.c \
	ags/server/security/ags_authentication.c \
	ags/server/security/ags_authentication_manager.c \
	ags/server/security/ags_business_group.c \
	ags/server/security/ags_business_group_manager.c \
	ags/server/security/ags_certificate.c \
	ags/server/security/ags_certificate_manager.c \
	ags/server/security/ags_password_store.c \
	ags/server/security/ags_password_store_manager.c \
	ags/server/security/ags_security_context.c \
	ags/server/security/ags_xml_authentication.c \
	ags/server/security/ags_xml_business_group.c \
	ags/server/security/ags_xml_certificate.c \
	ags/server/security/ags_xml_password_store.c

# libags-server - controller
deprecated_libags_server_controller_h_sources =

libags_server_controller_h_sources = \
	$(deprecated_libags_server_controller_h_sources) \
	ags/server/controller/ags_controller.h \
	ags/server/controller/ags_front_controller.h \
	ags/server/controller/ags_plugin_controller.h

deprecated_libags_server_controller_c_sources =

libags_server_controller_c_sources = \
	$(deprecated_libags_server_controller_c_sources) \
	ags/server/controller/ags_controller.c \
	ags/server/controller/ags_front_controller.c \
	ags/server/controller/ags_plugin_controller.c

# libags-server - file
deprecated_libags_server_file_h_sources =

libags_server_file_h_sources = \
	$(deprecated_libags_server_file_h_sources)

deprecated_libags_server_file_c_sources =

libags_server_file_c_sources = \
	$(deprecated_libags_server_file_c_sources)

# libags-audio all files
deprecated_libags_audio_h_sources =

libags_audio_h_sources = \
	$(deprecated_libags_audio_h_sources) \
	ags/audio/ags_sound_types.h \
	ags/audio/ags_sound_enums.h \
	ags/audio/ags_synth_enums.h \
	ags/audio/ags_acceleration.h \
	ags/audio/ags_amplifier_util.h \
	ags/audio/ags_amplifier10_util.h \
	ags/audio/ags_audio.h \
	ags/audio/ags_audio_application_context.h \
	ags/audio/ags_audio_buffer_util.h \
	ags/audio/ags_audio_signal.h \
	ags/audio/ags_automation.h \
	ags/audio/ags_automation_control_name_key_manager.h \
	ags/audio/ags_buffer.h \
	ags/audio/ags_channel.h \
	ags/audio/ags_char_buffer_util.h \
	ags/audio/ags_chorus_util.h \
	ags/audio/ags_common_pitch_util.h \
	ags/audio/ags_diatonic_scale.h \
	ags/audio/ags_envelope_util.h \
	ags/audio/ags_fast_pitch_util.h \
	ags/audio/ags_fifoout.h \
	ags/audio/ags_fluid_interpolate_4th_order_util.h \
	ags/audio/ags_fluid_interpolate_7th_order_util.h \
	ags/audio/ags_fluid_iir_filter_util.h \
	ags/audio/ags_fluid_interpolate_linear_util.h \
	ags/audio/ags_fluid_interpolate_none_util.h \
	ags/audio/ags_fluid_util.h \
	ags/audio/ags_fm_synth_util.h \
	ags/audio/ags_abyss_synth_util.h \
	ags/audio/ags_modular_synth_util.h \
	ags/audio/ags_raven_synth_util.h \
	ags/audio/ags_ring_modulation_util.h \
	ags/audio/ags_seq_synth_util.h \
	ags/audio/ags_star_synth_util.h \
	ags/audio/ags_fourier_transform_util.h \
	ags/audio/ags_frequency_aliase_util.h \
	ags/audio/ags_frequency_map.h \
	ags/audio/ags_frequency_map_manager.h \
	ags/audio/ags_fx_factory.h \
	ags/audio/ags_generic_recall_channel_run.h \
	ags/audio/ags_generic_recall_recycling.h \
	ags/audio/ags_hq_pitch_util.h \
	ags/audio/ags_input.h \
	ags/audio/ags_lfo_synth_util.h \
	ags/audio/ags_linear_interpolate_util.h \
	ags/audio/ags_low_pass_filter_util.h \
	ags/audio/ags_marker.h \
	ags/audio/ags_midi.h \
	ags/audio/ags_noise_util.h \
	ags/audio/ags_notation.h \
	ags/audio/ags_note.h \
	ags/audio/ags_output.h \
	ags/audio/ags_pattern.h \
	ags/audio/ags_peak_util.h \
	ags/audio/ags_phase_shift_util.h \
	ags/audio/ags_pitch_2x_alias_util.h \
	ags/audio/ags_pitch_4x_alias_util.h \
	ags/audio/ags_pitch_16x_alias_util.h \
	ags/audio/ags_playback.h \
	ags/audio/ags_playback_domain.h \
	ags/audio/ags_port.h \
	ags/audio/ags_port_util.h \
	ags/audio/ags_preset.h \
	ags/audio/ags_program.h \
	ags/audio/ags_program_control_name_key_manager.h \
	ags/audio/ags_recall_audio.h \
	ags/audio/ags_recall_audio_run.h \
	ags/audio/ags_recall_audio_signal.h \
	ags/audio/ags_recall_channel.h \
	ags/audio/ags_recall_channel_run.h \
	ags/audio/ags_recall_container.h \
	ags/audio/ags_recall_dependency.h \
	ags/audio/ags_recall.h \
	ags/audio/ags_recall_id.h \
	ags/audio/ags_recall_recycling.h \
	ags/audio/ags_recall_util.h \
	ags/audio/ags_recycling_context.h \
	ags/audio/ags_recycling.h \
	ags/audio/ags_resample_util.h \
	ags/audio/ags_sound_provider.h \
	ags/audio/ags_sequencer_util.h \
	ags/audio/ags_soundcard_util.h \
	ags/audio/ags_sfz_synth_generator.h \
	ags/audio/ags_sfz_synth_util.h \
	ags/audio/ags_synth_generator.h \
	ags/audio/ags_synth_util.h \
	ags/audio/ags_time_stretch_util.h \
	ags/audio/ags_track.h \
	ags/audio/ags_tremolo_util.h \
	ags/audio/ags_vector_256_manager.h \
	ags/audio/ags_vdsp_256_manager.h \
	ags/audio/ags_volume_util.h \
	ags/audio/ags_wah_wah_util.h \
	ags/audio/ags_wave.h

if WITH_LIBINSTPATCH
libags_audio_h_sources += \
	$(deprecated_libags_audio_h_sources) \
	ags/audio/ags_sf2_synth_generator.h \
	ags/audio/ags_sf2_synth_util.h
else
EXTRA_DIST +=  \
	ags/audio/ags_sf2_synth_generator.h \
	ags/audio/ags_sf2_synth_util.h
endif

EXTRA_DIST +=  \
	ags/audio/ags_samplerate_coeffs.h \
	ags/audio/ags_samplerate_process.h

deprecated_libags_audio_c_sources =

libags_audio_c_sources = \
	$(deprecated_libags_audio_c_sources) \
	ags/audio/ags_sound_enums.c \
	ags/audio/ags_synth_enums.c \
	ags/audio/ags_acceleration.c \
	ags/audio/ags_amplifier_util.c \
	ags/audio/ags_amplifier10_util.c \
	ags/audio/ags_audio.c \
	ags/audio/ags_audio_application_context.c \
	ags/audio/ags_audio_buffer_util.c \
	ags/audio/ags_audio_signal.c \
	ags/audio/ags_automation.c \
	ags/audio/ags_automation_control_name_key_manager.c \
	ags/audio/ags_buffer.c \
	ags/audio/ags_channel.c \
	ags/audio/ags_char_buffer_util.c \
	ags/audio/ags_chorus_util.c \
	ags/audio/ags_common_pitch_util.c \
	ags/audio/ags_diatonic_scale.c \
	ags/audio/ags_envelope_util.c \
	ags/audio/ags_fast_pitch_util.c \
	ags/audio/ags_fifoout.c \
	ags/audio/ags_fluid_interpolate_4th_order_util.c \
	ags/audio/ags_fluid_interpolate_7th_order_util.c \
	ags/audio/ags_fluid_iir_filter_util.c \
	ags/audio/ags_fluid_interpolate_linear_util.c \
	ags/audio/ags_fluid_interpolate_none_util.c \
	ags/audio/ags_fluid_util.c \
	ags/audio/ags_fm_synth_util.c \
	ags/audio/ags_abyss_synth_util.c \
	ags/audio/ags_modular_synth_util.c \
	ags/audio/ags_raven_synth_util.c \
	ags/audio/ags_ring_modulation_util.c \
	ags/audio/ags_seq_synth_util.c \
	ags/audio/ags_star_synth_util.c \
	ags/audio/ags_fourier_transform_util.c \
	ags/audio/ags_frequency_aliase_util.c \
	ags/audio/ags_frequency_map.c \
	ags/audio/ags_frequency_map_manager.c \
	ags/audio/ags_fx_factory.c \
	ags/audio/ags_generic_recall_channel_run.c \
	ags/audio/ags_generic_recall_recycling.c \
	ags/audio/ags_hq_pitch_util.c \
	ags/audio/ags_input.c \
	ags/audio/ags_lfo_synth_util.c \
	ags/audio/ags_linear_interpolate_util.c \
	ags/audio/ags_low_pass_filter_util.c \
	ags/audio/ags_marker.c \
	ags/audio/ags_midi.c \
	ags/audio/ags_noise_util.c \
	ags/audio/ags_notation.c \
	ags/audio/ags_note.c \
	ags/audio/ags_output.c \
	ags/audio/ags_pattern.c \
	ags/audio/ags_peak_util.c \
	ags/audio/ags_phase_shift_util.c \
	ags/audio/ags_pitch_2x_alias_util.c \
	ags/audio/ags_pitch_4x_alias_util.c \
	ags/audio/ags_pitch_16x_alias_util.c \
	ags/audio/ags_playback.c \
	ags/audio/ags_playback_domain.c \
	ags/audio/ags_port.c \
	ags/audio/ags_port_util.c \
	ags/audio/ags_preset.c \
	ags/audio/ags_program.c \
	ags/audio/ags_program_control_name_key_manager.c \
	ags/audio/ags_recall_audio.c \
	ags/audio/ags_recall_audio_run.c \
	ags/audio/ags_recall_audio_signal.c \
	ags/audio/ags_recall.c \
	ags/audio/ags_recall_channel.c \
	ags/audio/ags_recall_channel_run.c \
	ags/audio/ags_recall_container.c \
	ags/audio/ags_recall_dependency.c \
	ags/audio/ags_recall_id.c \
	ags/audio/ags_recall_recycling.c \
	ags/audio/ags_recycling.c \
	ags/audio/ags_recycling_context.c \
	ags/audio/ags_resample_util.c \
	ags/audio/ags_samplerate_process.c \
	ags/audio/ags_sound_provider.c \
	ags/audio/ags_sequencer_util.c \
	ags/audio/ags_soundcard_util.c \
	ags/audio/ags_sfz_synth_generator.c \
	ags/audio/ags_sfz_synth_util.c \
	ags/audio/ags_synth_generator.c \
	ags/audio/ags_synth_util.c \
	ags/audio/ags_time_stretch_util.c \
	ags/audio/ags_track.c \
	ags/audio/ags_tremolo_util.c \
	ags/audio/ags_vector_256_manager.c \
	ags/audio/ags_vdsp_256_manager.c \
	ags/audio/ags_volume_util.c \
	ags/audio/ags_wah_wah_util.c \
	ags/audio/ags_wave.c

if WITH_LIBINSTPATCH
libags_audio_c_sources += \
	$(deprecated_libags_audio_c_sources) \
	ags/audio/ags_sf2_synth_generator.c \
	ags/audio/ags_sf2_synth_util.c
else
EXTRA_DIST +=  \
	ags/audio/ags_sf2_synth_generator.c \
	ags/audio/ags_sf2_synth_util.c
endif

# libags-audio - thread
deprecated_libags_audio_thread_h_sources =

libags_audio_thread_h_sources = \
       $(deprecated_libags_audio_thread_h_sources) \
       ags/audio/thread/ags_audio_loop.h \
       ags/audio/thread/ags_audio_thread.h \
       ags/audio/thread/ags_audio_tree_dispatcher.h \
       ags/audio/thread/ags_channel_thread.h \
       ags/audio/thread/ags_sequencer_thread.h \
       ags/audio/thread/ags_soundcard_thread.h \
       ags/audio/thread/ags_export_thread.h \
       ags/audio/thread/ags_sfz_instrument_loader.h \
       ags/audio/thread/ags_sfz_loader.h \
       ags/audio/thread/ags_wave_loader.h

if WITH_LIBINSTPATCH
libags_audio_thread_h_sources += \
       $(deprecated_libags_audio_thread_h_sources) \
       ags/audio/thread/ags_sf2_midi_locale_loader.h \
       ags/audio/thread/ags_sf2_loader.h
else
EXTRA_DIST += \
       ags/audio/thread/ags_sf2_midi_locale_loader.h \
       ags/audio/thread/ags_sf2_loader.h
endif

deprecated_libags_audio_thread_c_sources =

libags_audio_thread_c_sources = \
       $(deprecated_libags_audio_thread_c_sources) \
       ags/audio/thread/ags_audio_loop.c \
       ags/audio/thread/ags_audio_thread.c \
       ags/audio/thread/ags_audio_tree_dispatcher.c \
       ags/audio/thread/ags_channel_thread.c \
       ags/audio/thread/ags_sequencer_thread.c \
       ags/audio/thread/ags_soundcard_thread.c \
       ags/audio/thread/ags_export_thread.c \
       ags/audio/thread/ags_sfz_instrument_loader.c \
       ags/audio/thread/ags_sfz_loader.c \
       ags/audio/thread/ags_wave_loader.c

if WITH_LIBINSTPATCH
libags_audio_thread_c_sources += \
       $(deprecated_libags_audio_thread_c_sources) \
       ags/audio/thread/ags_sf2_midi_locale_loader.c \
       ags/audio/thread/ags_sf2_loader.c
else
EXTRA_DIST +=  \
       ags/audio/thread/ags_sf2_midi_locale_loader.c \
       ags/audio/thread/ags_sf2_loader.c
endif

# libags-audio - plugin
deprecated_libags_plugin_h_sources =

libags_plugin_h_sources = \
	$(deprecated_libags_plugin_h_sources) \
	ags/plugin/ags_base_plugin.h \
	ags/plugin/ags_dssi_manager.h \
	ags/plugin/ags_dssi_plugin.h \
	ags/plugin/ags_ladspa_conversion.h \
	ags/plugin/ags_ladspa_manager.h \
	ags/plugin/ags_ladspa_plugin.h \
	ags/plugin/ags_lv2_conversion.h \
	ags/plugin/ags_lv2_manager.h \
	ags/plugin/ags_lv2_turtle_parser.h \
	ags/plugin/ags_lv2_turtle_scanner.h \
	ags/plugin/ags_lv2_plugin.h \
	ags/plugin/ags_lv2_preset_manager.h \
	ags/plugin/ags_lv2_preset.h \
	ags/plugin/ags_lv2_event_manager.h \
	ags/plugin/ags_lv2_log_manager.h \
	ags/plugin/ags_lv2_option_manager.h \
	ags/plugin/ags_lv2_uri_map_manager.h \
	ags/plugin/ags_lv2_urid_manager.h \
	ags/plugin/ags_lv2_worker_manager.h \
	ags/plugin/ags_lv2_worker.h \
	ags/plugin/ags_lv2ui_manager.h \
	ags/plugin/ags_lv2ui_plugin.h \
	ags/plugin/ags_plugin_stock.h \
	ags/plugin/ags_plugin_port.h

if WITH_VST3
libags_plugin_h_sources += \
	ags/plugin/ags_vst3_conversion.h \
	ags/plugin/ags_vst3_manager.h \
	ags/plugin/ags_vst3_plugin.h
else
EXTRA_DIST +=  \
	ags/plugin/ags_vst3_conversion.h \
	ags/plugin/ags_vst3_manager.h \
	ags/plugin/ags_vst3_plugin.h
endif

if WITH_AUDIO_UNIT_PLUGINS
libags_plugin_h_sources += \
	ags/plugin/ags_audio_unit_conversion.h \
	ags/plugin/ags_audio_unit_manager.h \
	ags/plugin/ags_audio_unit_plugin.h
else
EXTRA_DIST +=  \
	ags/plugin/ags_audio_unit_conversion.h \
	ags/plugin/ags_audio_unit_manager.h \
	ags/plugin/ags_audio_unit_plugin.h
endif

deprecated_libags_plugin_c_sources =

libags_plugin_c_sources = \
	$(deprecated_libags_plugin_c_sources) \
	ags/plugin/ags_base_plugin.c \
	ags/plugin/ags_dssi_manager.c \
	ags/plugin/ags_dssi_plugin.c \
	ags/plugin/ags_ladspa_conversion.c \
	ags/plugin/ags_ladspa_manager.c \
	ags/plugin/ags_ladspa_plugin.c \
	ags/plugin/ags_lv2_conversion.c \
	ags/plugin/ags_lv2_manager.c \
	ags/plugin/ags_lv2_turtle_parser.c \
	ags/plugin/ags_lv2_turtle_scanner.c \
	ags/plugin/ags_lv2_plugin.c \
	ags/plugin/ags_lv2_preset_manager.c \
	ags/plugin/ags_lv2_preset.c \
	ags/plugin/ags_lv2_log_manager.c \
	ags/plugin/ags_lv2_event_manager.c \
	ags/plugin/ags_lv2_option_manager.c \
	ags/plugin/ags_lv2_uri_map_manager.c \
	ags/plugin/ags_lv2_urid_manager.c \
	ags/plugin/ags_lv2_worker_manager.c \
	ags/plugin/ags_lv2_worker.c \
	ags/plugin/ags_lv2ui_manager.c \
	ags/plugin/ags_lv2ui_plugin.c \
	ags/plugin/ags_plugin_port.c

if WITH_VST3
libags_plugin_c_sources += \
	ags/plugin/ags_vst3_conversion.c \
	ags/plugin/ags_vst3_manager.c \
	ags/plugin/ags_vst3_plugin.c
else
EXTRA_DIST +=  \
	ags/plugin/ags_vst3_conversion.c \
	ags/plugin/ags_vst3_manager.c \
	ags/plugin/ags_vst3_plugin.c
endif

if WITH_AUDIO_UNIT_PLUGINS
libags_plugin_c_sources += \
	ags/plugin/ags_audio_unit_conversion.c \
	ags/plugin/ags_audio_unit_manager.c \
	ags/plugin/ags_audio_unit_plugin.c
else
EXTRA_DIST +=  \
	ags/plugin/ags_audio_unit_conversion.c \
	ags/plugin/ags_audio_unit_manager.c \
	ags/plugin/ags_audio_unit_plugin.c
endif

# libags-audio - file
deprecated_libags_audio_file_h_sources =

libags_audio_file_h_sources = \
	$(deprecated_libags_audio_file_h_sources) \
	ags/audio/file/ags_audio_container.h \
	ags/audio/file/ags_audio_container_manager.h \
	ags/audio/file/ags_audio_file.h \
	ags/audio/file/ags_audio_file_manager.h \
	ags/audio/file/ags_audio_file_link.h \
	ags/audio/file/ags_sound_container.h \
	ags/audio/file/ags_sound_resource.h \
	ags/audio/file/ags_sndfile.h \
	ags/audio/file/ags_sfz_file.h \
	ags/audio/file/ags_sfz_group.h \
	ags/audio/file/ags_sfz_region.h \
	ags/audio/file/ags_sfz_sample.h	

if WITH_AUDIO_TOOLBOX
libags_audio_file_h_sources += \
	ags/audio/file/ags_audio_toolbox.h
else
EXTRA_DIST +=  \
	ags/audio/file/ags_audio_toolbox.h
endif

if WITH_LIBINSTPATCH
libags_audio_file_h_sources += \
	ags/audio/file/ags_ipatch.h \
	ags/audio/file/ags_ipatch_sample.h \
	ags/audio/file/ags_ipatch_dls2_reader.h \
	ags/audio/file/ags_ipatch_gig_reader.h \
	ags/audio/file/ags_ipatch_sf2_reader.h
endif

if WITH_GSTREAMER
libags_audio_file_h_sources += \
	ags/audio/file/ags_gstreamer_pipeline_manager.h \
	ags/audio/file/ags_gstreamer_pipeline_helper.h \
	ags/audio/file/ags_gstreamer_file.h
else
EXTRA_DIST += \
	ags/audio/file/ags_gstreamer_pipeline_manager.h \
	ags/audio/file/ags_gstreamer_pipeline_helper.h \
	ags/audio/file/ags_gstreamer_file.h
endif

libags_audio_file_c_sources = \
	$(deprecated_libags_audio_file_c_sources) \
	ags/audio/file/ags_audio_container_manager.c \
	ags/audio/file/ags_audio_container.c \
	ags/audio/file/ags_audio_file.c \
	ags/audio/file/ags_audio_file_manager.c \
	ags/audio/file/ags_audio_file_link.c \
	ags/audio/file/ags_sound_container.c \
	ags/audio/file/ags_sound_resource.c \
	ags/audio/file/ags_sndfile.c \
	ags/audio/file/ags_sfz_file.c \
	ags/audio/file/ags_sfz_group.c \
	ags/audio/file/ags_sfz_region.c \
	ags/audio/file/ags_sfz_sample.c	

if WITH_AUDIO_TOOLBOX
libags_audio_file_c_sources += \
	ags/audio/file/ags_audio_toolbox.c
else
EXTRA_DIST += \
	ags/audio/file/ags_audio_toolbox.c
endif

if WITH_LIBINSTPATCH
libags_audio_file_c_sources += \
	ags/audio/file/ags_ipatch.c \
	ags/audio/file/ags_ipatch_sample.c \
	ags/audio/file/ags_ipatch_dls2_reader.c \
	ags/audio/file/ags_ipatch_gig_reader.c \
	ags/audio/file/ags_ipatch_sf2_reader.c
else
EXTRA_DIST += \
	ags/audio/file/ags_ipatch.c \
	ags/audio/file/ags_ipatch_sample.c \
	ags/audio/file/ags_ipatch_dls2_reader.c \
	ags/audio/file/ags_ipatch_gig_reader.c \
	ags/audio/file/ags_ipatch_sf2_reader.c
endif

if WITH_GSTREAMER
libags_audio_file_c_sources += \
	ags/audio/file/ags_gstreamer_pipeline_manager.c \
	ags/audio/file/ags_gstreamer_pipeline_helper.c \
	ags/audio/file/ags_gstreamer_file.c
else
EXTRA_DIST += \
	ags/audio/file/ags_gstreamer_pipeline_manager.c \
	ags/audio/file/ags_gstreamer_pipeline_helper.c \
	ags/audio/file/ags_gstreamer_file.c
endif

# libags-audio - midi
EXTRA_DIST += \
	ags/audio/midi/ags_midi_stream_reader.h \
	ags/audio/midi/ags_midi_ci_1_1_port.h \
	ags/audio/midi/ags_midi_ci_1_1_port.c

deprecated_libags_audio_midi_h_sources =

libags_audio_midi_h_sources = \
	$(deprecated_libags_audio_midi_h_sources) \
	ags/audio/midi/ags_midi_ci_util.h \
	ags/audio/midi/ags_midi_builder.h \
	ags/audio/midi/ags_midi_file.h \
	ags/audio/midi/ags_midi_util.h \
	ags/audio/midi/ags_midi_parser.h \
	ags/audio/midi/ags_midi_smf_util.h \
	ags/audio/midi/ags_midi_ump_util.h

deprecated_libags_audio_midi_c_sources =

libags_audio_midi_c_sources = \
	$(deprecated_libags_audio_midi_c_sources) \
	ags/audio/midi/ags_midi_ci_util.c \
	ags/audio/midi/ags_midi_util.c \
	ags/audio/midi/ags_midi_builder.c \
	ags/audio/midi/ags_midi_file.c \
	ags/audio/midi/ags_midi_parser.c \
	ags/audio/midi/ags_midi_smf_util.c \
	ags/audio/midi/ags_midi_ump_util.c

# libags-audio - osc
deprecated_libags_audio_osc_h_sources =

libags_audio_osc_h_sources = \
	$(deprecated_libags_audio_osc_h_sources) \
	ags/audio/osc/ags_osc_buffer_util.h \
	ags/audio/osc/ags_osc_builder.h \
	ags/audio/osc/ags_osc_client.h \
	ags/audio/osc/ags_osc_connection.h \
	ags/audio/osc/ags_osc_message.h \
	ags/audio/osc/ags_osc_parser.h \
	ags/audio/osc/ags_osc_response.h \
	ags/audio/osc/ags_osc_server.h \
	ags/audio/osc/ags_osc_util.h \
	ags/audio/osc/ags_osc_websocket_connection.h \
	ags/audio/osc/ags_osc_xmlrpc_message.h \
	ags/audio/osc/ags_osc_xmlrpc_server.h

deprecated_libags_audio_osc_c_sources =

libags_audio_osc_c_sources = \
	$(deprecated_libags_audio_osc_c_sources) \
	ags/audio/osc/ags_osc_buffer_util.c \
	ags/audio/osc/ags_osc_builder.c \
	ags/audio/osc/ags_osc_client.c \
	ags/audio/osc/ags_osc_connection.c \
	ags/audio/osc/ags_osc_message.c \
	ags/audio/osc/ags_osc_parser.c \
	ags/audio/osc/ags_osc_response.c \
	ags/audio/osc/ags_osc_server.c \
	ags/audio/osc/ags_osc_util.c \
	ags/audio/osc/ags_osc_websocket_connection.c \
	ags/audio/osc/ags_osc_xmlrpc_message.c \
	ags/audio/osc/ags_osc_xmlrpc_server.c

deprecated_libags_audio_osc_controller_h_sources =

libags_audio_osc_controller_h_sources = \
	$(deprecated_libags_audio_osc_controller_h_sources) \
	ags/audio/osc/controller/ags_osc_controller.h \
	ags/audio/osc/controller/ags_osc_action_controller.h \
	ags/audio/osc/controller/ags_osc_config_controller.h \
	ags/audio/osc/controller/ags_osc_export_controller.h \
	ags/audio/osc/controller/ags_osc_front_controller.h \
	ags/audio/osc/controller/ags_osc_info_controller.h \
	ags/audio/osc/controller/ags_osc_meter_controller.h \
	ags/audio/osc/controller/ags_osc_node_controller.h \
	ags/audio/osc/controller/ags_osc_plugin_controller.h \
	ags/audio/osc/controller/ags_osc_renew_controller.h \
	ags/audio/osc/controller/ags_osc_status_controller.h

deprecated_libags_audio_osc_controller_c_sources =

libags_audio_osc_controller_c_sources = \
	$(deprecated_libags_audio_controller_osc_c_sources) \
	ags/audio/osc/controller/ags_osc_controller.c \
	ags/audio/osc/controller/ags_osc_action_controller.c \
	ags/audio/osc/controller/ags_osc_config_controller.c \
	ags/audio/osc/controller/ags_osc_export_controller.c \
	ags/audio/osc/controller/ags_osc_front_controller.c \
	ags/audio/osc/controller/ags_osc_info_controller.c \
	ags/audio/osc/controller/ags_osc_meter_controller.c \
	ags/audio/osc/controller/ags_osc_node_controller.c \
	ags/audio/osc/controller/ags_osc_plugin_controller.c \
	ags/audio/osc/controller/ags_osc_renew_controller.c \
	ags/audio/osc/controller/ags_osc_status_controller.c

deprecated_libags_audio_osc_xmlrpc_h_sources =

libags_audio_osc_xmlrpc_h_sources = \
	$(deprecated_libags_audio_osc_xmlrpc_h_sources) \
	ags/audio/osc/xmlrpc/ags_osc_xmlrpc_controller.h

deprecated_libags_audio_osc_xmlrpc_c_sources =

libags_audio_osc_xmlrpc_c_sources = \
	$(deprecated_libags_audio_xmlrpc_osc_c_sources) \
	ags/audio/osc/xmlrpc/ags_osc_xmlrpc_controller.c

# libags-audio - alsa
deprecated_libags_audio_alsa_h_sources =

libags_audio_alsa_h_sources = \
	$(deprecated_libags_audio_alsa_h_sources) \
	ags/audio/alsa/ags_alsa_devout.h \
	ags/audio/alsa/ags_alsa_devin.h \
	ags/audio/alsa/ags_alsa_midiin.h

deprecated_libags_audio_alsa_c_sources =

libags_audio_alsa_c_sources = \
	$(deprecated_libags_audio_alsa_c_sources) \
	ags/audio/alsa/ags_alsa_devout.c \
	ags/audio/alsa/ags_alsa_devin.c \
	ags/audio/alsa/ags_alsa_midiin.c

# libags-audio - oss
deprecated_libags_audio_oss_h_sources =

libags_audio_oss_h_sources = \
	$(deprecated_libags_audio_oss_h_sources) \
	ags/audio/oss/ags_oss_devout.h \
	ags/audio/oss/ags_oss_devin.h \
	ags/audio/oss/ags_oss_midiin.h

deprecated_libags_audio_oss_c_sources =

libags_audio_oss_c_sources = \
	$(deprecated_libags_audio_oss_c_sources) \
	ags/audio/oss/ags_oss_devout.c \
	ags/audio/oss/ags_oss_devin.c \
	ags/audio/oss/ags_oss_midiin.c

# libags-audio - jack
deprecated_libags_audio_jack_h_sources =

libags_audio_jack_h_sources = \
	$(deprecated_libags_audio_jack_h_sources) \
	ags/audio/jack/ags_jack_client.h \
	ags/audio/jack/ags_jack_midiin.h \
	ags/audio/jack/ags_jack_devout.h \
	ags/audio/jack/ags_jack_devin.h \
	ags/audio/jack/ags_jack_port.h \
	ags/audio/jack/ags_jack_server.h

deprecated_libags_audio_jack_c_sources =

libags_audio_jack_c_sources = \
	$(deprecated_libags_audio_jack_c_sources) \
	ags/audio/jack/ags_jack_client.c \
	ags/audio/jack/ags_jack_midiin.c \
	ags/audio/jack/ags_jack_devout.c \
	ags/audio/jack/ags_jack_devin.c \
	ags/audio/jack/ags_jack_port.c \
	ags/audio/jack/ags_jack_server.c

# libags-audio - pulse
deprecated_libags_audio_pulse_h_sources =

libags_audio_pulse_h_sources = \
	$(deprecated_libags_audio_pulse_h_sources) \
	ags/audio/pulse/ags_pulse_client.h \
	ags/audio/pulse/ags_pulse_devout.h \
	ags/audio/pulse/ags_pulse_devin.h \
	ags/audio/pulse/ags_pulse_port.h \
	ags/audio/pulse/ags_pulse_server.h

deprecated_libags_audio_pulse_c_sources =

libags_audio_pulse_c_sources = \
	$(deprecated_libags_audio_pulse_c_sources) \
	ags/audio/pulse/ags_pulse_client.c \
	ags/audio/pulse/ags_pulse_devout.c \
	ags/audio/pulse/ags_pulse_devin.c \
	ags/audio/pulse/ags_pulse_port.c \
	ags/audio/pulse/ags_pulse_server.c

# libags-audio - core-audio
deprecated_libags_audio_core_audio_h_sources =

libags_audio_core_audio_h_sources = \
	$(deprecated_libags_audio_core_audio_h_sources) \
	ags/audio/core-audio/ags_core_audio_client.h \
	ags/audio/core-audio/ags_core_audio_midiin.h \
	ags/audio/core-audio/ags_core_audio_devout.h \
	ags/audio/core-audio/ags_core_audio_devin.h \
	ags/audio/core-audio/ags_core_audio_port.h \
	ags/audio/core-audio/ags_core_audio_server.h

deprecated_libags_audio_core_audio_c_sources =

libags_audio_core_audio_c_sources = \
	$(deprecated_libags_audio_core_audio_c_sources) \
	ags/audio/core-audio/ags_core_audio_client.c \
	ags/audio/core-audio/ags_core_audio_midiin.c \
	ags/audio/core-audio/ags_core_audio_devout.c \
	ags/audio/core-audio/ags_core_audio_devin.c \
	ags/audio/core-audio/ags_core_audio_port.c \
	ags/audio/core-audio/ags_core_audio_server.c

# libags-audio - wasapi
deprecated_libags_audio_wasapi_h_sources =

libags_audio_wasapi_h_sources = \
	$(deprecated_libags_audio_wasapi_h_sources) \
	ags/audio/wasapi/ags_wasapi_devout.h \
	ags/audio/wasapi/ags_wasapi_devin.h

deprecated_libags_audio_wasapi_c_sources =

libags_audio_wasapi_c_sources = \
	$(deprecated_libags_audio_wasapi_c_sources) \
	ags/audio/wasapi/ags_wasapi_devout.c \
	ags/audio/wasapi/ags_wasapi_devin.c

# libags-audio - audio-unit
deprecated_libags_audio_audio_unit_h_sources =

libags_audio_audio_unit_h_sources = \
	$(deprecated_libags_audio_audio_unit_h_sources) \
	ags/audio/audio-unit/ags_audio_unit_client.h \
	ags/audio/audio-unit/ags_audio_unit_devin.h \
	ags/audio/audio-unit/ags_audio_unit_devout.h \
	ags/audio/audio-unit/ags_audio_unit_port.h \
	ags/audio/audio-unit/ags_audio_unit_server.h

deprecated_libags_audio_audio_unit_c_sources =

libags_audio_audio_unit_c_sources = \
	$(deprecated_libags_audio_audio_unit_c_sources) \
	ags/audio/audio-unit/ags_audio_unit_client.c \
	ags/audio/audio-unit/ags_audio_unit_devin.c \
	ags/audio/audio-unit/ags_audio_unit_devout.c \
	ags/audio/audio-unit/ags_audio_unit_port.c \
	ags/audio/audio-unit/ags_audio_unit_server.c

# libags-audio - gstreamer
deprecated_libags_audio_gstreamer_h_sources =

libags_audio_gstreamer_h_sources = \
	$(deprecated_libags_audio_gstreamer_h_sources) \
	ags/audio/gstreamer/ags_gstreamer_client.h \
	ags/audio/gstreamer/ags_gstreamer_devout.h \
	ags/audio/gstreamer/ags_gstreamer_devin.h \
	ags/audio/gstreamer/ags_gstreamer_port.h \
	ags/audio/gstreamer/ags_gstreamer_server.h

deprecated_libags_audio_gstreamer_c_sources =

libags_audio_gstreamer_c_sources = \
	$(deprecated_libags_audio_gstreamer_c_sources) \
	ags/audio/gstreamer/ags_gstreamer_client.c \
	ags/audio/gstreamer/ags_gstreamer_devout.c \
	ags/audio/gstreamer/ags_gstreamer_devin.c \
	ags/audio/gstreamer/ags_gstreamer_port.c \
	ags/audio/gstreamer/ags_gstreamer_server.c

# libags-audio - fx
deprecated_libags_audio_fx_h_sources =

libags_audio_fx_h_sources = \
	$(deprecated_libags_audio_fx_h_sources) \
	ags/audio/fx/ags_fx_playback_audio.h \
	ags/audio/fx/ags_fx_playback_audio_processor.h \
	ags/audio/fx/ags_fx_playback_channel.h \
	ags/audio/fx/ags_fx_playback_channel_processor.h \
	ags/audio/fx/ags_fx_playback_recycling.h \
	ags/audio/fx/ags_fx_playback_audio_signal.h \
	ags/audio/fx/ags_fx_buffer_audio.h \
	ags/audio/fx/ags_fx_buffer_audio_processor.h \
	ags/audio/fx/ags_fx_buffer_channel.h \
	ags/audio/fx/ags_fx_buffer_channel_processor.h \
	ags/audio/fx/ags_fx_buffer_recycling.h \
	ags/audio/fx/ags_fx_buffer_audio_signal.h \
	ags/audio/fx/ags_fx_volume_audio.h \
	ags/audio/fx/ags_fx_volume_audio_processor.h \
	ags/audio/fx/ags_fx_volume_channel.h \
	ags/audio/fx/ags_fx_volume_channel_processor.h \
	ags/audio/fx/ags_fx_volume_recycling.h \
	ags/audio/fx/ags_fx_volume_audio_signal.h \
	ags/audio/fx/ags_fx_tremolo_audio.h \
	ags/audio/fx/ags_fx_tremolo_audio_processor.h \
	ags/audio/fx/ags_fx_tremolo_channel.h \
	ags/audio/fx/ags_fx_tremolo_channel_processor.h \
	ags/audio/fx/ags_fx_tremolo_recycling.h \
	ags/audio/fx/ags_fx_tremolo_audio_signal.h \
	ags/audio/fx/ags_fx_lfo_audio.h \
	ags/audio/fx/ags_fx_lfo_audio_processor.h \
	ags/audio/fx/ags_fx_lfo_channel.h \
	ags/audio/fx/ags_fx_lfo_channel_processor.h \
	ags/audio/fx/ags_fx_lfo_recycling.h \
	ags/audio/fx/ags_fx_lfo_audio_signal.h \
	ags/audio/fx/ags_fx_low_pass_audio.h \
	ags/audio/fx/ags_fx_low_pass_audio_processor.h \
	ags/audio/fx/ags_fx_low_pass_channel.h \
	ags/audio/fx/ags_fx_low_pass_channel_processor.h \
	ags/audio/fx/ags_fx_low_pass_recycling.h \
	ags/audio/fx/ags_fx_low_pass_audio_signal.h \
	ags/audio/fx/ags_fx_high_pass_audio.h \
	ags/audio/fx/ags_fx_high_pass_audio_processor.h \
	ags/audio/fx/ags_fx_high_pass_channel.h \
	ags/audio/fx/ags_fx_high_pass_channel_processor.h \
	ags/audio/fx/ags_fx_high_pass_recycling.h \
	ags/audio/fx/ags_fx_high_pass_audio_signal.h \
	ags/audio/fx/ags_fx_eq10_audio.h \
	ags/audio/fx/ags_fx_eq10_audio_processor.h \
	ags/audio/fx/ags_fx_eq10_channel.h \
	ags/audio/fx/ags_fx_eq10_channel_processor.h \
	ags/audio/fx/ags_fx_eq10_recycling.h \
	ags/audio/fx/ags_fx_eq10_audio_signal.h \
	ags/audio/fx/ags_fx_peak_audio.h \
	ags/audio/fx/ags_fx_peak_audio_processor.h \
	ags/audio/fx/ags_fx_peak_channel.h \
	ags/audio/fx/ags_fx_peak_channel_processor.h \
	ags/audio/fx/ags_fx_peak_recycling.h \
	ags/audio/fx/ags_fx_peak_audio_signal.h \
	ags/audio/fx/ags_fx_envelope_audio.h \
	ags/audio/fx/ags_fx_envelope_audio_processor.h \
	ags/audio/fx/ags_fx_envelope_channel.h \
	ags/audio/fx/ags_fx_envelope_channel_processor.h \
	ags/audio/fx/ags_fx_envelope_recycling.h \
	ags/audio/fx/ags_fx_envelope_audio_signal.h \
	ags/audio/fx/ags_fx_wah_wah_audio.h \
	ags/audio/fx/ags_fx_wah_wah_audio_processor.h \
	ags/audio/fx/ags_fx_wah_wah_channel.h \
	ags/audio/fx/ags_fx_wah_wah_channel_processor.h \
	ags/audio/fx/ags_fx_wah_wah_recycling.h \
	ags/audio/fx/ags_fx_wah_wah_audio_signal.h \
	ags/audio/fx/ags_fx_analyse_audio.h \
	ags/audio/fx/ags_fx_analyse_audio_processor.h \
	ags/audio/fx/ags_fx_analyse_channel.h \
	ags/audio/fx/ags_fx_analyse_channel_processor.h \
	ags/audio/fx/ags_fx_analyse_recycling.h \
	ags/audio/fx/ags_fx_analyse_audio_signal.h \
	ags/audio/fx/ags_fx_two_pass_aliase_audio.h \
	ags/audio/fx/ags_fx_two_pass_aliase_audio_processor.h \
	ags/audio/fx/ags_fx_two_pass_aliase_channel.h \
	ags/audio/fx/ags_fx_two_pass_aliase_channel_processor.h \
	ags/audio/fx/ags_fx_two_pass_aliase_recycling.h \
	ags/audio/fx/ags_fx_two_pass_aliase_audio_signal.h \
	ags/audio/fx/ags_fx_pattern_audio.h \
	ags/audio/fx/ags_fx_pattern_audio_processor.h \
	ags/audio/fx/ags_fx_pattern_channel.h \
	ags/audio/fx/ags_fx_pattern_channel_processor.h \
	ags/audio/fx/ags_fx_pattern_recycling.h \
	ags/audio/fx/ags_fx_pattern_audio_signal.h \
	ags/audio/fx/ags_fx_notation_audio.h \
	ags/audio/fx/ags_fx_notation_audio_processor.h \
	ags/audio/fx/ags_fx_notation_channel.h \
	ags/audio/fx/ags_fx_notation_channel_processor.h \
	ags/audio/fx/ags_fx_notation_recycling.h \
	ags/audio/fx/ags_fx_notation_audio_signal.h \
	ags/audio/fx/ags_fx_synth_audio.h \
	ags/audio/fx/ags_fx_synth_audio_processor.h \
	ags/audio/fx/ags_fx_synth_channel.h \
	ags/audio/fx/ags_fx_synth_channel_processor.h \
	ags/audio/fx/ags_fx_synth_recycling.h \
	ags/audio/fx/ags_fx_synth_audio_signal.h \
	ags/audio/fx/ags_fx_fm_synth_audio.h \
	ags/audio/fx/ags_fx_fm_synth_audio_processor.h \
	ags/audio/fx/ags_fx_fm_synth_channel.h \
	ags/audio/fx/ags_fx_fm_synth_channel_processor.h \
	ags/audio/fx/ags_fx_fm_synth_recycling.h \
	ags/audio/fx/ags_fx_fm_synth_audio_signal.h \
	ags/audio/fx/ags_fx_abyss_synth_audio.h \
	ags/audio/fx/ags_fx_abyss_synth_audio_processor.h \
	ags/audio/fx/ags_fx_abyss_synth_channel.h \
	ags/audio/fx/ags_fx_abyss_synth_channel_processor.h \
	ags/audio/fx/ags_fx_abyss_synth_recycling.h \
	ags/audio/fx/ags_fx_abyss_synth_audio_signal.h \
	ags/audio/fx/ags_fx_modular_synth_audio.h \
	ags/audio/fx/ags_fx_modular_synth_audio_processor.h \
	ags/audio/fx/ags_fx_modular_synth_channel.h \
	ags/audio/fx/ags_fx_modular_synth_channel_processor.h \
	ags/audio/fx/ags_fx_modular_synth_recycling.h \
	ags/audio/fx/ags_fx_modular_synth_audio_signal.h \
	ags/audio/fx/ags_fx_raven_synth_audio.h \
	ags/audio/fx/ags_fx_raven_synth_audio_processor.h \
	ags/audio/fx/ags_fx_raven_synth_channel.h \
	ags/audio/fx/ags_fx_raven_synth_channel_processor.h \
	ags/audio/fx/ags_fx_raven_synth_recycling.h \
	ags/audio/fx/ags_fx_raven_synth_audio_signal.h \
	ags/audio/fx/ags_fx_sf2_synth_audio.h \
	ags/audio/fx/ags_fx_sf2_synth_audio_processor.h \
	ags/audio/fx/ags_fx_sf2_synth_channel.h \
	ags/audio/fx/ags_fx_sf2_synth_channel_processor.h \
	ags/audio/fx/ags_fx_sf2_synth_recycling.h \
	ags/audio/fx/ags_fx_sf2_synth_audio_signal.h \
	ags/audio/fx/ags_fx_sfz_synth_audio.h \
	ags/audio/fx/ags_fx_sfz_synth_audio_processor.h \
	ags/audio/fx/ags_fx_sfz_synth_channel.h \
	ags/audio/fx/ags_fx_sfz_synth_channel_processor.h \
	ags/audio/fx/ags_fx_sfz_synth_recycling.h \
	ags/audio/fx/ags_fx_sfz_synth_audio_signal.h \
	ags/audio/fx/ags_fx_star_synth_audio.h \
	ags/audio/fx/ags_fx_star_synth_audio_processor.h \
	ags/audio/fx/ags_fx_star_synth_channel.h \
	ags/audio/fx/ags_fx_star_synth_channel_processor.h \
	ags/audio/fx/ags_fx_star_synth_recycling.h \
	ags/audio/fx/ags_fx_star_synth_audio_signal.h \
	ags/audio/fx/ags_fx_seq_synth_audio.h \
	ags/audio/fx/ags_fx_seq_synth_audio_processor.h \
	ags/audio/fx/ags_fx_seq_synth_channel.h \
	ags/audio/fx/ags_fx_seq_synth_channel_processor.h \
	ags/audio/fx/ags_fx_seq_synth_recycling.h \
	ags/audio/fx/ags_fx_seq_synth_audio_signal.h \
	ags/audio/fx/ags_fx_ladspa_audio.h \
	ags/audio/fx/ags_fx_ladspa_audio_processor.h \
	ags/audio/fx/ags_fx_ladspa_channel.h \
	ags/audio/fx/ags_fx_ladspa_channel_processor.h \
	ags/audio/fx/ags_fx_ladspa_recycling.h \
	ags/audio/fx/ags_fx_ladspa_audio_signal.h \
	ags/audio/fx/ags_fx_dssi_audio.h \
	ags/audio/fx/ags_fx_dssi_audio_processor.h \
	ags/audio/fx/ags_fx_dssi_channel.h \
	ags/audio/fx/ags_fx_dssi_channel_processor.h \
	ags/audio/fx/ags_fx_dssi_recycling.h \
	ags/audio/fx/ags_fx_dssi_audio_signal.h \
	ags/audio/fx/ags_fx_lv2_audio.h \
	ags/audio/fx/ags_fx_lv2_audio_processor.h \
	ags/audio/fx/ags_fx_lv2_channel.h \
	ags/audio/fx/ags_fx_lv2_channel_processor.h \
	ags/audio/fx/ags_fx_lv2_recycling.h \
	ags/audio/fx/ags_fx_lv2_audio_signal.h

if WITH_VST3
libags_audio_fx_h_sources += \
	ags/audio/fx/ags_fx_vst3_audio.h \
	ags/audio/fx/ags_fx_vst3_audio_processor.h \
	ags/audio/fx/ags_fx_vst3_channel.h \
	ags/audio/fx/ags_fx_vst3_channel_processor.h \
	ags/audio/fx/ags_fx_vst3_recycling.h \
	ags/audio/fx/ags_fx_vst3_audio_signal.h
else
EXTRA_DIST += \
	ags/audio/fx/ags_fx_vst3_audio.h \
	ags/audio/fx/ags_fx_vst3_audio_processor.h \
	ags/audio/fx/ags_fx_vst3_channel.h \
	ags/audio/fx/ags_fx_vst3_channel_processor.h \
	ags/audio/fx/ags_fx_vst3_recycling.h \
	ags/audio/fx/ags_fx_vst3_audio_signal.h
endif

if WITH_AUDIO_UNIT_PLUGINS
libags_audio_fx_h_sources += \
	ags/audio/fx/ags_fx_audio_unit_audio.h \
	ags/audio/fx/ags_fx_audio_unit_audio_processor.h \
	ags/audio/fx/ags_fx_audio_unit_channel.h \
	ags/audio/fx/ags_fx_audio_unit_channel_processor.h \
	ags/audio/fx/ags_fx_audio_unit_recycling.h \
	ags/audio/fx/ags_fx_audio_unit_audio_signal.h
else
EXTRA_DIST += \
	ags/audio/fx/ags_fx_audio_unit_audio.h \
	ags/audio/fx/ags_fx_audio_unit_audio_processor.h \
	ags/audio/fx/ags_fx_audio_unit_channel.h \
	ags/audio/fx/ags_fx_audio_unit_channel_processor.h \
	ags/audio/fx/ags_fx_audio_unit_recycling.h \
	ags/audio/fx/ags_fx_audio_unit_audio_signal.h
endif

deprecated_libags_audio_fx_c_sources =

libags_audio_fx_c_sources = \
	$(deprecated_libags_audio_fx_c_sources) \
	ags/audio/fx/ags_fx_playback_audio.c \
	ags/audio/fx/ags_fx_playback_audio_processor.c \
	ags/audio/fx/ags_fx_playback_channel.c \
	ags/audio/fx/ags_fx_playback_channel_processor.c \
	ags/audio/fx/ags_fx_playback_recycling.c \
	ags/audio/fx/ags_fx_playback_audio_signal.c \
	ags/audio/fx/ags_fx_buffer_audio.c \
	ags/audio/fx/ags_fx_buffer_audio_processor.c \
	ags/audio/fx/ags_fx_buffer_channel.c \
	ags/audio/fx/ags_fx_buffer_channel_processor.c \
	ags/audio/fx/ags_fx_buffer_recycling.c \
	ags/audio/fx/ags_fx_buffer_audio_signal.c \
	ags/audio/fx/ags_fx_volume_audio.c \
	ags/audio/fx/ags_fx_volume_audio_processor.c \
	ags/audio/fx/ags_fx_volume_channel.c \
	ags/audio/fx/ags_fx_volume_channel_processor.c \
	ags/audio/fx/ags_fx_volume_recycling.c \
	ags/audio/fx/ags_fx_volume_audio_signal.c \
	ags/audio/fx/ags_fx_tremolo_audio.c \
	ags/audio/fx/ags_fx_tremolo_audio_processor.c \
	ags/audio/fx/ags_fx_tremolo_channel.c \
	ags/audio/fx/ags_fx_tremolo_channel_processor.c \
	ags/audio/fx/ags_fx_tremolo_recycling.c \
	ags/audio/fx/ags_fx_tremolo_audio_signal.c \
	ags/audio/fx/ags_fx_low_pass_audio.c \
	ags/audio/fx/ags_fx_low_pass_audio_processor.c \
	ags/audio/fx/ags_fx_low_pass_channel.c \
	ags/audio/fx/ags_fx_low_pass_channel_processor.c \
	ags/audio/fx/ags_fx_low_pass_recycling.c \
	ags/audio/fx/ags_fx_low_pass_audio_signal.c \
	ags/audio/fx/ags_fx_high_pass_audio.c \
	ags/audio/fx/ags_fx_high_pass_audio_processor.c \
	ags/audio/fx/ags_fx_high_pass_channel.c \
	ags/audio/fx/ags_fx_high_pass_channel_processor.c \
	ags/audio/fx/ags_fx_high_pass_recycling.c \
	ags/audio/fx/ags_fx_high_pass_audio_signal.c \
	ags/audio/fx/ags_fx_lfo_audio.c \
	ags/audio/fx/ags_fx_lfo_audio_processor.c \
	ags/audio/fx/ags_fx_lfo_channel.c \
	ags/audio/fx/ags_fx_lfo_channel_processor.c \
	ags/audio/fx/ags_fx_lfo_recycling.c \
	ags/audio/fx/ags_fx_lfo_audio_signal.c \
	ags/audio/fx/ags_fx_eq10_audio.c \
	ags/audio/fx/ags_fx_eq10_audio_processor.c \
	ags/audio/fx/ags_fx_eq10_channel.c \
	ags/audio/fx/ags_fx_eq10_channel_processor.c \
	ags/audio/fx/ags_fx_eq10_recycling.c \
	ags/audio/fx/ags_fx_eq10_audio_signal.c \
	ags/audio/fx/ags_fx_peak_audio.c \
	ags/audio/fx/ags_fx_peak_audio_processor.c \
	ags/audio/fx/ags_fx_peak_channel.c \
	ags/audio/fx/ags_fx_peak_channel_processor.c \
	ags/audio/fx/ags_fx_peak_recycling.c \
	ags/audio/fx/ags_fx_peak_audio_signal.c \
	ags/audio/fx/ags_fx_envelope_audio.c \
	ags/audio/fx/ags_fx_envelope_audio_processor.c \
	ags/audio/fx/ags_fx_envelope_channel.c \
	ags/audio/fx/ags_fx_envelope_channel_processor.c \
	ags/audio/fx/ags_fx_envelope_recycling.c \
	ags/audio/fx/ags_fx_envelope_audio_signal.c \
	ags/audio/fx/ags_fx_wah_wah_audio.c \
	ags/audio/fx/ags_fx_wah_wah_audio_processor.c \
	ags/audio/fx/ags_fx_wah_wah_channel.c \
	ags/audio/fx/ags_fx_wah_wah_channel_processor.c \
	ags/audio/fx/ags_fx_wah_wah_recycling.c \
	ags/audio/fx/ags_fx_wah_wah_audio_signal.c \
	ags/audio/fx/ags_fx_analyse_audio.c \
	ags/audio/fx/ags_fx_analyse_audio_processor.c \
	ags/audio/fx/ags_fx_analyse_channel.c \
	ags/audio/fx/ags_fx_analyse_channel_processor.c \
	ags/audio/fx/ags_fx_analyse_recycling.c \
	ags/audio/fx/ags_fx_analyse_audio_signal.c \
	ags/audio/fx/ags_fx_two_pass_aliase_audio.c \
	ags/audio/fx/ags_fx_two_pass_aliase_audio_processor.c \
	ags/audio/fx/ags_fx_two_pass_aliase_channel.c \
	ags/audio/fx/ags_fx_two_pass_aliase_channel_processor.c \
	ags/audio/fx/ags_fx_two_pass_aliase_recycling.c \
	ags/audio/fx/ags_fx_two_pass_aliase_audio_signal.c \
	ags/audio/fx/ags_fx_pattern_audio.c \
	ags/audio/fx/ags_fx_pattern_audio_processor.c \
	ags/audio/fx/ags_fx_pattern_channel.c \
	ags/audio/fx/ags_fx_pattern_channel_processor.c \
	ags/audio/fx/ags_fx_pattern_recycling.c \
	ags/audio/fx/ags_fx_pattern_audio_signal.c \
	ags/audio/fx/ags_fx_notation_audio.c \
	ags/audio/fx/ags_fx_notation_audio_processor.c \
	ags/audio/fx/ags_fx_notation_channel.c \
	ags/audio/fx/ags_fx_notation_channel_processor.c \
	ags/audio/fx/ags_fx_notation_recycling.c \
	ags/audio/fx/ags_fx_notation_audio_signal.c \
	ags/audio/fx/ags_fx_synth_audio.c \
	ags/audio/fx/ags_fx_synth_audio_processor.c \
	ags/audio/fx/ags_fx_synth_channel.c \
	ags/audio/fx/ags_fx_synth_channel_processor.c \
	ags/audio/fx/ags_fx_synth_recycling.c \
	ags/audio/fx/ags_fx_synth_audio_signal.c \
	ags/audio/fx/ags_fx_fm_synth_audio.c \
	ags/audio/fx/ags_fx_fm_synth_audio_processor.c \
	ags/audio/fx/ags_fx_fm_synth_channel.c \
	ags/audio/fx/ags_fx_fm_synth_channel_processor.c \
	ags/audio/fx/ags_fx_fm_synth_recycling.c \
	ags/audio/fx/ags_fx_fm_synth_audio_signal.c \
	ags/audio/fx/ags_fx_abyss_synth_audio.c \
	ags/audio/fx/ags_fx_abyss_synth_audio_processor.c \
	ags/audio/fx/ags_fx_abyss_synth_channel.c \
	ags/audio/fx/ags_fx_abyss_synth_channel_processor.c \
	ags/audio/fx/ags_fx_abyss_synth_recycling.c \
	ags/audio/fx/ags_fx_abyss_synth_audio_signal.c \
	ags/audio/fx/ags_fx_modular_synth_audio.c \
	ags/audio/fx/ags_fx_modular_synth_audio_processor.c \
	ags/audio/fx/ags_fx_modular_synth_channel.c \
	ags/audio/fx/ags_fx_modular_synth_channel_processor.c \
	ags/audio/fx/ags_fx_modular_synth_recycling.c \
	ags/audio/fx/ags_fx_modular_synth_audio_signal.c \
	ags/audio/fx/ags_fx_raven_synth_audio.c \
	ags/audio/fx/ags_fx_raven_synth_audio_processor.c \
	ags/audio/fx/ags_fx_raven_synth_channel.c \
	ags/audio/fx/ags_fx_raven_synth_channel_processor.c \
	ags/audio/fx/ags_fx_raven_synth_recycling.c \
	ags/audio/fx/ags_fx_raven_synth_audio_signal.c \
	ags/audio/fx/ags_fx_sf2_synth_audio.c \
	ags/audio/fx/ags_fx_sf2_synth_audio_processor.c \
	ags/audio/fx/ags_fx_sf2_synth_channel.c \
	ags/audio/fx/ags_fx_sf2_synth_channel_processor.c \
	ags/audio/fx/ags_fx_sf2_synth_recycling.c \
	ags/audio/fx/ags_fx_sf2_synth_audio_signal.c \
	ags/audio/fx/ags_fx_sfz_synth_audio.c \
	ags/audio/fx/ags_fx_sfz_synth_audio_processor.c \
	ags/audio/fx/ags_fx_sfz_synth_channel.c \
	ags/audio/fx/ags_fx_sfz_synth_channel_processor.c \
	ags/audio/fx/ags_fx_sfz_synth_recycling.c \
	ags/audio/fx/ags_fx_sfz_synth_audio_signal.c \
	ags/audio/fx/ags_fx_star_synth_audio.c \
	ags/audio/fx/ags_fx_star_synth_audio_processor.c \
	ags/audio/fx/ags_fx_star_synth_channel.c \
	ags/audio/fx/ags_fx_star_synth_channel_processor.c \
	ags/audio/fx/ags_fx_star_synth_recycling.c \
	ags/audio/fx/ags_fx_star_synth_audio_signal.c \
	ags/audio/fx/ags_fx_seq_synth_audio.c \
	ags/audio/fx/ags_fx_seq_synth_audio_processor.c \
	ags/audio/fx/ags_fx_seq_synth_channel.c \
	ags/audio/fx/ags_fx_seq_synth_channel_processor.c \
	ags/audio/fx/ags_fx_seq_synth_recycling.c \
	ags/audio/fx/ags_fx_seq_synth_audio_signal.c \
	ags/audio/fx/ags_fx_ladspa_audio.c \
	ags/audio/fx/ags_fx_ladspa_audio_processor.c \
	ags/audio/fx/ags_fx_ladspa_channel.c \
	ags/audio/fx/ags_fx_ladspa_channel_processor.c \
	ags/audio/fx/ags_fx_ladspa_recycling.c \
	ags/audio/fx/ags_fx_ladspa_audio_signal.c \
	ags/audio/fx/ags_fx_dssi_audio.c \
	ags/audio/fx/ags_fx_dssi_audio_processor.c \
	ags/audio/fx/ags_fx_dssi_channel.c \
	ags/audio/fx/ags_fx_dssi_channel_processor.c \
	ags/audio/fx/ags_fx_dssi_recycling.c \
	ags/audio/fx/ags_fx_dssi_audio_signal.c \
	ags/audio/fx/ags_fx_lv2_audio.c \
	ags/audio/fx/ags_fx_lv2_audio_processor.c \
	ags/audio/fx/ags_fx_lv2_channel.c \
	ags/audio/fx/ags_fx_lv2_channel_processor.c \
	ags/audio/fx/ags_fx_lv2_recycling.c \
	ags/audio/fx/ags_fx_lv2_audio_signal.c

if WITH_VST3
libags_audio_fx_c_sources += \
	ags/audio/fx/ags_fx_vst3_audio.c \
	ags/audio/fx/ags_fx_vst3_audio_processor.c \
	ags/audio/fx/ags_fx_vst3_channel.c \
	ags/audio/fx/ags_fx_vst3_channel_processor.c \
	ags/audio/fx/ags_fx_vst3_recycling.c \
	ags/audio/fx/ags_fx_vst3_audio_signal.c
else
EXTRA_DIST += \
	ags/audio/fx/ags_fx_vst3_audio.c \
	ags/audio/fx/ags_fx_vst3_audio_processor.c \
	ags/audio/fx/ags_fx_vst3_channel.c \
	ags/audio/fx/ags_fx_vst3_channel_processor.c \
	ags/audio/fx/ags_fx_vst3_recycling.c \
	ags/audio/fx/ags_fx_vst3_audio_signal.c
endif

if WITH_AUDIO_UNIT_PLUGINS
libags_audio_fx_c_sources += \
	ags/audio/fx/ags_fx_audio_unit_audio.c \
	ags/audio/fx/ags_fx_audio_unit_audio_processor.c \
	ags/audio/fx/ags_fx_audio_unit_channel.c \
	ags/audio/fx/ags_fx_audio_unit_channel_processor.c \
	ags/audio/fx/ags_fx_audio_unit_recycling.c \
	ags/audio/fx/ags_fx_audio_unit_audio_signal.c
else
EXTRA_DIST += \
	ags/audio/fx/ags_fx_audio_unit_audio.c \
	ags/audio/fx/ags_fx_audio_unit_audio_processor.c \
	ags/audio/fx/ags_fx_audio_unit_channel.c \
	ags/audio/fx/ags_fx_audio_unit_channel_processor.c \
	ags/audio/fx/ags_fx_audio_unit_recycling.c \
	ags/audio/fx/ags_fx_audio_unit_audio_signal.c
endif

# libags-audio - task
deprecated_libags_audio_task_h_sources =

libags_audio_task_h_sources = \
	$(deprecated_libags_audio_task_h_sources) \
	ags/audio/task/ags_add_audio.h \
	ags/audio/task/ags_add_audio_signal.h \
	ags/audio/task/ags_add_note.h \
	ags/audio/task/ags_add_soundcard.h \
	ags/audio/task/ags_apply_presets.h \
	ags/audio/task/ags_apply_sound_config.h \
	ags/audio/task/ags_apply_synth.h \
	ags/audio/task/ags_apply_sfz_instrument.h \
	ags/audio/task/ags_apply_sfz_synth.h \
	ags/audio/task/ags_cancel_audio.h \
	ags/audio/task/ags_cancel_channel.h \
	ags/audio/task/ags_clear_audio_signal.h \
	ags/audio/task/ags_clear_buffer.h \
	ags/audio/task/ags_crop_note.h \
	ags/audio/task/ags_crop_note_256th.h \
	ags/audio/task/ags_export_output.h \
	ags/audio/task/ags_free_selection.h \
	ags/audio/task/ags_link_channel.h \
	ags/audio/task/ags_move_note.h \
	ags/audio/task/ags_move_note_256th.h \
	ags/audio/task/ags_open_file.h \
	ags/audio/task/ags_open_single_file.h \
	ags/audio/task/ags_open_sfz_file.h \
	ags/audio/task/ags_open_wave.h \
	ags/audio/task/ags_remove_audio.h \
	ags/audio/task/ags_remove_audio_signal.h \
	ags/audio/task/ags_remove_note.h \
	ags/audio/task/ags_remove_soundcard.h \
	ags/audio/task/ags_resize_audio.h \
	ags/audio/task/ags_seek_soundcard.h \
	ags/audio/task/ags_set_audio_channels.h \
	ags/audio/task/ags_set_buffer_size.h \
	ags/audio/task/ags_set_device.h \
	ags/audio/task/ags_set_format.h \
	ags/audio/task/ags_set_samplerate.h \
	ags/audio/task/ags_set_presets.h \
	ags/audio/task/ags_start_audio.h \
	ags/audio/task/ags_start_channel.h \
	ags/audio/task/ags_start_sequencer.h \
	ags/audio/task/ags_start_soundcard.h \
	ags/audio/task/ags_stop_sequencer.h \
	ags/audio/task/ags_stop_soundcard.h \
	ags/audio/task/ags_stop_thread.h \
	ags/audio/task/ags_switch_buffer_flag.h \
	ags/audio/task/ags_tic_device.h \
	ags/audio/task/ags_toggle_pattern_bit.h \
	ags/audio/task/ags_apply_bpm.h \
	ags/audio/task/ags_apply_sequencer_length.h \
	ags/audio/task/ags_apply_tact.h \
	ags/audio/task/ags_reset_note.h \
	ags/audio/task/ags_reset_fx_analyse.h \
	ags/audio/task/ags_reset_fx_peak.h \
	ags/audio/task/ags_reset_recall_staging.h \
	ags/audio/task/ags_set_backlog.h \
	ags/audio/task/ags_set_muted.h


if WITH_LIBINSTPATCH
libags_audio_task_h_sources += \
	ags/audio/task/ags_apply_sf2_midi_locale.h \
	ags/audio/task/ags_apply_sf2_synth.h \
	ags/audio/task/ags_open_sf2_instrument.h \
	ags/audio/task/ags_open_sf2_sample.h
else
EXTRA_DIST += \
	ags/audio/task/ags_apply_sf2_midi_locale.h \
	ags/audio/task/ags_apply_sf2_synth.h \
	ags/audio/task/ags_open_sf2_instrument.h \
	ags/audio/task/ags_open_sf2_sample.h
endif

if WITH_VST3
libags_audio_task_h_sources += \
	ags/audio/task/ags_instantiate_vst3_plugin.h \
	ags/audio/task/ags_write_vst3_port.h
else
EXTRA_DIST += \
	ags/audio/task/ags_instantiate_vst3_plugin.h \
	ags/audio/task/ags_write_vst3_port.h
endif

deprecated_libags_audio_task_c_sources =

libags_audio_task_c_sources = \
	$(deprecated_libags_audio_task_c_sources) \
	ags/audio/task/ags_add_audio.c \
	ags/audio/task/ags_add_audio_signal.c \
	ags/audio/task/ags_add_note.c \
	ags/audio/task/ags_add_soundcard.c \
	ags/audio/task/ags_apply_presets.c \
	ags/audio/task/ags_apply_sound_config.c \
	ags/audio/task/ags_apply_synth.c \
	ags/audio/task/ags_apply_sfz_instrument.c \
	ags/audio/task/ags_apply_sfz_synth.c \
	ags/audio/task/ags_cancel_audio.c \
	ags/audio/task/ags_cancel_channel.c \
	ags/audio/task/ags_clear_audio_signal.c \
	ags/audio/task/ags_clear_buffer.c \
	ags/audio/task/ags_crop_note.c \
	ags/audio/task/ags_crop_note_256th.c \
	ags/audio/task/ags_export_output.c \
	ags/audio/task/ags_free_selection.c \
	ags/audio/task/ags_link_channel.c \
	ags/audio/task/ags_move_note.c \
	ags/audio/task/ags_move_note_256th.c \
	ags/audio/task/ags_open_file.c \
	ags/audio/task/ags_open_single_file.c \
	ags/audio/task/ags_open_sfz_file.c \
	ags/audio/task/ags_open_wave.c \
	ags/audio/task/ags_remove_audio.c \
	ags/audio/task/ags_remove_audio_signal.c \
	ags/audio/task/ags_remove_note.c \
	ags/audio/task/ags_remove_soundcard.c \
	ags/audio/task/ags_resize_audio.c \
	ags/audio/task/ags_seek_soundcard.c \
	ags/audio/task/ags_set_audio_channels.c \
	ags/audio/task/ags_set_buffer_size.c \
	ags/audio/task/ags_set_device.c \
	ags/audio/task/ags_set_format.c \
	ags/audio/task/ags_set_samplerate.c \
	ags/audio/task/ags_set_presets.c \
	ags/audio/task/ags_start_audio.c \
	ags/audio/task/ags_start_channel.c \
	ags/audio/task/ags_start_sequencer.c \
	ags/audio/task/ags_start_soundcard.c \
	ags/audio/task/ags_stop_sequencer.c \
	ags/audio/task/ags_stop_soundcard.c \
	ags/audio/task/ags_stop_thread.c \
	ags/audio/task/ags_switch_buffer_flag.c \
	ags/audio/task/ags_tic_device.c \
	ags/audio/task/ags_toggle_pattern_bit.c \
	ags/audio/task/ags_apply_bpm.c \
	ags/audio/task/ags_apply_sequencer_length.c \
	ags/audio/task/ags_apply_tact.c \
	ags/audio/task/ags_reset_note.c \
	ags/audio/task/ags_reset_fx_analyse.c \
	ags/audio/task/ags_reset_fx_peak.c \
	ags/audio/task/ags_reset_recall_staging.c \
	ags/audio/task/ags_set_backlog.c \
	ags/audio/task/ags_set_muted.c

if WITH_LIBINSTPATCH
libags_audio_task_c_sources += \
	ags/audio/task/ags_apply_sf2_midi_locale.c \
	ags/audio/task/ags_apply_sf2_synth.c \
	ags/audio/task/ags_open_sf2_instrument.c \
	ags/audio/task/ags_open_sf2_sample.c
else
EXTRA_DIST += \
	ags/audio/task/ags_apply_sf2_midi_locale.c \
	ags/audio/task/ags_apply_sf2_synth.c \
	ags/audio/task/ags_open_sf2_instrument.c \
	ags/audio/task/ags_open_sf2_sample.c
endif

if WITH_VST3
libags_audio_task_c_sources += \
	ags/audio/task/ags_instantiate_vst3_plugin.c \
	ags/audio/task/ags_write_vst3_port.c
else
EXTRA_DIST += \
	ags/audio/task/ags_instantiate_vst3_plugin.c \
	ags/audio/task/ags_write_vst3_port.c
endif

# libags-gui all files
deprecated_libags_gui_h_sources =

libags_gui_h_sources = \
	$(deprecated_libags_gui_h_sources) \
	ags/widget/ags_cartesian.h \
	ags/widget/ags_dial.h \
	ags/widget/ags_expander.h \
	ags/widget/ags_expander_set.h \
	ags/widget/ags_file_dialog.h \
	ags/widget/ags_file_entry.h \
	ags/widget/ags_file_widget.h \
	ags/widget/ags_icon_link.h \
	ags/widget/ags_indicator.h \
	ags/widget/ags_led.h \
	ags/widget/ags_led_array.h \
	ags/widget/ags_level.h \
	ags/widget/ags_level_box.h \
	ags/widget/ags_input_dialog.h \
	ags/widget/ags_notebook.h \
	ags/widget/ags_piano_keys.h \
	ags/widget/ags_piano.h \
	ags/widget/ags_scrolled_piano.h \
	ags/widget/ags_scale.h \
	ags/widget/ags_scale_box.h \
	ags/widget/ags_scrolled_level_box.h \
	ags/widget/ags_scrolled_scale_box.h \
	ags/widget/ags_tempo.h \
	ags/widget/ags_ruler.h \
	ags/widget/ags_widget_marshal.h

deprecated_libags_gui_c_sources =

libags_gui_c_sources = \
	$(deprecated_libags_gui_c_sources) \
	ags/widget/ags_cartesian.c \
	ags/widget/ags_dial.c \
	ags/widget/ags_expander.c \
	ags/widget/ags_expander_set.c \
	ags/widget/ags_file_dialog.c \
	ags/widget/ags_file_entry.c \
	ags/widget/ags_file_widget.c \
	ags/widget/ags_icon_link.c \
	ags/widget/ags_indicator.c \
	ags/widget/ags_led.c \
	ags/widget/ags_led_array.c \
	ags/widget/ags_level.c \
	ags/widget/ags_level_box.c \
	ags/widget/ags_input_dialog.c \
	ags/widget/ags_notebook.c \
	ags/widget/ags_piano.c \
	ags/widget/ags_scrolled_piano.c \
	ags/widget/ags_scale.c \
	ags/widget/ags_scale_box.c \
	ags/widget/ags_scrolled_scale_box.c \
	ags/widget/ags_scrolled_level_box.c \
	ags/widget/ags_tempo.c \
	ags/widget/ags_ruler.c \
	ags/widget/ags_widget_marshal.c

# libgsequencer all files
deprecated_libgsequencer_h_sources =

libgsequencer_h_sources = \
	$(deprecated_libgsequencer_h_sources) \
	ags/app/ags_animation_window.h \
	ags/app/ags_app_action_util.h \
	ags/app/ags_audio_preferences_callbacks.h \
	ags/app/ags_audio_preferences.h \
	ags/app/ags_bulk_member_callbacks.h \
	ags/app/ags_bulk_member.h \
	ags/app/ags_composite_editor.h \
	ags/app/ags_composite_editor_callbacks.h \
	ags/app/ags_connection_editor.h \
	ags/app/ags_connection_editor_callbacks.h \
	ags/app/ags_connection_editor_dialog.h \
	ags/app/ags_connection_editor_dialog_callbacks.h \
	ags/app/ags_connection_editor_listing.h \
	ags/app/ags_connection_editor_listing_callbacks.h \
	ags/app/ags_connection_editor_pad.h \
	ags/app/ags_connection_editor_pad_callbacks.h \
	ags/app/ags_connection_editor_line.h \
	ags/app/ags_connection_editor_line_callbacks.h \
	ags/app/ags_connection_editor_collection.h \
	ags/app/ags_connection_editor_collection_callbacks.h \
	ags/app/ags_connection_editor_bulk.h \
	ags/app/ags_connection_editor_bulk_callbacks.h \
	ags/app/ags_download_window.h \
	ags/app/ags_download_window_callbacks.h \
	ags/app/ags_effect_bridge_callbacks.h \
	ags/app/ags_effect_bridge.h \
	ags/app/ags_effect_bulk_callbacks.h \
	ags/app/ags_effect_bulk.h \
	ags/app/ags_effect_bulk_entry.h \
	ags/app/ags_effect_line_callbacks.h \
	ags/app/ags_effect_line.h \
	ags/app/ags_effect_pad_callbacks.h \
	ags/app/ags_effect_pad.h \
	ags/app/ags_effect_separator.h \
	ags/app/ags_export_soundcard_callbacks.h \
	ags/app/ags_export_soundcard.h \
	ags/app/ags_export_window_callbacks.h \
	ags/app/ags_export_window.h \
	ags/app/ags_generic_preferences_callbacks.h \
	ags/app/ags_generic_preferences.h \
	ags/app/ags_gsequencer_resource.h \
	ags/app/ags_ladspa_browser_callbacks.h \
	ags/app/ags_ladspa_browser.h \
	ags/app/ags_lv2_browser_callbacks.h \
	ags/app/ags_lv2_browser.h \
	ags/app/ags_line_callbacks.h \
	ags/app/ags_line.h \
	ags/app/ags_line_member.h \
	ags/app/ags_line_member_callbacks.h \
	ags/app/ags_line_member_editor.h \
	ags/app/ags_line_member_editor_callbacks.h \
	ags/app/ags_line_member_editor_entry.h \
	ags/app/ags_line_preset_editor.h \
	ags/app/ags_line_preset_editor_callbacks.h \
	ags/app/ags_link_editor.h \
	ags/app/ags_link_editor_callbacks.h \
	ags/app/ags_machine.h \
	ags/app/ags_machine_counter.h \
	ags/app/ags_machine_counter_manager.h \
	ags/app/ags_machine_util.h \
	ags/app/ags_machine_callbacks.h \
	ags/app/ags_machine_editor.h \
	ags/app/ags_machine_editor_callbacks.h \
	ags/app/ags_machine_editor_dialog.h \
	ags/app/ags_machine_editor_dialog_callbacks.h \
	ags/app/ags_machine_editor_listing.h \
	ags/app/ags_machine_editor_listing_callbacks.h \
	ags/app/ags_machine_editor_pad.h \
	ags/app/ags_machine_editor_pad_callbacks.h \
	ags/app/ags_machine_editor_line.h \
	ags/app/ags_machine_editor_line_callbacks.h \
	ags/app/ags_machine_editor_collection.h \
	ags/app/ags_machine_editor_collection_callbacks.h \
	ags/app/ags_machine_editor_bulk.h \
	ags/app/ags_machine_editor_bulk_callbacks.h \
	ags/app/ags_meta_data_window.h \
	ags/app/ags_midi_cc_dialog.h \
	ags/app/ags_midi_cc_dialog_callbacks.h \
	ags/app/ags_midi_cc_editor.h \
	ags/app/ags_midi_cc_editor_callbacks.h \
	ags/app/ags_midi_dialog_callbacks.h \
	ags/app/ags_midi_dialog.h \
	ags/app/ags_midi_preferences.h \
	ags/app/ags_midi_preferences_callbacks.h \
	ags/app/ags_navigation_callbacks.h \
	ags/app/ags_navigation.h \
	ags/app/ags_online_help_window.h \
	ags/app/ags_online_help_window_callbacks.h \
	ags/app/ags_osc_server_preferences_callbacks.h \
	ags/app/ags_osc_server_preferences.h \
	ags/app/ags_pad.h \
	ags/app/ags_pad_callbacks.h \
	ags/app/ags_pcm_file_dialog.h \
	ags/app/ags_performance_preferences_callbacks.h \
	ags/app/ags_performance_preferences.h \
	ags/app/ags_plugin_browser_callbacks.h \
	ags/app/ags_plugin_browser.h \
	ags/app/ags_plugin_preferences_callbacks.h \
	ags/app/ags_plugin_preferences.h \
	ags/app/ags_port_editor_callbacks.h \
	ags/app/ags_port_editor.h \
	ags/app/ags_preferences_callbacks.h \
	ags/app/ags_preferences.h \
	ags/app/ags_quit_dialog_callbacks.h \
	ags/app/ags_quit_dialog.h \
	ags/app/ags_resize_editor.h \
	ags/app/ags_sequencer_editor_callbacks.h \
	ags/app/ags_sequencer_editor.h \
	ags/app/ags_server_preferences_callbacks.h \
	ags/app/ags_server_preferences.h \
	ags/app/ags_soundcard_editor_callbacks.h \
	ags/app/ags_soundcard_editor.h \
	ags/app/ags_ui_enums.h \
	ags/app/ags_ui_provider.h \
	ags/app/ags_window.h \
	ags/app/ags_window_callbacks.h \
	ags/app/ags_gsequencer_application.h \
	ags/app/ags_gsequencer_application_callbacks.h \
	ags/app/ags_gsequencer_application_context.h

if WITH_VST3
libgsequencer_h_sources += \
	ags/app/ags_vst3_browser_callbacks.h \
	ags/app/ags_vst3_browser.h
else
EXTRA_DIST += \
	ags/app/ags_vst3_browser_callbacks.h \
	ags/app/ags_vst3_browser.h
endif

deprecated_libgsequencer_c_sources =

libgsequencer_c_sources = \
	$(deprecated_libgsequencer_c_sources) \
	ags/app/ags_animation_window.c \
	ags/app/ags_app_action_util.c \
	ags/app/ags_audio_preferences.c \
	ags/app/ags_audio_preferences_callbacks.c \
	ags/app/ags_bulk_member.c \
	ags/app/ags_bulk_member_callbacks.c \
	ags/app/ags_composite_editor.c \
	ags/app/ags_composite_editor_callbacks.c \
	ags/app/ags_connection_editor.c \
	ags/app/ags_connection_editor_callbacks.c \
	ags/app/ags_connection_editor_dialog.c \
	ags/app/ags_connection_editor_dialog_callbacks.c \
	ags/app/ags_connection_editor_listing.c \
	ags/app/ags_connection_editor_listing_callbacks.c \
	ags/app/ags_connection_editor_pad.c \
	ags/app/ags_connection_editor_pad_callbacks.c \
	ags/app/ags_connection_editor_line.c \
	ags/app/ags_connection_editor_line_callbacks.c \
	ags/app/ags_connection_editor_collection.c \
	ags/app/ags_connection_editor_collection_callbacks.c \
	ags/app/ags_connection_editor_bulk.c \
	ags/app/ags_connection_editor_bulk_callbacks.c \
	ags/app/ags_download_window.c \
	ags/app/ags_download_window_callbacks.c \
	ags/app/ags_effect_bridge.c \
	ags/app/ags_effect_bridge_callbacks.c \
	ags/app/ags_effect_bulk.c \
	ags/app/ags_effect_bulk_entry.c \
	ags/app/ags_effect_bulk_callbacks.c \
	ags/app/ags_effect_line.c \
	ags/app/ags_effect_line_callbacks.c \
	ags/app/ags_effect_pad.c \
	ags/app/ags_effect_pad_callbacks.c \
	ags/app/ags_effect_separator.c \
	ags/app/ags_export_soundcard.c \
	ags/app/ags_export_soundcard_callbacks.c \
	ags/app/ags_export_window.c \
	ags/app/ags_export_window_callbacks.c \
	ags/app/ags_generic_preferences.c \
	ags/app/ags_generic_preferences_callbacks.c \
	ags/app/ags_gsequencer_resource.c \
	ags/app/ags_ladspa_browser.c \
	ags/app/ags_ladspa_browser_callbacks.c \
	ags/app/ags_lv2_browser.c \
	ags/app/ags_lv2_browser_callbacks.c \
	ags/app/ags_line.c \
	ags/app/ags_line_callbacks.c \
	ags/app/ags_line_member.c \
	ags/app/ags_line_member_callbacks.c \
	ags/app/ags_line_member_editor.c \
	ags/app/ags_line_member_editor_callbacks.c \
	ags/app/ags_line_member_editor_entry.c \
	ags/app/ags_line_preset_editor.c \
	ags/app/ags_line_preset_editor_callbacks.c \
	ags/app/ags_link_editor.c \
	ags/app/ags_link_editor_callbacks.c \
	ags/app/ags_machine.c \
	ags/app/ags_machine_counter.c \
	ags/app/ags_machine_counter_manager.c \
	ags/app/ags_machine_util.c \
	ags/app/ags_machine_callbacks.c \
	ags/app/ags_machine_editor.c \
	ags/app/ags_machine_editor_callbacks.c \
	ags/app/ags_machine_editor_bulk.c \
	ags/app/ags_machine_editor_bulk_callbacks.c \
	ags/app/ags_machine_editor_dialog.c \
	ags/app/ags_machine_editor_dialog_callbacks.c \
	ags/app/ags_machine_editor_collection.c \
	ags/app/ags_machine_editor_collection_callbacks.c \
	ags/app/ags_machine_editor_listing.c \
	ags/app/ags_machine_editor_listing_callbacks.c \
	ags/app/ags_machine_editor_pad.c \
	ags/app/ags_machine_editor_pad_callbacks.c \
	ags/app/ags_machine_editor_line.c \
	ags/app/ags_machine_editor_line_callbacks.c \
	ags/app/ags_meta_data_window.c \
	ags/app/ags_midi_cc_dialog.c \
	ags/app/ags_midi_cc_dialog_callbacks.c \
	ags/app/ags_midi_cc_editor.c \
	ags/app/ags_midi_cc_editor_callbacks.c \
	ags/app/ags_midi_dialog.c \
	ags/app/ags_midi_dialog_callbacks.c \
	ags/app/ags_midi_preferences.c \
	ags/app/ags_midi_preferences_callbacks.c \
	ags/app/ags_navigation.c \
	ags/app/ags_navigation_callbacks.c \
	ags/app/ags_online_help_window.c \
	ags/app/ags_online_help_window_callbacks.c \
	ags/app/ags_osc_server_preferences_callbacks.c \
	ags/app/ags_osc_server_preferences.c \
	ags/app/ags_pad.c \
	ags/app/ags_pad_callbacks.c \
	ags/app/ags_pcm_file_dialog.c \
	ags/app/ags_performance_preferences.c \
	ags/app/ags_performance_preferences_callbacks.c \
	ags/app/ags_plugin_browser.c \
	ags/app/ags_plugin_browser_callbacks.c \
	ags/app/ags_plugin_preferences.c \
	ags/app/ags_plugin_preferences_callbacks.c \
	ags/app/ags_port_editor_callbacks.c \
	ags/app/ags_port_editor.c \
	ags/app/ags_preferences.c \
	ags/app/ags_preferences_callbacks.c \
	ags/app/ags_quit_dialog_callbacks.c \
	ags/app/ags_quit_dialog.c \
	ags/app/ags_resize_editor.c \
	ags/app/ags_sequencer_editor_callbacks.c \
	ags/app/ags_sequencer_editor.c \
	ags/app/ags_server_preferences.c \
	ags/app/ags_server_preferences_callbacks.c \
	ags/app/ags_ui_enums.c \
	ags/app/ags_ui_provider.c \
	ags/app/ags_window.c \
	ags/app/ags_soundcard_editor_callbacks.c \
	ags/app/ags_soundcard_editor.c \
	ags/app/ags_window_callbacks.c \
	ags/app/ags_gsequencer_application.c \
	ags/app/ags_gsequencer_application_callbacks.c \
	ags/app/ags_gsequencer_application_context.c

if WITH_VST3
libgsequencer_c_sources += \
	ags/app/ags_vst3_browser_callbacks.c \
	ags/app/ags_vst3_browser.c
else
EXTRA_DIST += \
	ags/app/ags_vst3_browser_callbacks.c \
	ags/app/ags_vst3_browser.c
endif

# libgsequencer - OSC conotroller
deprecated_libgsequencer_osc_controller_h_sources =

libgsequencer_osc_controller_h_sources = \
	$(deprecated_libgsequencer_osc_controller_h_sources) \
	ags/app/osc/controller/ags_ui_osc_renew_controller.h

deprecated_libgsequencer_osc_controller_c_sources =

libgsequencer_osc_controller_c_sources = \
	$(deprecated_libgsequencer_osc_controller_c_sources) \
	ags/app/osc/controller/ags_ui_osc_renew_controller.c

# libgsequencer - file
deprecated_libgsequencer_file_h_sources =

libgsequencer_file_h_sources = \
	$(deprecated_libgsequencer_file_h_sources) \
	ags/app/file/ags_simple_file.h

deprecated_libgsequencer_file_c_sources =

libgsequencer_file_c_sources = \
	$(deprecated_libgsequencer_file_c_sources) \
	ags/app/file/ags_simple_file.c

# libgsequencer - task
deprecated_libgsequencer_task_h_sources =

libgsequencer_task_h_sources = \
	$(deprecated_libgsequencer_task_h_sources) \
	ags/app/task/ags_simple_file_read.h \
	ags/app/task/ags_simple_file_write.h

deprecated_libgsequencer_task_c_sources =

libgsequencer_task_c_sources = \
	$(deprecated_libgsequencer_task_c_sources) \
	ags/app/task/ags_simple_file_read.c \
	ags/app/task/ags_simple_file_write.c

# libgsequencer - import
deprecated_libgsequencer_import_h_sources =

libgsequencer_import_h_sources = \
	$(deprecated_libgsequencer_import_h_sources) \
	ags/app/import/ags_midi_import_wizard.h \
	ags/app/import/ags_midi_import_wizard_callbacks.h \
	ags/app/import/ags_track_collection.h \
	ags/app/import/ags_track_collection_callbacks.h \
	ags/app/import/ags_track_mapper.h \
	ags/app/import/ags_track_mapper_callbacks.h

deprecated_libgsequencer_import_c_sources =

libgsequencer_import_c_sources = \
	$(deprecated_libgsequencer_import_c_sources) \
	ags/app/import/ags_midi_import_wizard.c \
	ags/app/import/ags_midi_import_wizard_callbacks.c \
	ags/app/import/ags_track_collection.c \
	ags/app/import/ags_track_collection_callbacks.c \
	ags/app/import/ags_track_mapper.c \
	ags/app/import/ags_track_mapper_callbacks.c

# libgsequencer - export
deprecated_libgsequencer_export_h_sources =

libgsequencer_export_h_sources = \
	$(deprecated_libgsequencer_export_h_sources) \
	ags/app/export/ags_midi_export_wizard.h \
	ags/app/export/ags_midi_export_wizard_callbacks.h \
	ags/app/export/ags_machine_collection.h \
	ags/app/export/ags_machine_collection_callbacks.h \
	ags/app/export/ags_machine_mapper.h \
	ags/app/export/ags_machine_mapper_callbacks.h \
	ags/app/export/ags_wave_export_dialog.h \
	ags/app/export/ags_wave_export_dialog_callbacks.h

deprecated_libgsequencer_export_c_sources =

libgsequencer_export_c_sources = \
	$(deprecated_libgsequencer_export_c_sources) \
	ags/app/export/ags_midi_export_wizard.c \
	ags/app/export/ags_midi_export_wizard_callbacks.c \
	ags/app/export/ags_machine_collection.c \
	ags/app/export/ags_machine_collection_callbacks.c \
	ags/app/export/ags_machine_mapper.c \
	ags/app/export/ags_machine_mapper_callbacks.c \
	ags/app/export/ags_wave_export_dialog.c \
	ags/app/export/ags_wave_export_dialog_callbacks.c

# libgsequencer - machine
deprecated_libgsequencer_machine_h_sources =

libgsequencer_machine_h_sources = \
	$(deprecated_libgsequencer_machine_h_sources) \
	ags/app/machine/ags_audiorec.h \
	ags/app/machine/ags_audiorec_callbacks.h \
	ags/app/machine/ags_cell_pattern_callbacks.h \
	ags/app/machine/ags_cell_pattern.h \
	ags/app/machine/ags_desk_callbacks.h \
	ags/app/machine/ags_desk.h \
	ags/app/machine/ags_desk_file_chooser.h \
	ags/app/machine/ags_desk_pad_callbacks.h \
	ags/app/machine/ags_desk_pad.h \
	ags/app/machine/ags_drum_callbacks.h \
	ags/app/machine/ags_drum.h \
	ags/app/machine/ags_drum_input_line_callbacks.h \
	ags/app/machine/ags_drum_input_line.h \
	ags/app/machine/ags_drum_input_pad_callbacks.h \
	ags/app/machine/ags_drum_input_pad.h \
	ags/app/machine/ags_drum_output_line_callbacks.h \
	ags/app/machine/ags_drum_output_line.h \
	ags/app/machine/ags_drum_output_pad_callbacks.h \
	ags/app/machine/ags_drum_output_pad.h \
	ags/app/machine/ags_dssi_bridge_callbacks.h \
	ags/app/machine/ags_dssi_bridge.h \
	ags/app/machine/ags_equalizer10.h \
	ags/app/machine/ags_equalizer10_callbacks.h \
	ags/app/machine/ags_hybrid_fm_synth_callbacks.h \
	ags/app/machine/ags_hybrid_fm_synth.h \
	ags/app/machine/ags_fm_oscillator_callbacks.h \
	ags/app/machine/ags_fm_oscillator.h \
	ags/app/machine/ags_fm_syncsynth.h \
	ags/app/machine/ags_fm_syncsynth_callbacks.h \
	ags/app/machine/ags_fm_synth.h \
	ags/app/machine/ags_fm_synth_callbacks.h \
	ags/app/machine/ags_fm_synth_input_pad.h \
	ags/app/machine/ags_fm_synth_input_line.h \
	ags/app/machine/ags_fm_synth_input_line_callbacks.h \
	ags/app/machine/ags_hybrid_synth.h \
	ags/app/machine/ags_hybrid_synth_callbacks.h \
	ags/app/machine/ags_ladspa_bridge_callbacks.h \
	ags/app/machine/ags_ladspa_bridge.h \
	ags/app/machine/ags_live_dssi_bridge_callbacks.h \
	ags/app/machine/ags_live_dssi_bridge.h \
	ags/app/machine/ags_live_lv2_bridge_callbacks.h \
	ags/app/machine/ags_live_lv2_bridge.h \
	ags/app/machine/ags_lv2_bridge_callbacks.h \
	ags/app/machine/ags_lv2_bridge.h \
	ags/app/machine/ags_matrix_callbacks.h \
	ags/app/machine/ags_matrix.h \
	ags/app/machine/ags_matrix_bridge_callbacks.h \
	ags/app/machine/ags_matrix_bridge.h \
	ags/app/machine/ags_matrix_bulk_input_callbacks.h \
	ags/app/machine/ags_matrix_bulk_input.h \
	ags/app/machine/ags_mixer_callbacks.h \
	ags/app/machine/ags_mixer.h \
	ags/app/machine/ags_mixer_input_line.h \
	ags/app/machine/ags_mixer_input_pad.h \
	ags/app/machine/ags_oscillator_callbacks.h \
	ags/app/machine/ags_oscillator.h \
	ags/app/machine/ags_panel_callbacks.h \
	ags/app/machine/ags_panel.h \
	ags/app/machine/ags_panel_input_line.h \
	ags/app/machine/ags_panel_input_line_callbacks.h \
	ags/app/machine/ags_panel_input_pad.h \
	ags/app/machine/ags_pattern_box_callbacks.h \
	ags/app/machine/ags_pattern_box.h \
	ags/app/machine/ags_pitch_sampler.h \
	ags/app/machine/ags_pitch_sampler_callbacks.h \
	ags/app/machine/ags_pitch_sampler_file.h \
	ags/app/machine/ags_pitch_sampler_file_callbacks.h \
	ags/app/machine/ags_modulation_matrix.h \
	ags/app/machine/ags_modulation_matrix_callbacks.h \
	ags/app/machine/ags_modular_synth.h \
	ags/app/machine/ags_modular_synth_callbacks.h \
	ags/app/machine/ags_raven_synth.h \
	ags/app/machine/ags_raven_synth_callbacks.h \
	ags/app/machine/ags_abyss_synth.h \
	ags/app/machine/ags_abyss_synth_callbacks.h \
	ags/app/machine/ags_sfz_synth.h \
	ags/app/machine/ags_sfz_synth_callbacks.h \
	ags/app/machine/ags_synth_callbacks.h \
	ags/app/machine/ags_syncsynth.h \
	ags/app/machine/ags_syncsynth_callbacks.h \
	ags/app/machine/ags_synth.h \
	ags/app/machine/ags_synth_input_line.h \
	ags/app/machine/ags_synth_input_line_callbacks.h \
	ags/app/machine/ags_synth_input_pad.h \
	ags/app/machine/ags_spectrometer.h \
	ags/app/machine/ags_spectrometer_callbacks.h \
	ags/app/machine/ags_stargazer_synth.h \
	ags/app/machine/ags_stargazer_synth_callbacks.h \
	ags/app/machine/ags_quantum_synth.h \
	ags/app/machine/ags_quantum_synth_callbacks.h

if WITH_LIBINSTPATCH
libgsequencer_machine_h_sources += \
	ags/app/machine/ags_ffplayer_callbacks.h \
	ags/app/machine/ags_ffplayer.h \
	ags/app/machine/ags_ffplayer_bridge_callbacks.h \
	ags/app/machine/ags_ffplayer_bridge.h \
	ags/app/machine/ags_ffplayer_bulk_input_callbacks.h \
	ags/app/machine/ags_ffplayer_bulk_input.h \
	ags/app/machine/ags_ffplayer_input_line_callbacks.h \
	ags/app/machine/ags_ffplayer_input_line.h \
	ags/app/machine/ags_ffplayer_input_pad_callbacks.h \
	ags/app/machine/ags_ffplayer_input_pad.h \
	ags/app/machine/ags_sf2_synth_callbacks.h \
	ags/app/machine/ags_sf2_synth.h
else
EXTRA_DIST += \
	ags/app/machine/ags_ffplayer_callbacks.h \
	ags/app/machine/ags_ffplayer.h \
	ags/app/machine/ags_ffplayer_bridge_callbacks.h \
	ags/app/machine/ags_ffplayer_bridge.h \
	ags/app/machine/ags_ffplayer_bulk_input_callbacks.h \
	ags/app/machine/ags_ffplayer_bulk_input.h \
	ags/app/machine/ags_ffplayer_input_line_callbacks.h \
	ags/app/machine/ags_ffplayer_input_line.h \
	ags/app/machine/ags_ffplayer_input_pad_callbacks.h \
	ags/app/machine/ags_ffplayer_input_pad.h \
	ags/app/machine/ags_sf2_synth_callbacks.h \
	ags/app/machine/ags_sf2_synth.h
endif

if WITH_VST3
libgsequencer_machine_h_sources += \
	ags/app/machine/ags_live_vst3_bridge_callbacks.h \
	ags/app/machine/ags_live_vst3_bridge.h \
	ags/app/machine/ags_vst3_bridge_callbacks.h \
	ags/app/machine/ags_vst3_bridge.h
else
EXTRA_DIST += \
	ags/app/machine/ags_live_vst3_bridge_callbacks.h \
	ags/app/machine/ags_live_vst3_bridge.h \
	ags/app/machine/ags_vst3_bridge_callbacks.h \
	ags/app/machine/ags_vst3_bridge.h
endif

if WITH_AUDIO_UNIT_PLUGINS
libgsequencer_machine_h_sources += \
	ags/app/machine/ags_audio_unit_bridge_callbacks.h \
	ags/app/machine/ags_audio_unit_plugin_window_controller.h \
	ags/app/machine/ags_audio_unit_bridge.h
else
EXTRA_DIST += \
	ags/app/machine/ags_audio_unit_bridge_callbacks.h \
	ags/app/machine/ags_audio_unit_plugin_window_controller.h \
	ags/app/machine/ags_audio_unit_bridge.h
endif

deprecated_libgsequencer_machine_c_sources =

libgsequencer_machine_c_sources = \
	$(deprecated_libgsequencer_machine_c_sources) \
	ags/app/machine/ags_audiorec.c \
	ags/app/machine/ags_audiorec_callbacks.c \
	ags/app/machine/ags_cell_pattern.c \
	ags/app/machine/ags_cell_pattern_callbacks.c \
	ags/app/machine/ags_desk_callbacks.c \
	ags/app/machine/ags_desk.c \
	ags/app/machine/ags_desk_file_chooser.c \
	ags/app/machine/ags_desk_pad_callbacks.c \
	ags/app/machine/ags_desk_pad.c \
	ags/app/machine/ags_drum.c \
	ags/app/machine/ags_drum_callbacks.c \
	ags/app/machine/ags_drum_input_line.c \
	ags/app/machine/ags_drum_input_line_callbacks.c \
	ags/app/machine/ags_drum_input_pad.c \
	ags/app/machine/ags_drum_input_pad_callbacks.c \
	ags/app/machine/ags_drum_output_line.c \
	ags/app/machine/ags_drum_output_line_callbacks.c \
	ags/app/machine/ags_drum_output_pad.c \
	ags/app/machine/ags_drum_output_pad_callbacks.c \
	ags/app/machine/ags_dssi_bridge.c \
	ags/app/machine/ags_dssi_bridge_callbacks.c \
	ags/app/machine/ags_equalizer10.c \
	ags/app/machine/ags_equalizer10_callbacks.c \
	ags/app/machine/ags_hybrid_fm_synth.c \
	ags/app/machine/ags_hybrid_fm_synth_callbacks.c \
	ags/app/machine/ags_fm_oscillator_callbacks.c \
	ags/app/machine/ags_fm_oscillator.c \
	ags/app/machine/ags_fm_syncsynth.c \
	ags/app/machine/ags_fm_syncsynth_callbacks.c \
	ags/app/machine/ags_fm_synth.c \
	ags/app/machine/ags_fm_synth_callbacks.c \
	ags/app/machine/ags_fm_synth_input_pad.c \
	ags/app/machine/ags_fm_synth_input_line.c \
	ags/app/machine/ags_fm_synth_input_line_callbacks.c \
	ags/app/machine/ags_hybrid_synth.c \
	ags/app/machine/ags_hybrid_synth_callbacks.c \
	ags/app/machine/ags_ladspa_bridge.c \
	ags/app/machine/ags_ladspa_bridge_callbacks.c \
	ags/app/machine/ags_live_dssi_bridge.c \
	ags/app/machine/ags_live_dssi_bridge_callbacks.c \
	ags/app/machine/ags_live_lv2_bridge.c \
	ags/app/machine/ags_live_lv2_bridge_callbacks.c \
	ags/app/machine/ags_lv2_bridge.c \
	ags/app/machine/ags_lv2_bridge_callbacks.c \
	ags/app/machine/ags_matrix.c \
	ags/app/machine/ags_matrix_callbacks.c \
	ags/app/machine/ags_matrix_bridge.c \
	ags/app/machine/ags_matrix_bridge_callbacks.c \
	ags/app/machine/ags_matrix_bulk_input.c \
	ags/app/machine/ags_matrix_bulk_input_callbacks.c \
	ags/app/machine/ags_mixer.c \
	ags/app/machine/ags_mixer_callbacks.c \
	ags/app/machine/ags_mixer_input_line.c \
	ags/app/machine/ags_mixer_input_pad.c \
	ags/app/machine/ags_oscillator.c \
	ags/app/machine/ags_oscillator_callbacks.c \
	ags/app/machine/ags_panel.c \
	ags/app/machine/ags_panel_callbacks.c \
	ags/app/machine/ags_panel_input_line.c \
	ags/app/machine/ags_panel_input_line_callbacks.c \
	ags/app/machine/ags_panel_input_pad.c \
	ags/app/machine/ags_pattern_box_callbacks.c \
	ags/app/machine/ags_pattern_box.c \
	ags/app/machine/ags_pitch_sampler.c \
	ags/app/machine/ags_pitch_sampler_callbacks.c \
	ags/app/machine/ags_pitch_sampler_file.c \
	ags/app/machine/ags_pitch_sampler_file_callbacks.c \
	ags/app/machine/ags_modulation_matrix.c \
	ags/app/machine/ags_modulation_matrix_callbacks.c \
	ags/app/machine/ags_modular_synth.c \
	ags/app/machine/ags_modular_synth_callbacks.c \
	ags/app/machine/ags_raven_synth.c \
	ags/app/machine/ags_raven_synth_callbacks.c \
	ags/app/machine/ags_abyss_synth.c \
	ags/app/machine/ags_abyss_synth_callbacks.c \
	ags/app/machine/ags_sfz_synth.c \
	ags/app/machine/ags_sfz_synth_callbacks.c \
	ags/app/machine/ags_syncsynth.c \
	ags/app/machine/ags_syncsynth_callbacks.c \
	ags/app/machine/ags_synth.c \
	ags/app/machine/ags_synth_callbacks.c \
	ags/app/machine/ags_synth_input_line.c \
	ags/app/machine/ags_synth_input_line_callbacks.c \
	ags/app/machine/ags_synth_input_pad.c \
	ags/app/machine/ags_spectrometer.c \
	ags/app/machine/ags_spectrometer_callbacks.c \
	ags/app/machine/ags_stargazer_synth.c \
	ags/app/machine/ags_stargazer_synth_callbacks.c \
	ags/app/machine/ags_quantum_synth.c \
	ags/app/machine/ags_quantum_synth_callbacks.c

if WITH_LIBINSTPATCH
libgsequencer_machine_c_sources += \
	ags/app/machine/ags_ffplayer.c \
	ags/app/machine/ags_ffplayer_callbacks.c \
	ags/app/machine/ags_ffplayer_bridge.c \
	ags/app/machine/ags_ffplayer_bridge_callbacks.c \
	ags/app/machine/ags_ffplayer_bulk_input.c \
	ags/app/machine/ags_ffplayer_bulk_input_callbacks.c \
	ags/app/machine/ags_ffplayer_input_line.c \
	ags/app/machine/ags_ffplayer_input_line_callbacks.c \
	ags/app/machine/ags_ffplayer_input_pad.c \
	ags/app/machine/ags_ffplayer_input_pad_callbacks.c \
	ags/app/machine/ags_sf2_synth.c \
	ags/app/machine/ags_sf2_synth_callbacks.c
else
EXTRA_DIST += \
	ags/app/machine/ags_ffplayer.c \
	ags/app/machine/ags_ffplayer_callbacks.c \
	ags/app/machine/ags_ffplayer_bridge.c \
	ags/app/machine/ags_ffplayer_bridge_callbacks.c \
	ags/app/machine/ags_ffplayer_bulk_input.c \
	ags/app/machine/ags_ffplayer_bulk_input_callbacks.c \
	ags/app/machine/ags_ffplayer_input_line.c \
	ags/app/machine/ags_ffplayer_input_line_callbacks.c \
	ags/app/machine/ags_ffplayer_input_pad.c \
	ags/app/machine/ags_ffplayer_input_pad_callbacks.c \
	ags/app/machine/ags_sf2_synth.c \
	ags/app/machine/ags_sf2_synth_callbacks.c
endif

if WITH_VST3
libgsequencer_machine_c_sources += \
	ags/app/machine/ags_live_vst3_bridge.c \
	ags/app/machine/ags_live_vst3_bridge_callbacks.c \
	ags/app/machine/ags_vst3_bridge.c \
	ags/app/machine/ags_vst3_bridge_callbacks.c
else
EXTRA_DIST += \
	ags/app/machine/ags_live_vst3_bridge.c \
	ags/app/machine/ags_live_vst3_bridge_callbacks.c \
	ags/app/machine/ags_vst3_bridge.c \
	ags/app/machine/ags_vst3_bridge_callbacks.c
endif

if WITH_AUDIO_UNIT_PLUGINS
libgsequencer_machine_c_sources += \
	ags/app/machine/ags_audio_unit_bridge.c \
	ags/app/machine/ags_audio_unit_plugin_window_controller.c \
	ags/app/machine/ags_audio_unit_bridge_callbacks.c
else
EXTRA_DIST += \
	ags/app/machine/ags_audio_unit_bridge.c \
	ags/app/machine/ags_audio_unit_plugin_window_controller.c \
	ags/app/machine/ags_audio_unit_bridge_callbacks.c
endif

# libgsequencer - editor
deprecated_libgsequencer_editor_h_sources =

libgsequencer_editor_h_sources = \
	$(deprecated_libgsequencer_editor_h_sources) \
	ags/app/editor/ags_add_sheet_page_dialog_callbacks.h \
	ags/app/editor/ags_add_sheet_page_dialog.h \
	ags/app/editor/ags_automation_edit_callbacks.h \
	ags/app/editor/ags_automation_edit_box.h \
	ags/app/editor/ags_automation_edit.h \
	ags/app/editor/ags_automation_meta_callbacks.h \
	ags/app/editor/ags_automation_meta.h \
	ags/app/editor/ags_composite_edit.h \
	ags/app/editor/ags_composite_edit_callbacks.h \
	ags/app/editor/ags_composite_toolbar.h \
	ags/app/editor/ags_composite_toolbar_callbacks.h \
	ags/app/editor/ags_crop_note_popover_callbacks.h \
	ags/app/editor/ags_crop_note_popover.h \
	ags/app/editor/ags_editor_history.h \
	ags/app/editor/ags_envelope_dialog_callbacks.h \
	ags/app/editor/ags_envelope_dialog.h \
	ags/app/editor/ags_envelope_editor_callbacks.h \
	ags/app/editor/ags_envelope_editor.h \
	ags/app/editor/ags_envelope_info_callbacks.h \
	ags/app/editor/ags_envelope_info.h \
	ags/app/editor/ags_import_notation_smf_popover.h \
	ags/app/editor/ags_machine_radio_button.h \
	ags/app/editor/ags_machine_radio_button_callbacks.h \
	ags/app/editor/ags_machine_selection.h \
	ags/app/editor/ags_machine_selector_callbacks.h \
	ags/app/editor/ags_machine_selector.h \
	ags/app/editor/ags_move_note_popover_callbacks.h \
	ags/app/editor/ags_move_note_popover.h \
	ags/app/editor/ags_notation_edit_callbacks.h \
	ags/app/editor/ags_notation_edit.h \
	ags/app/editor/ags_notation_meta_callbacks.h \
	ags/app/editor/ags_notation_meta.h \
	ags/app/editor/ags_pattern_envelope_callbacks.h \
	ags/app/editor/ags_pattern_envelope.h \
	ags/app/editor/ags_position_automation_cursor_popover.h \
	ags/app/editor/ags_position_notation_cursor_popover.h \
	ags/app/editor/ags_position_sheet_cursor_dialog.h \
	ags/app/editor/ags_position_sheet_cursor_dialog_callbacks.h \
	ags/app/editor/ags_position_wave_cursor_popover.h \
	ags/app/editor/ags_preset_dialog_callbacks.h \
	ags/app/editor/ags_preset_dialog.h \
	ags/app/editor/ags_preset_editor_callbacks.h \
	ags/app/editor/ags_preset_editor.h \
	ags/app/editor/ags_ramp_acceleration_popover.h \
	ags/app/editor/ags_ramp_acceleration_popover_callbacks.h \
	ags/app/editor/ags_ramp_marker_popover.h \
	ags/app/editor/ags_ramp_marker_popover_callbacks.h \
	ags/app/editor/ags_remove_sheet_page_dialog_callbacks.h \
	ags/app/editor/ags_remove_sheet_page_dialog.h \
	ags/app/editor/ags_scrolled_automation_edit_box.h \
	ags/app/editor/ags_scrolled_wave_edit_box.h \
	ags/app/editor/ags_select_acceleration_popover.h \
	ags/app/editor/ags_select_acceleration_popover_callbacks.h \
	ags/app/editor/ags_select_buffer_popover.h \
	ags/app/editor/ags_select_note_popover.h \
	ags/app/editor/ags_select_note_popover_callbacks.h \
	ags/app/editor/ags_sheet_edit.h \
	ags/app/editor/ags_sheet_edit_callbacks.h \
	ags/app/editor/ags_tempo_edit.h \
	ags/app/editor/ags_tempo_edit_callbacks.h \
	ags/app/editor/ags_time_stretch_buffer_popover.h \
	ags/app/editor/ags_wave_edit_callbacks.h \
	ags/app/editor/ags_wave_edit.h \
	ags/app/editor/ags_wave_edit_box.h \
	ags/app/editor/ags_wave_meta_callbacks.h \
	ags/app/editor/ags_wave_meta.h

deprecated_libgsequencer_editor_c_sources =

libgsequencer_editor_c_sources = \
	$(deprecated_libgsequencer_editor_c_sources) \
	ags/app/editor/ags_add_sheet_page_dialog_callbacks.c \
	ags/app/editor/ags_add_sheet_page_dialog.c \
	ags/app/editor/ags_automation_edit.c \
	ags/app/editor/ags_automation_edit_box.c \
	ags/app/editor/ags_automation_edit_callbacks.c \
	ags/app/editor/ags_automation_meta.c \
	ags/app/editor/ags_automation_meta_callbacks.c \
	ags/app/editor/ags_composite_edit.c \
	ags/app/editor/ags_composite_edit_callbacks.c \
	ags/app/editor/ags_composite_toolbar.c \
	ags/app/editor/ags_composite_toolbar_callbacks.c \
	ags/app/editor/ags_crop_note_popover_callbacks.c \
	ags/app/editor/ags_crop_note_popover.c \
	ags/app/editor/ags_envelope_dialog_callbacks.c \
	ags/app/editor/ags_envelope_dialog.c \
	ags/app/editor/ags_envelope_editor_callbacks.c \
	ags/app/editor/ags_envelope_editor.c \
	ags/app/editor/ags_envelope_info_callbacks.c \
	ags/app/editor/ags_envelope_info.c \
	ags/app/editor/ags_editor_history.c \
	ags/app/editor/ags_import_notation_smf_popover.c \
	ags/app/editor/ags_machine_radio_button.c \
	ags/app/editor/ags_machine_radio_button_callbacks.c \
	ags/app/editor/ags_machine_selection.c \
	ags/app/editor/ags_machine_selector.c \
	ags/app/editor/ags_machine_selector_callbacks.c \
	ags/app/editor/ags_move_note_popover_callbacks.c \
	ags/app/editor/ags_move_note_popover.c \
	ags/app/editor/ags_notation_edit.c \
	ags/app/editor/ags_notation_edit_callbacks.c \
	ags/app/editor/ags_notation_meta.c \
	ags/app/editor/ags_notation_meta_callbacks.c \
	ags/app/editor/ags_pattern_envelope_callbacks.c \
	ags/app/editor/ags_pattern_envelope.c \
	ags/app/editor/ags_position_automation_cursor_popover.c \
	ags/app/editor/ags_position_notation_cursor_popover.c \
	ags/app/editor/ags_position_sheet_cursor_dialog.c \
	ags/app/editor/ags_position_sheet_cursor_dialog_callbacks.c \
	ags/app/editor/ags_position_wave_cursor_popover.c \
	ags/app/editor/ags_preset_dialog_callbacks.c \
	ags/app/editor/ags_preset_dialog.c \
	ags/app/editor/ags_preset_editor_callbacks.c \
	ags/app/editor/ags_preset_editor.c \
	ags/app/editor/ags_ramp_acceleration_popover.c \
	ags/app/editor/ags_ramp_acceleration_popover_callbacks.c \
	ags/app/editor/ags_ramp_marker_popover.c \
	ags/app/editor/ags_ramp_marker_popover_callbacks.c \
	ags/app/editor/ags_remove_sheet_page_dialog_callbacks.c \
	ags/app/editor/ags_remove_sheet_page_dialog.c \
	ags/app/editor/ags_scrolled_automation_edit_box.c \
	ags/app/editor/ags_scrolled_wave_edit_box.c \
	ags/app/editor/ags_select_acceleration_popover.c \
	ags/app/editor/ags_select_acceleration_popover_callbacks.c \
	ags/app/editor/ags_select_buffer_popover.c \
	ags/app/editor/ags_select_note_popover.c \
	ags/app/editor/ags_select_note_popover_callbacks.c \
	ags/app/editor/ags_sheet_edit.c \
	ags/app/editor/ags_sheet_edit_callbacks.c \
	ags/app/editor/ags_tempo_edit.c \
	ags/app/editor/ags_tempo_edit_callbacks.c \
	ags/app/editor/ags_time_stretch_buffer_popover.c \
	ags/app/editor/ags_wave_edit.c \
	ags/app/editor/ags_wave_edit_box.c \
	ags/app/editor/ags_wave_edit_callbacks.c \
	ags/app/editor/ags_wave_meta.c \
	ags/app/editor/ags_wave_meta_callbacks.c

# libags-vst
deprecated_libags_vst_h_sources =

libags_vst_h_sources = \
	$(deprecated_libags_vst_h_sources) \
	ags/vst3-capi/ags_vst_headers.h \
	ags/vst3-capi/host/ags_vst_component_handler.h \
	ags/vst3-capi/host/ags_vst_host_context.h \
	ags/vst3-capi/pluginterfaces/gui/ags_vst_iplug_view.h \
	ags/vst3-capi/pluginterfaces/gui/ags_vst_iplug_view_content_scale_support.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_types.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iattributes.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iaudio_processor.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iautomation_state.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_icomponent.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_ichannel_context_info.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_icontext_menu.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_ievents.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iedit_controller.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iinter_app_audio.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_imessage.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_imidi_controllers.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_imidi_learn.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_inote_expression.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iparameter_changes.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iphysical_ui.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iparameter_function_name.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iplug_interface_support.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iplug_view.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iprocess_context.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iprefetchable_support.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_irepresentation.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iunits.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_ihost_application.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_preset_keys.h \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_speaker.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_icloneable.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_geo_constants.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ierror_context.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_fvariant.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_funknown.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ftypes.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_iplugin_base.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_futils.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ibstream.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_fstrdefs.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_const_string_table.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ipersistent.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_istring_result.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_iupdate_handler.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_fplatform.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_smart_pointer.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ustring.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ucolor_spec.h \
	ags/vst3-capi/pluginterfaces/base/ags_vst_keycodes.h \
	ags/vst3-capi/util/ags_vst_string_util.h \
	ags/vst3-capi/base/source/ags_vst_fbuffer.h \
	ags/vst3-capi/base/source/ags_vst_fobject.h \
	ags/vst3-capi/base/source/ags_vst_fstring.h \
	ags/vst3-capi/public.sdk/source/common/ags_vst_plugin_view.h \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_audio_effect.h \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_component.h \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_component_base.h \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_edit_controller.h \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_bus.h \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_parameters.h \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_event_list.h \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_module.h \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_parameter_changes.h \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_plug_interface_support.h \
	ags/vst3-capi/public.sdk/source/vst/utility/ags_vst_uid.h


deprecated_libags_vst_c_sources =


libags_vst_c_sources = \
	$(deprecated_libags_vst_c_sources) \
	ags/vst3-capi/host/ags_vst_component_handler.cpp \
	ags/vst3-capi/host/ags_vst_host_context.cpp \
	ags/vst3-capi/host/componenthandler.h \
	ags/vst3-capi/host/hostcontext.h \
	ags/vst3-capi/host/updatehandler.h \
	ags/vst3-capi/public.sdk/source/common/commonstringconvert.h \
	ags/vst3-capi/public.sdk/source/vst/utility/stringconvert.h \
	ags/vst3-capi/host/componenthandler.cpp \
	ags/vst3-capi/host/hostcontext.cpp \
	ags/vst3-capi/host/updatehandler.cpp \
	ags/vst3-capi/public.sdk/source/common/commonstringconvert.cpp \
	ags/vst3-capi/public.sdk/source/vst/utility/stringconvert.cpp \
	ags/vst3-capi/pluginterfaces/gui/ags_vst_iplug_view.cpp \
	ags/vst3-capi/pluginterfaces/gui/ags_vst_iplug_view_content_scale_support.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_types.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iattributes.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iaudio_processor.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iautomation_state.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_ichannel_context_info.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_icontext_menu.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_icomponent.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_ievents.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iplug_view.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iedit_controller.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iinter_app_audio.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_imessage.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_imidi_learn.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_inote_expression.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iparameter_changes.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iphysical_ui.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iparameter_function_name.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iplug_interface_support.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iprefetchable_support.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iprocess_context.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_irepresentation.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_iunits.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_ihost_application.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_speaker.cpp \
	ags/vst3-capi/pluginterfaces/vst/ags_vst_preset_keys.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_icloneable.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_geo_constants.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ierror_context.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_fvariant.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_funknown.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ftypes.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_iplugin_base.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_futils.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ibstream.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_fstrdefs.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_const_string_table.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ipersistent.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_istring_result.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_iupdate_handler.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ustring.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_ucolor_spec.cpp \
	ags/vst3-capi/pluginterfaces/base/ags_vst_keycodes.cpp \
	ags/vst3-capi/util/ags_vst_string_util.cpp  \
	ags/vst3-capi/base/source/ags_vst_fbuffer.cpp \
	ags/vst3-capi/base/source/ags_vst_fobject.cpp \
	ags/vst3-capi/base/source/ags_vst_fstring.cpp \
	ags/vst3-capi/public.sdk/source/common/ags_vst_plugin_view.cpp \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_audio_effect.cpp \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_component.cpp \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_component_base.cpp \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_edit_controller.cpp \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_bus.cpp \
	ags/vst3-capi/public.sdk/source/vst/ags_vst_parameters.cpp \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_event_list.cpp \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_parameter_changes.cpp \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_plug_interface_support.cpp \
	ags/vst3-capi/public.sdk/source/vst/hosting/ags_vst_module.cpp

# gsequencer all files
gsequencerheaders = \
	ags/gsequencer_main.h

gsequencer_c_sources = \
	ags/gsequencer_main.c

if WITH_W32API
gsequencer_c_sources += \
	ags/app/ags_gsequencer_resource.c
endif

# gsequencer all files
gsequencer_audio_unit_test_c_sources = \
	ags/gsequencer_audio_unit_test.c

EXTRA_DIST += \
	GSequencerSiriAI/Package.swift \
	GSequencerSiriAI/integration/ags_siri_ai_ipc_client.h \
	GSequencerSiriAI/integration/ags_siri_bridge.h \
	GSequencerSiriAI/integration/ags_siri_controller.h \
	GSequencerSiriAI/integration/AgsSiriAIC.h

EXTRA_DIST += \
	protocols.json \
	GSequencerSiriAI/Artifacts/GSequencerSiriAI.artifactbundle/info.json \
	GSequencerSiriAI/Artifacts/GSequencerSiriAI.artifactbundle/include/AgsSiriAIC.h \
	GSequencerSiriAI/Artifacts/GSequencerSiriAI.artifactbundle/include/module.modulemap \
	GSequencerSiriAI/Artifacts/GSequencerSiriAI.xcframework/macos-arm64/Headers/ags_siri_bridge.h \
	GSequencerSiriAI/Artifacts/GSequencerSiriAI.xcframework/macos-arm64/Headers/module.modulemap \
	GSequencerSiriAI/Artifacts/GSequencerSiriAI.xcframework/macos-arm64/Headers/ags_siri_controller.h

EXTRA_DIST += \
	GSequencerSiriAI/integration/ags_siri_ai_ipc_client.c \
	GSequencerSiriAI/integration/ags_siri_bridge.c \
	GSequencerSiriAI/integration/ags_siri_controller.m \
	GSequencerSiriAI/integration/AgsSiriAIC.c \
	GSequencerSiriAI/integration/module.modulemap

EXTRA_DIST += \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerMainWorker.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerLog.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerCommand.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerShortcuts.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerSiriAIError.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerSiriAITypes.swift

EXTRA_DIST += \
	GSequencerSiriAI/Sources/Intents/GSequencerIntentsExtension.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerIntents.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerEditorIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerMachineIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerProjectIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerTransportIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerTempoIntent.swift

if BUILD_SWIFT
SWIFT_PACKAGE_DIR = $(srcdir)/GSequencerSiriAI
SWIFT_BUILD_DIR = $(abs_builddir)/swift-build

SIRI_ARTIFACT_BUNDLE = $(srcdir)/GSequencerSiriAI/Artifacts/GSequencerSiriAI.artifactbundle

SIRI_STATIC_LIBRARY = $(top_builddir)/libGSequencerSiriAI.dylib

noinst_LIBRARIES = libAgsSiriAI.a

CLEANFILES += libAgsSiriAI.a

libAgsSiriAI_a_CFLAGS = $(CFLAGS) $(GOBJECT_CFLAGS) -framework Foundation
libAgsSiriAI_a_OBJCFLAGS = $(OBJCFLAGS) -fobjc-arc $(GOBJECT_CFLAGS) -framework Foundation
libAgsSiriAI_a_CPPFLAGS = $(CPPFLAGS) -x objective-c -framework Foundation
libAgsSiriAI_a_LDFLAGS = $(LDFLAGS) $(GOBJECT_LIBS)
libAgsSiriAI_a_LIBADD = 

libAgsSiriAI_a_SOURCES = \
	GSequencerSiriAI/integration/ags_siri_ai_ipc_client.c \
	GSequencerSiriAI/integration/ags_siri_bridge.c \
	GSequencerSiriAI/integration/ags_siri_controller.m \
	GSequencerSiriAI/integration/AgsSiriAIC.c \
	GSequencerSiriAI/integration/module.modulemap

SWIFT_GSEQUENCER_SIRI_AI_SOURCES = \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerMainWorker.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerLog.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerCommand.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerShortcuts.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerSiriAIError.swift \
	GSequencerSiriAI/Sources/GSequencerSiriAI/GSequencerSiriAITypes.swift

SWIFT_INTENTS_SOURCES = \
	GSequencerSiriAI/Sources/Intents/GSequencerIntentsExtension.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerIntents.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerEditorIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerMachineIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerProjectIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerTransportIntent.swift \
	GSequencerSiriAI/Sources/Intents/GSequencerTempoIntent.swift

SWIFT_SOURCES = $(SWIFT_INTENTS_SOURCES:%=$(srcdir)/%) $(SWIFT_GSEQUENCER_SIRI_AI_SOURCES:%=$(srcdir)/%)
SWIFT_OBJECTS = $(SWIFT_GSEQUENCER_SIRI_AI_SOURCES:.swift=.o) $(SWIFT_INTENTS_SOURCES:.swift=.o)

SWIFT_MODULE = GSequencerIntents

CLEANFILES += $(SWIFT_OBJECTS)

SWIFT_STAMP = $(builddir)/swift-build.stamp

SWIFT_BINARY = com.gsequencer.GSequencer.GSequencerIntents

CONST_VALUES_DIR = $(abs_builddir)/constvalues

SDK_PATH = `xcrun --show-sdk-path`

XCODE_ARCH = `if [[ $$(arch) == "i386" || $$(arch) == "x86_64" ]]; then echo "x86_64"; else echo "arm64"; fi`

XCODE_VER = `xcodebuild -version | awk '/^Xcode / {split($2, v, "."); printf "%d%d0\n", v[1], v[2]}'`

PM_PATH = "/Applications/Xcode.app/Contents/Developer/Toolchains/XcodeDefault.xctoolchain/usr/lib/swift/pm/ManifestAPI"

output-file-map.json: $(SWIFT_SOURCES)
	@mkdir -p $(CONST_VALUES_DIR)
	@echo '{' > $@
	@first=1; for src in $(SWIFT_SOURCES); do \
		base=$$(basename $$src .swift); \
		if [ $$first -eq 0 ]; then echo ',' >> $@; fi; \
		printf '  "%s": { "object": "%s/%s.o", "const-values": "%s/%s.swiftconstvalues" }' \
			"$$src" "$(abs_builddir)" "$$base" "$(CONST_VALUES_DIR)" "$$base" >> $@; \
		first=0; \
	done
	@echo '\n}' >> $@

# all-local: $(SWIFT_LIBRARY)

# GSequencerSiriAI/Package.swift
# -sanitize=address
# -Xcc -fsanitize=address
$(SWIFT_STAMP): $(SWIFT_SOURCES) libAgsSiriAI.a output-file-map.json
	$(SWIFTC) \
	-swift-version 6 \
	-language-mode 5 \
	-target $(XCODE_ARCH)-apple-macosx26.0 \
	-sdk $(SDK_PATH) \
	-parse-as-library \
	-c $(SWIFT_SOURCES) \
	-emit-executable \
        -emit-module \
        -emit-module-interface \
        -enable-library-evolution \
        -module-name $(SWIFT_MODULE) \
        -Xfrontend -const-gather-protocols-file -Xfrontend $(top_srcdir)/protocols.json \
        -emit-const-values \
        -emit-const-values-path $(CONST_VALUES_DIR)/libGSequencerSiriAI.swiftconstvalues \
        -output-file-map $(abs_builddir)/output-file-map.json \
        -I$(top_srcdir)/GSequencerSiriAI/integration \
        -I$(PM_PATH) \
        -L$(PM_PATH) \
        -L$(top_builddir) \
        -L$(top_builddir)/.libs \
        -L$(HOME)/workspace/GSequencer/gsequencer-macos/inst/$(XCODE_ARCH)/lib \
        -lAgsSiriAI \
	-lags_log -lxml2 -lglib-2.0 -lgobject-2.0 -lgio-2.0 -lintl \
	-framework Foundation \
	-framework ExtensionFoundation \
	-framework AppIntents \
	-Xlinker -e -Xlinker _NSExtensionMain \
	-o $(SWIFT_BINARY) 
	touch $@

$(SWIFT_BINARY): $(SWIFT_STAMP)

appintentsmetadataprocessor:
	mkdir -p $(HOME)/workspace/GSequencer/gsequencer-macos/build/$(XCODE_ARCH)/com.gsequencer.GSequencer.app/Contents/Extensions/GSequencerIntents.appex/Contents/MacOS
	mkdir -p $(HOME)/workspace/GSequencer/gsequencer-macos/build/$(XCODE_ARCH)/com.gsequencer.GSequencer.app/Contents/Extensions/GSequencerIntents.appex/Contents/Resources
	cp -v $(SWIFT_BINARY) $(HOME)/workspace/GSequencer/gsequencer-macos/build/$(XCODE_ARCH)/com.gsequencer.GSequencer.app/Contents/Extensions/GSequencerIntents.appex/Contents/MacOS
	xcrun appintentsmetadataprocessor --output $(HOME)/workspace/GSequencer/gsequencer-macos/build/$(XCODE_ARCH)/com.gsequencer.GSequencer.app/Contents/Extensions/com.gsequencer.GSequencer.GSequencerIntents.appex/Contents/Resources --target-triple $(XCODE_ARCH)-apple-macos23.0 --module-name $(SWIFT_MODULE) --toolchain-dir `xcode-select -p`/Toolchains/XcodeDefault.xctoolchain --sdk-root `xcrun --show-sdk-path` --xcode-version "$XCODE_VER" --binary-file $(SWIFT_BINARY) --source-files $(SWIFT_SOURCES) --swift-const-vals $(wildcard $(CONST_VALUES_DIR)/*.swiftconstvalues)
endif

ags-integration-unit-test: 
	$(MAKE) -C $(top_srcdir) -f unit-system-tests.mk ags-check-system-unit-test

ags-parallel-integration-unit-test: 
	$(MAKE) -C $(top_srcdir) -f unit-system-tests.mk ags-parallel-check-system-unit-test

ags-parallel-integration-valgrind-unit-test: 
	$(MAKE) -C $(top_srcdir) -f unit-system-tests.mk ags-parallel-check-system-valgrind-unit-test

ags-integration-functional-test: 
	$(MAKE) -C $(top_srcdir) -f functional-system-tests.mk ags-check-system-functional-test

ags-integration-valgrind-functional-test: 
	$(MAKE) -C $(top_srcdir) -f functional-system-tests.mk ags-check-system-valgrind-functional-test

ags-parallel-integration-functional-test: 
	$(MAKE) -C $(top_srcdir) -f functional-system-tests.mk ags-parallel-check-system-functional-test

ags-parallel-integration-valgrind-functional-test: 
	$(MAKE) -C $(top_srcdir) -f functional-system-tests.mk ags-parallel-check-system-valgrind-functional-test

libtool: $(LIBTOOL_DEPS)
	$(SHELL) ./config.status libtool

gsequencer.1: gsequencer.1.xml
	xsltproc --nonet --param make.year.ranges 1 --param make.single.year.ranges 1 --param man.charmap.use.subset 0 --xinclude -o $(top_builddir) $(MANPAGES_XSL) $(top_srcdir)/gsequencer.1.xml

midi2xml.1: midi2xml.1.xml
	xsltproc --nonet --param make.year.ranges 1 --param make.single.year.ranges 1 --param man.charmap.use.subset 0 --xinclude -o $(top_builddir)/ $(MANPAGES_XSL) $(top_srcdir)/midi2xml.1.xml

gsequencer.desktop: gsequencer.desktop.in
	$(AM_V_GEN)sed -e 's,\@datadir\@,$(datadir),g' $(top_srcdir)/gsequencer.desktop.in > $(top_builddir)/gsequencer.desktop

html:
	mkdir -p $(top_builddir)/html/
	mkdir -p $(top_builddir)/html/developer-docs
	mkdir -p $(top_builddir)/html/user-docs
	mkdir -p $(top_builddir)/html/osc-docs
	xsltproc --output $(top_builddir)/html/user-docs/ --xinclude --stringparam html.stylesheet "custom.css" --stringparam htmlhelp.show.menu "1" --stringparam suppress.navigation "0" $(HTMLHELP_XSL) $(top_builddir)/docs/usersBook.xml
	xsltproc --output $(top_builddir)/html/developer-docs/ --xinclude --stringparam html.stylesheet "custom.css" --stringparam htmlhelp.show.menu "1" --stringparam suppress.navigation "0" $(HTMLHELP_XSL) $(top_builddir)/docs/developersBook.xml
	xsltproc --output $(top_builddir)/html/osc-docs/ --xinclude --stringparam html.stylesheet "custom.css" --stringparam htmlhelp.show.menu "1" --stringparam suppress.navigation "0" $(HTMLHELP_XSL) $(top_builddir)/docs/oscBook.xml
	mkdir -p $(top_builddir)/docs/reference/libags/libags-html
	mkdir -p $(top_builddir)/docs/reference/libags-audio/libags-audio-html
	mkdir -p $(top_builddir)/docs/reference/libags-gui/libags-gui-html
	mkdir -p $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html
	$(MAKE) -C $(top_builddir)/docs/reference/libags
	cd $(top_builddir)
	$(MAKE) -C $(top_builddir)/docs/reference/libags-audio
	cd $(top_builddir)
	$(MAKE) -C $(top_builddir)/docs/reference/libags-gui
	cd $(top_builddir)
	$(MAKE) -C $(top_builddir)/docs/reference/libgsequencer
	cd $(top_builddir)

pdf:
	mkdir -p $(top_builddir)/pdf/
	$(shell) PAGESIZE="A4" xsltproc --output $(top_builddir)/users-book-a4.fo --xinclude --stringparam paper.type A4 --stringparam body.start.indent "0pt" --stringparam keep.relative.image.uris "0" $(FO_XSL) $(top_builddir)/docs/usersBook.xml 
	$(shell) PAGESIZE="A4" fop -c fop-a4.xml -fo $(top_builddir)/users-book-a4.fo -pdf $(top_builddir)/pdf/user-manual-a4.pdf
	$(shell) PAGESIZE="letter" xsltproc --output $(top_builddir)/users-book-letter.fo --xinclude --stringparam paper.type Letter --stringparam body.start.indent "0pt" --stringparam keep.relative.image.uris "0" $(FO_XSL) $(top_builddir)/docs/usersBook.xml 
	$(shell) PAGESIZE="letter" fop -c fop-letter.xml -fo $(top_builddir)/users-book-letter.fo -pdf $(top_builddir)/pdf/user-manual-letter.pdf
	$(shell) PAGESIZE="A4" xsltproc --output $(top_builddir)/developers-book-a4.fo --xinclude --stringparam paper.type A4 --stringparam body.start.indent "0pt" --stringparam keep.relative.image.uris "0" $(FO_XSL) $(top_builddir)/docs/developersBook.xml 
	$(shell) PAGESIZE="A4" fop -c fop-a4.xml -fo $(top_builddir)/developers-book-a4.fo -pdf $(top_builddir)/pdf/developer-manual-a4.pdf
	$(shell) PAGESIZE="letter" xsltproc --output $(top_builddir)/developers-book-letter.fo --xinclude --stringparam paper.type Letter --stringparam body.start.indent "0pt" --stringparam keep.relative.image.uris "0" $(FO_XSL) $(top_builddir)/docs/developersBook.xml 
	$(shell) PAGESIZE="letter" fop -c fop-letter.xml -fo $(top_builddir)/developers-book-letter.fo -pdf $(top_builddir)/pdf/developer-manual-letter.pdf
	$(shell) PAGESIZE="A4" xsltproc --output $(top_builddir)/osc-book-a4.fo --xinclude --stringparam paper.type A4 --stringparam body.start.indent "0pt" --stringparam keep.relative.image.uris "0" $(FO_XSL) $(top_builddir)/docs/oscBook.xml 
	$(shell) PAGESIZE="A4" fop -c fop-a4.xml -fo $(top_builddir)/osc-book-a4.fo -pdf $(top_builddir)/pdf/osc-manual-a4.pdf
	$(shell) PAGESIZE="letter" xsltproc --output $(top_builddir)/osc-book-letter.fo --xinclude --stringparam paper.type Letter --stringparam body.start.indent "0pt" --stringparam keep.relative.image.uris "0" $(FO_XSL) $(top_builddir)/docs/oscBook.xml 
	$(shell) PAGESIZE="letter" fop -c fop-letter.xml -fo $(top_builddir)/osc-book-letter.fo -pdf $(top_builddir)/pdf/osc-manual-letter.pdf

api-pdf:
	mkdir -p $(top_builddir)/pdf/
	$(MAKE) -C $(top_builddir)/docs/reference/libags pdf-build.stamp
	cd $(top_builddir)
	$(MAKE) -C $(top_builddir)/docs/reference/libags-audio pdf-build.stamp
	cd $(top_builddir)
	$(MAKE) -C $(top_builddir)/docs/reference/libags-gui pdf-build.stamp
	cd $(top_builddir)
	$(MAKE) -C $(top_builddir)/docs/reference/libgsequencer pdf-build.stamp
	cd $(top_builddir)

sphinx:
	mkdir -p $(top_builddir)/xml/
	mkdir -p $(top_builddir)/sphinx/
	xmllint --xinclude $(top_builddir)/docs/usersBook.xml --output $(top_builddir)/xml/usersBook.xml
	xmllint --xinclude $(top_builddir)/docs/developersBook.xml --output $(top_builddir)/xml/developersBook.xml
	xmllint --xinclude $(top_builddir)/docs/oscBook.xml --output $(top_builddir)/xml/oscBook.xml
	pandoc -f docbook $(top_builddir)/xml/usersBook.xml -o $(top_builddir)/sphinx/usersBook.rst
	pandoc -f docbook $(top_builddir)/xml/developersBook.xml -o $(top_builddir)/sphinx/developersBook.rst
	pandoc -f docbook $(top_builddir)/xml/oscBook.xml -o $(top_builddir)/sphinx/oscBook.rst

gi-docgen:
	gi-docgen generate --add-include-path ./ -C docs/reference/libags-log/AgsLog.conf --output-dir docs/reference/libags/ AgsLog-9.0.gir
	gi-docgen generate --add-include-path ./ -C docs/reference/libags/Ags.conf --output-dir docs/reference/libags/ Ags-9.0.gir
	gi-docgen generate --add-include-path ./ -C docs/reference/libags-audio/AgsAudio.conf --output-dir docs/reference/libags-audio/ AgsAudio-9.0.gir
	gi-docgen generate --add-include-path ./ -C docs/reference/libags-gui/AgsGui.conf --output-dir docs/reference/libags-gui/ AgsGui-9.0.gir

doxygen:
	doxygen

install-changelog:
	mkdir -p $(DESTDIR)$(docdir)/
	install -c -p -m 644 $(top_srcdir)/ChangeLog $(DESTDIR)$(docdir)/changelog

install-compress-changelog:
	mkdir -p $(DESTDIR)$(docdir)/
	gzip -9 -c $(top_srcdir)/ChangeLog > $(DESTDIR)$(docdir)/changelog.gz

install-data-local:
	mkdir -p $(DESTDIR)$(includedir)/ags
	install -c -p -m 644 $(top_builddir)/ags/ags_api_config.h $(DESTDIR)$(includedir)/ags/ags_api_config.h
	mkdir -p $(DESTDIR)$(datadir)/gsequencer/icons
	mkdir -p $(DESTDIR)$(datadir)/icons/hicolor/32x32/apps
	mkdir -p $(DESTDIR)$(datadir)/icons/hicolor/48x48/apps
	mkdir -p $(DESTDIR)$(datadir)/icons/hicolor/64x64/apps
	mkdir -p $(DESTDIR)$(datadir)/icons/hicolor/128x128/apps
	mkdir -p $(DESTDIR)$(datadir)/icons/hicolor/scalable/apps
	mkdir -p $(DESTDIR)$(datadir)/gsequencer/images
	mkdir -p $(DESTDIR)$(datadir)/gsequencer/styles
	mkdir -p $(DESTDIR)$(datadir)/gsequencer/scripts
	mkdir -p $(DESTDIR)$(datadir)/xml/gsequencer/schema/dtd/$(PACKAGE_VERSION)
	mkdir -p $(DESTDIR)$(datadir)/xml/gsequencer/stylesheet/ags-xsl/midi-xml
	mkdir -p $(DESTDIR)$(datadir)/mime/packages
	mkdir -p $(DESTDIR)$(datadir)/metainfo
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/ags.xpm $(DESTDIR)$(datadir)/gsequencer/icons/ags.xpm
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/jumper.png $(DESTDIR)$(datadir)/gsequencer/icons/jumper.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/ags.png $(DESTDIR)$(datadir)/gsequencer/icons/ags.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/gsequencer-32x32.png $(DESTDIR)$(datadir)/icons/hicolor/32x32/apps/gsequencer.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/gsequencer-48x48.png $(DESTDIR)$(datadir)/icons/hicolor/48x48/apps/gsequencer.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/gsequencer-64x64.png $(DESTDIR)$(datadir)/icons/hicolor/64x64/apps/gsequencer.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/gsequencer-128x128.png $(DESTDIR)$(datadir)/icons/hicolor/128x128/apps/gsequencer.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/icons/ags-light.svg $(DESTDIR)$(datadir)/icons/hicolor/scalable/apps/gsequencer.svg
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/images/ags.png $(DESTDIR)$(datadir)/gsequencer/images/ags.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/images/gsequencer-800x450.png $(DESTDIR)$(datadir)/gsequencer/images/gsequencer-800x450.png
	install -c -p -m 644 $(top_srcdir)/gsequencer.share/gsequencer/styles/ags.css $(DESTDIR)$(datadir)/gsequencer/styles/ags.css
	install -c -p -m 644 $(top_srcdir)/ags/app/file/ags_simple_file.dtd $(DESTDIR)$(datadir)/xml/gsequencer/schema/dtd/$(PACKAGE_VERSION)/
	install -c -p -m 644 $(top_srcdir)/ags/audio/midi/ags_midi_file.dtd $(DESTDIR)$(datadir)/xml/gsequencer/schema/dtd/$(PACKAGE_VERSION)/
	install -c -p -m 644 $(top_srcdir)/ags/audio/osc/ags_osc_file.dtd $(DESTDIR)$(datadir)/xml/gsequencer/schema/dtd/$(PACKAGE_VERSION)/
	install -c -p -m 644 $(top_srcdir)/ags/file/ags_file.dtd $(DESTDIR)$(datadir)/xml/gsequencer/schema/dtd/$(PACKAGE_VERSION)/
	install -c -p -m 644 $(top_srcdir)/ags.xsl $(DESTDIR)$(datadir)/xml/gsequencer/stylesheet/ags-xsl/midi-xml/
	install -c -p -m 644 $(top_srcdir)/ags-simple.xsl $(DESTDIR)$(datadir)/xml/gsequencer/stylesheet/ags-xsl/midi-xml/
	install -c -p -m 644 $(top_srcdir)/application-x-gsequencer.xml $(DESTDIR)$(datadir)/mime/packages/gsequencer.xml
	install -c -p -m 644 $(top_srcdir)/org.nongnu.gsequencer.gsequencer.appdata.xml $(DESTDIR)$(datadir)/metainfo/
	install -c -p -m 755 $(top_srcdir)/gsequencer.share/gsequencer/scripts/download_all.command $(DESTDIR)$(datadir)/gsequencer/scripts/

fix-local-html:
	find $(top_builddir)/docs/reference/libags/libags-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-audio/libags-audio-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-audio/libags-audio-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-html@$(LIBAGS_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-gui/libags-gui-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-gui/libags-gui-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gtk4@$(GTK_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gtk4@$(GTK_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-log-html@$(LIBAGS_LOG_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-html@$(LIBAGS_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-audio-html@$(LIBAGS_AUDIO_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-gui-html@$(LIBAGS_GUI_API_DOC)@g' {} \;

fix-local-html-bsd:
	find $(top_builddir)/docs/reference/libags/libags-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-audio/libags-audio-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-audio/libags-audio-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../libags-html@$(LIBAGS_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-gui/libags-gui-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libags-gui/libags-gui-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../gtk4@$(GTK_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../gobject@$(GOBJECT_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../gtk4@$(GTK_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../libags-log-html@$(LIBAGS_LOG_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../libags-html@$(LIBAGS_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../libags-audio-html@$(LIBAGS_AUDIO_API_DOC)@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i '' -e 's@../libags-gui-html@$(LIBAGS_GUI_API_DOC)@g' {} \;

fix-online-books-html:
	find $(top_builddir)/html/ -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's/\/usr\/share\/icons\/Adwaita\/32x32\/actions/..\/images/g' {} \;
	find $(top_builddir)/html/ -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's/\/usr\/share\/icons\/Adwaita\/32x32\/apps/..\/images/g' {} \;

fix-online-html:
	find $(top_builddir)/docs/reference/libags/libags-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@https://docs.gtk.org/gobject/@g' {} \;
	find $(top_builddir)/docs/reference/libags-audio/libags-audio-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@https://docs.gtk.org/gobject/@g' {} \;
	find $(top_builddir)/docs/reference/libags-audio/libags-audio-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-html@../libags@g' {} \;
	find $(top_builddir)/docs/reference/libags-gui/libags-gui-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@https://docs.gtk.org/gobject/@g' {} \;
	find $(top_builddir)/docs/reference/libags-gui/libags-gui-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gtk4@https://docs.gtk.org/gtk4/@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gobject@https://docs.gtk.org/gobject/@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../gtk4@https://docs.gtk.org/gtk4/@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-html@../libags@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-audio-html@../libags-audio@g' {} \;
	find $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html -name "*.html" -type f -exec $(AM_V_GEN)sed -i 's@../libags-gui-html@../libags-gui@g' {} \;

install-html-mkdir-links: install-html-mkdir
	echo "creating upstream API reference manual directory [$(AGS_WITH_UPSTREAM_GTK_DOC)]"
if AGS_WITH_UPSTREAM_GTK_DOC
if ENABLE_GTK_DOC
	mkdir -p $(DESTDIR)$(LIBAGS_LOG_API_DIR)
	mkdir -p $(DESTDIR)$(LIBAGS_API_DIR)
	mkdir -p $(DESTDIR)$(LIBAGS_AUDIO_API_DIR)
	mkdir -p $(DESTDIR)$(LIBAGS_GUI_API_DIR)
	mkdir -p $(DESTDIR)$(LIBGSEQUENCER_API_DIR)
endif
endif

install-html-mkdir:
if AGS_WITH_SINGLE_DOCDIR
	mkdir -p $(DESTDIR)$(docdir)/images
	mkdir -p $(DESTDIR)$(docdir)/images/adwaita
	mkdir -p $(DESTDIR)$(docdir)/user-manual
	mkdir -p $(DESTDIR)$(docdir)/developer-manual
	mkdir -p $(DESTDIR)$(docdir)/osc-manual
else
	mkdir -p $(DESTDIR)$(docdir)/images
	mkdir -p $(DESTDIR)$(docdir)/images/adwaita
	mkdir -p $(DESTDIR)$(docdir)/html
	mkdir -p $(DESTDIR)$(datadir)/doc/libags-audio-doc/images
	mkdir -p $(DESTDIR)$(datadir)/doc/libags-audio-doc/html
	mkdir -p $(DESTDIR)$(datadir)/doc/libags-audio-doc/osc-server
if ENABLE_GTK_DOC
	mkdir -p $(DESTDIR)$(datadir)/gtk-doc/html
endif
endif
if AGS_WITH_UPSTREAM_GTK_DOC
else
if ENABLE_GTK_DOC
	mkdir -p $(DESTDIR)$(LIBAGS_LOG_API_DIR)
	mkdir -p $(DESTDIR)$(LIBAGS_API_DIR)
	mkdir -p $(DESTDIR)$(LIBAGS_AUDIO_API_DIR)
	mkdir -p $(DESTDIR)$(LIBAGS_GUI_API_DIR)
	mkdir -p $(DESTDIR)$(LIBGSEQUENCER_API_DIR)
endif
endif

install-html-links: install-html-mkdir-links
	echo "creating links [$(AGS_WITH_UPSTREAM_GTK_DOC)]"
if AGS_WITH_SINGLE_DOCDIR
else
if AGS_WITH_UPSTREAM_GTK_DOC
if ENABLE_GTK_DOC
	ln -s ../../doc/libags-log-doc/api $(DESTDIR)$(datadir)/gtk-doc/html/libags_log
	ln -s ../../doc/libags-doc/api $(DESTDIR)$(datadir)/gtk-doc/html/libags
	ln -s ../../doc/libags-audio-doc/api $(DESTDIR)$(datadir)/gtk-doc/html/libags_audio
	ln -s ../../doc/libags-gui-doc/api $(DESTDIR)$(datadir)/gtk-doc/html/libags_gui
	ln -s ../../doc/libgsequencer-doc/api $(DESTDIR)$(datadir)/gtk-doc/html/libgsequencer
endif
endif
endif

install-html: install-html-links
if AGS_WITH_SINGLE_DOCDIR
	install -c -p -m 644 $(userdocimages) $(DESTDIR)$(docdir)/images/
	install -c -p -m 644 $(userdocadwaitaimages) $(DESTDIR)$(docdir)/images/adwaita/
	install -c -p -m 644 $(devdocimages) $(DESTDIR)$(docdir)/images/
	install -c -p -m 644 $(top_builddir)/html/user-docs/* $(DESTDIR)$(docdir)/user-manual/
	install -c -p -m 644 $(top_builddir)/html/developer-docs/* $(DESTDIR)$(docdir)/developer-manual/
	install -c -p -m 644 $(top_builddir)/html/osc-docs/* $(DESTDIR)$(docdir)/osc-manual/
	install -c -p -m 644 $(top_builddir)/docs/custom.css $(DESTDIR)$(docdir)/developer-manual/
	install -c -p -m 644 $(top_builddir)/docs/custom.css $(DESTDIR)$(docdir)/user-manual/
	install -c -p -m 644 $(top_builddir)/docs/custom.css $(DESTDIR)$(docdir)/osc-manual/
else
	install -c -p -m 644 $(userdocimages) $(DESTDIR)$(docdir)/images/
	install -c -p -m 644 $(userdocadwaitaimages) $(DESTDIR)$(docdir)/images/adwaita/
	install -c -p -m 644 $(devdocimages) $(DESTDIR)$(datadir)/doc/libags-audio-doc/images/
	install -c -p -m 644 $(top_builddir)/html/user-docs/* $(DESTDIR)$(docdir)/html/
	install -c -p -m 644 $(top_builddir)/html/developer-docs/* $(DESTDIR)$(datadir)/doc/libags-audio-doc/html/
	install -c -p -m 644 $(top_builddir)/html/osc-docs/* $(DESTDIR)$(datadir)/doc/libags-audio-doc/osc-server/
	install -c -p -m 644 $(top_builddir)/docs/custom.css $(DESTDIR)$(docdir)/html/
	install -c -p -m 644 $(top_builddir)/docs/custom.css $(DESTDIR)$(datadir)/doc/libags-audio-doc/html/
	install -c -p -m 644 $(top_builddir)/docs/custom.css $(DESTDIR)$(datadir)/doc/libags-audio-doc/osc-server/
endif
if ENABLE_GTK_DOC
	install -c -p -m 644 $(top_builddir)/docs/reference/libags-log/libags-log-html/* $(DESTDIR)$(LIBAGS_LOG_API_DIR)
	install -c -p -m 644 $(top_builddir)/docs/reference/libags/libags-html/* $(DESTDIR)$(LIBAGS_API_DIR)
	install -c -p -m 644 $(top_builddir)/docs/reference/libags-audio/libags-audio-html/* $(DESTDIR)$(LIBAGS_AUDIO_API_DIR)
	install -c -p -m 644 $(top_builddir)/docs/reference/libags-gui/libags-gui-html/* $(DESTDIR)$(LIBAGS_GUI_API_DIR)
	install -c -p -m 644 $(top_builddir)/docs/reference/libgsequencer/libgsequencer-html/* $(DESTDIR)$(LIBGSEQUENCER_API_DIR)
endif

install-pdf-mkdir:
if AGS_WITH_SINGLE_DOCDIR
	mkdir -p $(DESTDIR)$(docdir)/pdf
else
	mkdir -p $(DESTDIR)$(docdir)/pdf
	mkdir -p $(DESTDIR)$(datadir)/doc/libags-audio-doc/pdf
endif

install-pdf: install-pdf-mkdir
if AGS_WITH_SINGLE_DOCDIR
	install -c -p -m 644 $(top_builddir)/pdf/user-manual-a4.pdf $(DESTDIR)$(docdir)/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/user-manual-letter.pdf $(DESTDIR)$(docdir)/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/developer-manual-a4.pdf $(DESTDIR)$(docdir)/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/developer-manual-letter.pdf $(DESTDIR)$(docdir)/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/osc-manual-a4.pdf $(DESTDIR)$(docdir)/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/osc-manual-letter.pdf $(DESTDIR)$(docdir)/pdf/
else
	install -c -p -m 644 $(top_builddir)/pdf/user-manual-a4.pdf $(DESTDIR)$(datadir)/doc/gsequencer/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/user-manual-letter.pdf $(DESTDIR)$(datadir)/doc/gsequencer/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/developer-manual-a4.pdf $(DESTDIR)$(datadir)/doc/libags-audio-doc/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/developer-manual-letter.pdf $(DESTDIR)$(datadir)/doc/libags-audio-doc/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/osc-manual-a4.pdf $(DESTDIR)$(datadir)/doc/libags-audio-doc/pdf/
	install -c -p -m 644 $(top_builddir)/pdf/osc-manual-letter.pdf $(DESTDIR)$(datadir)/doc/libags-audio-doc/pdf/
endif

uninstall-hook:
	rm -rf $(DESTDIR)$(includedir)/ags/ags_api_config.h
	rm -rf $(DESTDIR)$(datadir)/gsequencer
	rm -rf $(DESTDIR)$(docdir)
	rm -rf $(DESTDIR)$(datadir)/xml/gsequencer
if AGS_WITH_SINGLE_DOCDIR
else
	rm -rf $(DESTDIR)$(datadir)/doc/libags-log-doc
	rm -rf $(DESTDIR)$(datadir)/doc/libags-doc
	rm -rf $(DESTDIR)$(datadir)/doc/libags-audio-doc
	rm -rf $(DESTDIR)$(datadir)/doc/libags-gui-doc
	rm -rf $(DESTDIR)$(datadir)/doc/libgsequencer-doc
	rm -rf $(DESTDIR)$(datadir)/gtk-doc/html/libags_log
	rm -rf $(DESTDIR)$(datadir)/gtk-doc/html/libags
	rm -rf $(DESTDIR)$(datadir)/gtk-doc/html/libags_audio
	rm -rf $(DESTDIR)$(datadir)/gtk-doc/html/libags_gui
	rm -rf $(DESTDIR)$(datadir)/gtk-doc/html/libgsequencer
endif
	rm -f $(DESTDIR)$(datadir)/icons/hicolor/32x32/apps/gsequencer.png
	rm -f $(DESTDIR)$(datadir)/icons/hicolor/48x48/apps/gsequencer.png
	rm -f $(DESTDIR)$(datadir)/icons/hicolor/64x64/apps/gsequencer.png
	rm -f $(DESTDIR)$(datadir)/icons/hicolor/128x128/apps/gsequencer.png
	rm -f $(DESTDIR)$(datadir)/icons/hicolor/scalable/apps/gsequencer.svg
	rm -f $(DESTDIR)$(datadir)/mime/packages/gsequencer.xml
	rm -f $(DESTDIR)$(datadir)/metainfo/org.nongnu.gsequencer.gsequencer.appdata.xml
	rm -f $(DESTDIR)$(pkgconfigdir)/libags_log.pc
	rm -f $(DESTDIR)$(pkgconfigdir)/libags.pc
	rm -f $(DESTDIR)$(pkgconfigdir)/libags_audio.pc
	rm -f $(DESTDIR)$(pkgconfigdir)/libags_gui.pc
	rm -f $(DESTDIR)$(pkgconfigdir)/libgsequencer.pc

clean-local:
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/usersBook.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/developersBook.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/oscBook.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/appa.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/reference/libags-log/libags_log.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/reference/libags/libags.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/reference/libags-audio/libags_audio.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/reference/libags-gui/libags_gui.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/docs/reference/libgsequencer/libgsequencer.xml; fi
	@if test "$(top_builddir)" != "$(top_srcdir)" ; then rm -f "$(top_builddir)"/po/POTFILES.in; fi
	rm -rf docs/reference/libags-log/version.xml
	rm -rf docs/reference/libags-log/libags_log.xml
	rm -rf docs/reference/libags-log/xml
	rm -rf docs/reference/libags-log/libags-log-html
	rm -rf docs/reference/libags-log/tmpl
	rm -rf docs/reference/libags/version.xml
	rm -rf docs/reference/libags/libags.xml
	rm -rf docs/reference/libags/xml
	rm -rf docs/reference/libags/libags-html
	rm -rf docs/reference/libags/tmpl
	rm -rf docs/reference/libags-audio/version.xml
	rm -rf docs/reference/libags-audio/libags_audio.xml
	rm -rf docs/reference/libags-audio/xml
	rm -rf docs/reference/libags-audio/libags-audio-html
	rm -rf docs/reference/libags-audio/tmpl
	rm -rf docs/reference/libags-gui/version.xml
	rm -rf docs/reference/libags-gui/libags_gui.xml
	rm -rf docs/reference/libags-gui/xml
	rm -rf docs/reference/libags-gui/libags-gui-html
	rm -rf docs/reference/libags-gui/tmpl
	rm -rf docs/reference/libgsequencer/version.xml
	rm -rf docs/reference/libgsequencer/libgsequencer.xml
	rm -rf docs/reference/libgsequencer/xml
	rm -rf docs/reference/libgsequencer/libgsequencer-html
	rm -rf docs/reference/libgsequencer/tmpl
	rm -rf html
	rm -f users-book-a4.fo
	rm -f users-book-letter.fo
	rm -f developers-book-a4.fo
	rm -f developers-book-letter.fo
	rm -f osc-book-a4.fo
	rm -f osc-book-letter.fo
	rm -rf pdf
	rm -rf xml
	rm -rf sphinx
	rm -f docs/reference/libags-log/Makefile
	rm -f docs/reference/libags/Makefile
	rm -f docs/reference/libags-audio/Makefile
	rm -f docs/reference/libags-gui/Makefile
	rm -f docs/reference/libgsequencer/Makefile
	rm -f unit-system-tests.mk
	rm -f functional-system-tests.mk
	rm -f docs/reference/libags-log/libags_log-decl-list.txt
	rm -f docs/reference/libags-log/libags_log-undeclared.txt
	rm -f docs/reference/libags-log/libags_log-undocumented.txt
	rm -f docs/reference/libags-log/libags_log-unused.txt
	rm -f docs/reference/libags-log/libags_log.args
	rm -f docs/reference/libags-log/libags_log.hierarchy
	rm -f docs/reference/libags-log/libags_log.prerequisites
	rm -f docs/reference/libags-log/libags_log.signals
	rm -f docs/reference/libags/libags-decl-list.txt
	rm -f docs/reference/libags/libags-undeclared.txt
	rm -f docs/reference/libags/libags-undocumented.txt
	rm -f docs/reference/libags/libags-unused.txt
	rm -f docs/reference/libags/libags.args
	rm -f docs/reference/libags/libags.hierarchy
	rm -f docs/reference/libags/libags.prerequisites
	rm -f docs/reference/libags/libags.signals
	rm -f docs/reference/libags-audio/libags_audio-decl-list.txt
	rm -f docs/reference/libags-audio/libags_audio-undeclared.txt
	rm -f docs/reference/libags-audio/libags_audio-undocumented.txt
	rm -f docs/reference/libags-audio/libags_audio-unused.txt
	rm -f docs/reference/libags-audio/libags_audio.args
	rm -f docs/reference/libags-audio/libags_audio.hierarchy
	rm -f docs/reference/libags-audio/libags_audio.prerequisites
	rm -f docs/reference/libags-audio/libags_audio.signals
	rm -f docs/reference/libags-gui/libags_gui-decl-list.txt
	rm -f docs/reference/libags-gui/libags_gui-undeclared.txt
	rm -f docs/reference/libags-gui/libags_gui-undocumented.txt
	rm -f docs/reference/libags-gui/libags_gui-unused.txt
	rm -f docs/reference/libags-gui/libags_gui.args
	rm -f docs/reference/libags-gui/libags_gui.hierarchy
	rm -f docs/reference/libags-gui/libags_gui.prerequisites
	rm -f docs/reference/libags-gui/libags_gui.signals
	rm -f docs/reference/libgsequencer/libgsequencer-decl-list.txt
	rm -f docs/reference/libgsequencer/libgsequencer-undeclared.txt
	rm -f docs/reference/libgsequencer/libgsequencer-undocumented.txt
	rm -f docs/reference/libgsequencer/libgsequencer-unused.txt
	rm -f docs/reference/libgsequencer/libgsequencer.args
	rm -f docs/reference/libgsequencer/libgsequencer.hierarchy
	rm -f docs/reference/libgsequencer/libgsequencer.prerequisites
	rm -f docs/reference/libgsequencer/libgsequencer.signals

gen-marshallers:
	cat ags_license_header > ags/object/ags_marshal.h
	glib-genmarshal --prefix=ags_cclosure_marshal --header ags/object/ags_marshallers.list >> ags/object/ags_marshal.h
	cat ags_license_header > ags/object/ags_marshal.c
	glib-genmarshal --prefix=ags_cclosure_marshal --body ags/object/ags_marshallers.list >> ags/object/ags_marshal.c
	echo "generated marshallers in ags/object/"
	cat ags_license_header > ags/widget/ags_widget_marshal.h
	glib-genmarshal --prefix=ags_widget_cclosure_marshal --header ags/widget/ags_widget_marshallers.list >> ags/widget/ags_widget_marshal.h
	cat ags_license_header > ags/widget/ags_widget_marshal.c
	glib-genmarshal --prefix=ags_widget_cclosure_marshal --body ags/widget/ags_widget_marshallers.list >> ags/widget/ags_widget_marshal.c
	echo "generated marshallers in ags/widget/"

compile-resources:
	glib-compile-resources --target=ags/app/ags_gsequencer_resource.template.c --generate-source ags/app/ags_gsequencer.gresource.xml
	glib-compile-resources --target=ags/app/ags_gsequencer_resource.template.h --generate-header ags/app/ags_gsequencer.gresource.xml
	cat ags_license_header > ags/app/ags_gsequencer_resource.h
	echo -e "" >> ags/app/ags_gsequencer_resource.h
	cat ags/app/ags_gsequencer_resource.template.h >> ags/app/ags_gsequencer_resource.h
	cat ags_gsequencer_resource_header > ags/app/ags_gsequencer_resource.c
	cat ags/app/ags_gsequencer_resource.template.c >> ags/app/ags_gsequencer_resource.c
	rm -f ags/app/ags_gsequencer_resource.template.h
	rm -f ags/app/ags_gsequencer_resource.template.c
	echo "compiled resources in ags/app/"

check-gettext:
	@if test x$(USE_NLS) != "xyes" ; then echo "Missing gettext. Rerun configure and check for" \
	"'checking whether to use NLS... yes'!" ; exit 1 ; fi

update-po: check-gettext
	cd po && $(MAKE) $(AM_MAKEFLAGS) POTFILES gsequencer.pot update-po

update-gmo: check-gettext
	cd po && $(MAKE) $(AM_MAKEFLAGS) update-gmo

force-update-gmo: check-gettext
	touch po/*.po
	cd po && $(MAKE) $(AM_MAKEFLAGS) update-gmo

force-update-gmo-%: check-gettext
	@language=`echo $@ | sed s/force-update-gmo-//` ; \
	if test ! -f po/$$language.po ; then echo "file po/$$language.po does not exist" ; exit 1 ; fi ; \
	touch po/$$language.po ; \
	cd po && $(MAKE) $(AM_MAKEFLAGS) update-gmo

.PHONY: check-gettext update-po update-gmo force-update-gmo
