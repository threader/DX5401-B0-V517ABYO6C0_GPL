#
# Copyright (C) 2006-2014 OpenWrt.org
#
# This is free software, licensed under the GNU General Public License v2.
# See /LICENSE for more information.
#

include $(TOPDIR)/rules.mk
include $(INCLUDE_DIR)/kernel.mk

PKG_NAME:=miniupnpd

$(info =========>CONFIG_miniupnpd_releaseno=$(CONFIG_miniupnpd_releaseno))
ifeq ($(CONFIG_miniupnpd_releaseno),"2.3.1")
PKG_VERSION:=2.3.1
PKG_RELEASE:=3
PKG_SOURCE_URL:=@ZyXEL_SITE/opensource/network/services
PKG_MAINTAINER:=
PKG_LICENSE:=BSD-3-Clause
PKG_LICENSE_FILES:=LICENSE
PKG_CPE_ID:=cpe:/a:miniupnp_project:miniupnpd
PKG_INSTALL:=1
PKG_BUILD_PARALLEL:=1
IPTABLES_PATH:=$(firstword $(wildcard $(KERNEL_BUILD_DIR)/iptables-*))
else
PKG_VERSION:=1.6.20110730
PKG_RELEASE:=4
PKG_SOURCE_URL:=@ZyXEL_SITE/WIFI_Router
PKG_MD5SUM:=8bd5c0447b6dc1101b96e958ee67d3ea
MAINTAINER:=Daniel Dickinson <openwrt@cshore.neomailbox.net>
endif

$(info =========>PKG_VERSION=$(PKG_VERSION))
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.gz

PATCH_DIR:=patches_$(PKG_VERSION)
FILES_PATH:=files_$(PKG_VERSION)

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/version.mk

define Package/miniupnpd
  SECTION:=net
  CATEGORY:=Network
  PKG_BUILD_DEPENDS:=iptables libzos
  DEPENDS:=+iptables +libip4tc +libuuid +libmnl +libnfnetlink +libnetfilter-conntrack +PACKAGE_libcap:libcap
  TITLE:=Lightweight UPnP IGD, NAT-PMP & PCP daemon
  SUBMENU:=Firewall
  URL:=https://miniupnp.tuxfamily.org/
endef

define Package/miniupnpd/config
	source "$(SOURCE)/Config.in"
endef

define Package/miniupnpd/conffiles
/etc/config/upnpd
endef

define Build/Prepare
	$(call Build/Prepare/Default)
	echo "$(VERSION_NUMBER)" | tr '() ' '_' >$(PKG_BUILD_DIR)/os.openwrt
endef

ifeq ($(CONFIG_miniupnpd_releaseno),"2.3.1")
#remove arg "--igd2"
CONFIGURE_ARGS = \
	$(if $(CONFIG_IPV6),--ipv6) \
	--leasefile \
	--portinuse \
	--firewall=iptables \
	--disable-fork \
	--vendorcfg \
	--strict \
	--iptablespath=$(IPTABLES_PATH)

TARGET_CFLAGS += $(FPIC) -flto
TARGET_LDFLAGS += -Wl,--gc-sections,--as-needed
endif

ifeq ($(CONFIG_miniupnpd_releaseno),"2.3.1")
LDLIBS += -luuid -lip4tc -lip6tc -lmnl -lnetfilter_conntrack -lnfnetlink

  ifeq ($(CONFIG_PACKAGE_libcap),y)
    LDLIBS += -lcap
  endif
MKFILE_NAME =
else
LDLIBS =
MKFILE_NAME :=-f Makefile.linux
endif

UPNP_LDFLAGS=-L$(STAGING_DIR)/usr/lib -L $(STAGING_DIR)/lib
ifeq ($(CONFIG_BE8_MODE),y)
UPNP_LDFLAGS+=-Xlinker -EB -Xlinker --be8
endif

ifeq ($(CONFIG_UBOOT_ZYXEL_TARGET),"emg6765abhr")
addFLAGS = -DEMG6765abhr
else
addFLAGS = 
endif

ifeq ($(CONFIG_ABUU_CUSTOMIZATION),y)
	addFLAGS += -DABUU_CUSTOMIZATION
endif

ifeq ($(CONFIG_miniupnpd_releaseno),"1.6.20110730")
addFLAGS += -DIPTABLES_143 -I$(firstword $(wildcard $(KERNEL_BUILD_DIR)/iptables-*/include))
endif


define Build/Compile
	$(MAKE) -C $(PKG_BUILD_DIR) $(MKFILE_NAME)\
		$(TARGET_CONFIGURE_OPTS) \
		STAGING_DIR="$(STAGING_DIR)" \
		CC="$(TARGET_CC)" \
		TARGET_OPENWRT=1 \
		CFLAGS="$(TARGET_CFLAGS) -I$(STAGING_DIR)/usr/include $(addFLAGS)" \
		LDFLAGS="$(UPNP_LDFLAGS)" \
		LIBS="$(STAGING_DIR)/usr/lib/libip4tc.a" \
		LDLIBS="$(LDLIBS)"
endef

define Package/miniupnpd/install
	$(INSTALL_DIR) $(1)/usr/sbin $(1)/etc/config
ifeq ($(CONFIG_miniupnpd_releaseno),"2.3.1")
	$(INSTALL_BIN) $(PKG_INSTALL_DIR)/usr/sbin/miniupnpd $(1)/usr/sbin/miniupnpd
	$(INSTALL_CONF) ./$(FILES_PATH)/upnpd.config $(1)/etc/config/upnpd
else
	$(INSTALL_DIR) $(1)/etc/init.d $(1)/etc/config $(1)/etc/hotplug.d/iface #$(1)/etc/hotplug.d/firewall
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/miniupnpd $(1)/usr/sbin/miniupnpd
	$(INSTALL_BIN) ./$(FILES_PATH)/miniupnpd.init $(1)/etc/init.d/miniupnpd
	$(INSTALL_DATA) ./$(FILES_PATH)/miniupnpd.hotplug $(1)/etc/hotplug.d/iface/14-miniupnpd
	$(INSTALL_DIR) $(1)/usr/share/miniupnpd
	$(INSTALL_DIR) $(1)/sbin
ifeq ($(CONFIG_UBOOT_ZYXEL_TARGET),"emg6765abhr")
	$(INSTALL_BIN) ./$(FILES_PATH)/act_miniupnpd_emg6765abhr $(1)/sbin/act_miniupnpd
	$(INSTALL_CONF) ./$(FILES_PATH)/upnpd.config_emg6765abhr $(1)/etc/config/upnpd	
else
	$(INSTALL_BIN) ./$(FILES_PATH)/act_miniupnpd $(1)/sbin/act_miniupnpd
	$(INSTALL_CONF) ./$(FILES_PATH)/upnpd.config $(1)/etc/config/upnpd
endif
endif
endef
$(eval $(call BuildPackage,miniupnpd))
