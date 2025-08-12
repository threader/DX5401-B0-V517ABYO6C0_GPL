include $(TOPDIR)/rules.mk

PKG_NAME:=syslog-ng
PKG_VERSION:=$(call qstrip,$(CONFIG_SYSLOGNG_VERSION))
PKG_RELEASE:=1



PKG_SOURCE:=$(PKG_NAME)_$(PKG_VERSION).tar.gz
#PKG_SOURCE_URL:=https://github.com/syslog-ng/syslog-ng/releases/download/$(PKG_NAME)-$(PKG_VERSION)/
PKG_SOURCE_URL:=@ZyXEL_SITE/opensource/utils
ifeq ($(strip $(CONFIG_SYSLOGNG_VERSION)),"3.38.1")
PKG_HASH:=5491f686d0b829b69b2e0fc0d66a62f51991aafaee005475bfa38fab399441f7
endif

PATCH_DIR:=patches-$(PKG_VERSION)

ifeq ($(strip $(CONFIG_SYSLOGNG_VERSION)),"3.38.1")
PKG_MAINTAINER:=Josef Schlehofer <josef.schlehofer@nic.cz>
PKG_LICENSE:=LGPL-2.1-or-later GPL-2.0-or-later
PKG_LICENSE_FILES:=COPYING LGPL.txt GPL.txt
PKG_CPE_ID:=cpe:/a:balabit:syslog-ng
PKG_BUILD_PARALLEL:=1
PKG_BUILD_DEPENDS:= \
	HOST_OS_MACOS:fakeuname/host \

PKG_CONFIG_DEPENDS:= \
	CONFIG_IPV6 \

endif

PKG_INSTALL:=1


include $(INCLUDE_DIR)/package.mk
ifeq ($(strip $(CONFIG_SYSLOGNG_VERSION)),"3.38.1")
include $(INCLUDE_DIR)/nls.mk
ifeq ($(CONFIG_HOST_OS_MACOS),y)
    include ../../utils/fakeuname/fakeuname.mk
endif
endif

ifeq ($(strip $(CONFIG_SYSLOGNG_VERSION)),"2.0.10")
include $(TOPDIR)/package/syslog-ng/Makefile-2.0.10
endif

ifeq ($(strip $(CONFIG_SYSLOGNG_VERSION)),"3.38.1")
include $(TOPDIR)/package/syslog-ng/Makefile-3.38.1
endif

define Package/syslog-ng
  SECTION:=admin
  CATEGORY:=Administration
  TITLE:=A powerful syslog daemon
  URL:=https://www.syslog-ng.com/products/open-source-log-management/
  DEPENDS:=+libpcre +glib2 +libopenssl +libpthread +librt +zlib +libdbi ZYXEL_OPENWRT_14:libjson !ZYXEL_OPENWRT_14:libjson-c +libcurl +libuuid +SYSLOGNG_LOGROTATE:logrotate
endef

define Package/syslog-ng/description
  syslog-ng reads and logs messages to the system console, log
  files, other machines and/or users as specified by its
  configuration file.
endef

define Package/syslog-ng/config
	select PACKAGE_libzcfg_msg if PACKAGE_zcfg
	select PACKAGE_libzcmd_tool if PACKAGE_zcfg
	select PACKAGE_libjson if PACKAGE_zcfg
	select PACKAGE_libzcfg_fe_rdm_access if PACKAGE_zcfg
	select PACKAGE_libzcfg_fe_rdm_struct if PACKAGE_zcfg
	select PACKAGE_libzcfg_fe_dal if PACKAGE_zcfg

source "$(SOURCE)/Config.in"
endef

ifeq ("$(strip ${ZCFG_PLATFORM})","BROADCOM")
ifeq ("$(strip ${BRCM_SDK_VERSION})","502L04")
TARGET_CFLAGS += -DSUPPORT_502L04
endif
endif

ZYLIBS:=-ljson -lzcfg_msg -lzcmd_tool -lzcfg_fe_rdm_access -lzcfg_fe_rdm_struct -lzlog -lzos
ifneq ($(CONFIG_PACKAGE_libiconv-full),)
ZYLIBS += -liconv
endif
ifneq ($(CONFIG_PACKAGE_libintl-full),)
ZYLIBS += -lintl
endif

$(eval $(call BuildPackage,syslog-ng))