#
# Copyright (C) 2006-2010 OpenWrt.org
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#
	
include $(TOPDIR)/rules.mk

#These lines concatanate the package name and list the URL location from which the package source code is to be downloaded
PKG_NAME:=expat
PKG_VERSION:=2.5.0
PKG_RELEASE:=1

#defaul original version on different platform
ifeq ($(CONFIG_ZYXEL_OPENWRT_14),y)
PKG_VERSION:=1.95.8
else ifeq ($(CONFIG_ZYXEL_OPENWRT_19),y)
PKG_VERSION:=2.2.9
endif

ifneq ($(CONFIG_expat_releaseno),)
PKG_VERSION:=$(call qstrip,$(CONFIG_expat_releaseno))
ifeq ($(strip $(CONFIG_expat_releaseno)), "2.5.0")
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.xz
else ifeq ($(strip $(CONFIG_expat_releaseno)), "2.2.9")
PKG_HASH:=1ea6965b15c2106b6bbe883397271c80dfa0331cdf821b2c319591b55eadc0a4
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.xz
else ifeq ($(strip $(CONFIG_expat_releaseno)), "1.95.8")
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.gz
PKG_CAT:=zcat
CONFIGURE_PREFIX=$(PKG_BUILD_DIR)
endif
PATCH_DIR:=patches-$(PKG_VERSION)
else
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.xz
endif

PKG_SOURCE_URL:=@ZyXEL_SITE/opensource/libs
DL_DIR:=$(TOPDIR)/dl

PKG_LICENSE:=MIT
PKG_LICENSE_FILES:=COPYING
PKG_MAINTAINER:=Felix Fietkau <nbd@openwrt.org>

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)-$(PKG_VERSION)
PKG_BUILD_DIR:=$(PKG_BUILD_DIR)

PKG_INSTALL:=1

include $(INCLUDE_DIR)/package.mk


#	exec_prefix=$(PKG_BUILD_DIR)\
#	bindir=$(PKG_BUILD_DIR)/bin\
#	man1dir=$(PKG_BUILD_DIR)/man/man1

#These lines describe what your package does and its place in the menu config

include $(INCLUDE_DIR)/host-build.mk

PKG_CPE_ID:=cpe:/a:libexpat:expat
PKG_FIXUP:=autoreconf
PKG_BUILD_PARALLEL:=1

define Package/libexpat
SECTION:=libs
CATEGORY:=Libraries
TITLE:=An XML parsing library
URL:=https://libexpat.github.io/
endef

define Package/libexpat/config
source "$(SOURCE)/Config.in"
endef

define Package/libexpat/description
A fast, non-validating, stream-oriented XML parsing library.
endef

define Package/libexpat/compile
	$(MAKE) -C $(PKG_BUILD_DIR)
endef

define Package/libexpat/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_INSTALL_DIR)/usr/lib/libexpat.so* $(1)/usr/lib
endef

TARGET_CFLAGS += $(FPIC)

CONFIGURE_ARGS += \
	--enable-shared \
	--enable-static \
	--without-docbook

HOST_CONFIGURE_ARGS += \
	--without-docbook

define Host/Install
	$(MAKE) -C $(HOST_BUILD_DIR) install
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/include
	$(CP) $(PKG_INSTALL_DIR)/usr/include/expat{,_external}.h $(1)/usr/include/

	$(INSTALL_DIR) $(1)/usr/lib/pkgconfig
	$(INSTALL_DATA) $(PKG_INSTALL_DIR)/usr/lib/pkgconfig/expat.pc $(1)/usr/lib/pkgconfig/

	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_INSTALL_DIR)/usr/lib/libexpat.{a,so*} $(1)/usr/lib/
endef

define Package/libexpat/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_INSTALL_DIR)/usr/lib/libexpat.so* $(1)/usr/lib/
endef

$(eval $(call HostBuild))
$(eval $(call BuildPackage,libexpat))

