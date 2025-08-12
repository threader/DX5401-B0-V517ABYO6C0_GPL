#
# Copyright (C) 2006-2012 OpenWrt.org
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#

include $(TOPDIR)/rules.mk

PKG_NAME:=ntfs-3g_ntfsprogs
PKG_VERSION:=2021.8.22
PKG_RELEASE:=2

#defaul original version on different platform
ifeq ($(CONFIG_ZYXEL_OPENWRT_14),y)
PKG_VERSION:=2018.76
else ifeq ($(CONFIG_ZYXEL_OPENWRT_19),y)
PKG_VERSION:=2017.3.23
endif

ifneq ($(CONFIG_ntfsprogs_releaseno),)
PKG_VERSION:=$(call qstrip,$(CONFIG_ntfsprogs_releaseno))
ifeq ($(strip $(CONFIG_ntfsprogs_releaseno)), "2013.1.13")
PKG_NAME:=ntfs-3g
endif
endif

PATCH_DIR:=patches-$(PKG_VERSION)

PKG_SOURCE_URL:=@ZyXEL_SITE/opensource/network/services
PKG_SOURCE_URL+= https://tuxera.com/opensource

PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tgz

PKG_LICENSE:=GPL-2.0 LGPL-2.0
PKG_LICENSE_FILES:=COPYING COPYING.LIB
PKG_CPE_ID:=cpe:/a:ntfs-3g:ntfs-3g

PKG_MAINTAINER:=Ted Hess <thess@kitschensync.net>

#PKG_FIXUP:=autoreconf
PKG_INSTALL:=1

# release contains fuseext/int hint
PKG_RELEASE:=$(PKG_RELEASE)$(if $(CONFIG_PACKAGE_NTFS-3G_USE_LIBFUSE),-fuseext,-fuseint)

PKG_INSTALL:=1

include $(INCLUDE_DIR)/package.mk

# MAKE_PATH:=test
# CONFIGURE_PATH:=test

define Package/ntfs-3g
  SECTION:=utils
  CATEGORY:=Utilities
  TITLE:=Stable Read/Write NTFS Driver
  SUBMENU:=Filesystem
  DEPENDS:= +libpthread
#  URL:=
endef

define Package/ntfs-3g/description
	Ntfs-3g is a NTFS driver, which can create, remove, rename,
	move files, directories, hard links, and streams. It can read
	and write files, including streams and sparse files. It can
	handle special files like symbolic links, devices, and FIFOs.
	Moreover it can also read transparently compressed files.
endef

#Disable Dependencies Check
define CheckDependencies
endef

define Package/ntfs-3g/config
    source "$(SOURCE)/Config.in"
endef

CONFIGURE_ARGS += \
		--enable-shared \
		--enable-static \

MAKE_FLAGS += DYNEXP=

# define Build/Compile
	# $(MAKE) -C $(PKG_BUILD_DIR)/
# endef

define Package/ntfs-3g/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(INSTALL_DIR) $(1)/usr/bin
	$(CP) $(PKG_BUILD_DIR)/libntfs-3g/.libs/libntfs-3g.so* $(1)/usr/lib/
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/src/.libs/ntfs-3g $(1)/usr/bin/
	$(STRIP) $(1)/usr/bin/ntfs-3g
endef

$(eval $(call BuildPackage,ntfs-3g))
