lib_LTLIBRARIES = libdm_fe_api.la

library_includedir = $(includedir)/

library_include_HEADERS  = dm_fe_api.h dm_fe_define.h
						   
libdm_fe_api_la_SOURCES  = dm_fe_common.c dm_fe_api.c

libdm_fe_api_la_CFLAGS = $(AM_CFLAGS) -I$./ -I$(includedir)/zcfg
libdm_fe_api_la_CPPFLAGS = $(AM_CPPFLAGS)
libdm_fe_api_la_CXXFLAGS = $(AM_CXXFLAGS)
libdm_fe_api_la_LDFLAGS = $(AM_LDFLAGS) -version-info $(PACKAGE_MAJOR_VERSION):$(PACKAGE_MINOR_VERSION):$(PACKAGE_PATCH_VERSION)
