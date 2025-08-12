#
# Copyright (C) 2006-2012 OpenWrt.org
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#

include $(TOPDIR)/rules.mk
include $(INCLUDE_DIR)/kernel.mk

PKG_NAME:=pure-ftpd
PKG_VERSION:=1.0.30
PKG_RELEASE:=2

ifneq ($(CONFIG_pureftpd_releaseno),)
PKG_VERSION:=$(call qstrip,$(CONFIG_pureftpd_releaseno))
ifeq ($(strip $(CONFIG_pureftpd_releaseno)), "1.0.50")
TARGET_LDFLAGS += -ljson -lzcmd_tool -lzcfg_fe_rdm_struct -lzyutil -lzyflash -lzyshm -lzcfg_fe_rdm_access
endif

PATCH_DIR:=patches-$(PKG_VERSION)
endif

PKG_SOURCE_URL:=@ZyXEL_SITE/opensource/network/services
PKG_SOURCE_URL+= https://download.pureftpd.org/pub/pure-ftpd/releases/
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.gz
DL_DIR:=$(TOPDIR)/dl

PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)-$(PKG_VERSION)

include $(INCLUDE_DIR)/package.mk

define Package/pure-ftpd
  SECTION:=net
  CATEGORY:=Base system
  TITLE:=A secure and standard-conformant FTP server.
  DEPENDS:=+libzcfg_msg +libzcmd_tool +libjson-c +libzcfg_fe_rdm_access +libzcfg_fe_rdm_struct +libzyutil +libopenssl +PACKAGE_libcap:libcap +PACKAGE_libssp:libssp
  ifeq ($(CONFIG_ZYXEL_OPENWRT_14),y)
    DEPENDS += +libjson +libcrypto
  endif
  DEPENDS+=+base-files-prebuild
endef

ifeq ($(CONFIG_ZYXEL_REMOTE_ACCESS_PRIVILEGE),y)
	CFLAGS += -DZYXEL_REMOTE_ACCESS_PRIVILEGE
endif

ifeq ($(CONFIG_ZYXEL_REMOTE_ACCOUNT_ACCESS_PRIVILEGE),y)
	CFLAGS += -DZYXEL_REMOTE_ACCOUNT_ACCESS_PRIVILEGE
endif

ifeq ($(CONFIG_ABUU_CUSTOMIZATION),y)
	CFLAGS += -DABUU_CUSTOMIZATION
endif

ifeq ($(CONFIG_ZYXEL_REMOMGMT_ONLY_HTTPS_ALLOWS_FOR_WLAN_CONNECT),y)
	CFLAGS += -DZYXEL_REMOMGMT_ONLY_HTTPS_ALLOWS_FOR_WLAN_CONNECT
endif

#TT
ifeq ($(CONFIG_MSTC_ACGK_MULTI_USER),y)
	CFLAGS += -DMSTC_ACGK_MULTI_USER
endif

ifeq ($(CONFIG_ZYXEL_ACGK_CUSTOMIZATION),y)
	CFLAGS += -DZYXEL_ACGK_CUSTOMIZATION
endif

ifeq ($(CONFIG_SMALL_RAM),y)
	FTP_CFLAGS += -DSMALL_RAM
endif

ifeq ($(CONFIG_HAWAIIAN_TELCOM),y)
FTP_CFLAGS += -DHAWAIIAN_TELCOM
endif

ifeq ($(CONFIG_CBT_CUSTOMIZATION),y)
FTP_CFLAGS += -DCBT_CUSTOMIZATION
endif

ifeq ($(CONFIG_ABOG_CUSTOMIZATION),y)
FTP_CFLAGS += -DABOG_CUSTOMIZATION
endif

ifeq ($(CONFIG_ABZQ_CUSTOMIZATION),y)
FTP_CFLAGS += -DCONFIG_ABZQ_CUSTOMIZATION
endif

ifeq ($(CONFIG_USE_MUSL),y)
    CFLAGS += -DLIBC_USE_MUSL
endif

define Package/pure-ftpd/config
    source "$(SOURCE)/Config.in"
endef


define Build/Configure
	$(call Build/Configure/Default, \
		--with-throttling \
		--with-virtualchroot \
		LDFLAGS="$(TARGET_LDFLAGS) -lcrypto -lzos -lzlog -lzcfg_msg " \
		CFLAGS="$(CFLAGS) $(FTP_CFLAGS)" \
	)
endef

define Package/pure-ftpd/install
	$(INSTALL_DIR) $(1)/usr/sbin
	$(CP) $(PKG_BUILD_DIR)/src/$(PKG_NAME) $(1)/usr/sbin
	$(INSTALL_DIR) $(1)/etc/pure-ftpd
ifeq ("$(strip $(PKG_VERSION))", "1.0.50")
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/pure-ftpd.conf $(1)/etc/pure-ftpd
else
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/configuration-file/pure-ftpd.conf $(1)/etc/pure-ftpd
endif
endef

$(eval $(call BuildPackage,pure-ftpd))
