include $(TOPDIR)/rules.mk
PKG_NAME:=mosquitto-x
X_ALIAS:=mosquitto
PKG_VERSION:=2.0.14
PKG_BUILD_DIR:=$(BUILD_DIR)/$(X_ALIAS)-$(PKG_VERSION)
PKG_RELEASE=1

PKG_SOURCE:=$(X_ALIAS)-$(PKG_VERSION).tar.gz
PKG_SOURCE_URL:=@ZyXEL_SITE/opensource/network/services
#LOCAL_SRC:=$(TOPDIR)/package/network/services/$(PKG_NAME)/$(PKG_NAME)-$(PKG_VERSION)
CMAKE_INSTALL:=1

#include $(INCLUDE_DIR)/local-development.mk
include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

CMAKE_OPTIONS += -DDOCUMENTATION=OFF

define Package/$(PKG_NAME)/Default
  SECTION:=net
  CATEGORY:=Network
  URL:=http://www.mosquitto.org/
endef

define Package/$(PKG_NAME)
$(call Package/$(PKG_NAME)/Default)
  MENU:=1
  TITLE:= The mosquitto packages
endef

define Package/$(PKG_NAME)/description
Mosquitto is an open source (BSD licensed) message broker that implements
the MQTT protocol version 3.1 and 3.1.1. MQTT provides a lightweight
method of carrying out messaging using a publish/subscribe model.

This package also includes some basic support for configuring via UCI
endef

define Package/mosquitto_broker-x
$(call Package/$(PKG_NAME)/Default)
  TITLE:=mosquitto - an MQTT message broker
  DEPENDS:=$(PKG_NAME) +libopenssl +libstdcpp
endef

define Package/mosquitto_broker-x/description
 Mosquitto is broker daemon
endef

define Package/libmosquitto-x
$(call Package/$(PKG_NAME)/Default)
 TITLE:=mosquitto - client library
 DEPENDS:=$(PKG_NAME) +libstdcpp +libopenssl +librt
endef

define Package/libmosquitto-x/description
 Mosquitto C base Library  
endef

define Package/libmosquittopp-x
$(call Package/$(PKG_NAME)/Default)
   TITLE:=mosquitto - client c++ library
   DEPENDS:=libmosquitto-x +libstdcpp +libopenssl
endef

define Package/libmosquittopp-x/description
 Mosquitto C++ Library wrapper for libmosquitto.
endef

define Package/$(PKG_NAME)/install
	
endef

define Package/mosquitto_broker-x/install
	$(INSTALL_DIR) $(1)/usr/sbin
	$(INSTALL_BIN)  $(PKG_BUILD_DIR)/src/mosquitto $(1)/usr/sbin/mosquitto
	$(INSTALL_DIR) $(1)/etc/mosquitto
	$(INSTALL_CONF) $(PKG_BUILD_DIR)/mosquitto.conf $(1)/etc/mosquitto/mosquitto.conf
endef

define Package/libmosquitto-x/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/lib/libmosquitto.so.1 $(1)/usr/lib/
	$(LN) libmosquitto.so.1 $(1)/usr/lib/libmosquitto.so
endef

define Package/libmosquittopp-x/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/lib/cpp/libmosquittopp.so.1 $(1)/usr/lib/
	$(LN) libmosquittopp.so.1 $(1)/usr/lib/libmosquittopp.so
endef



$(eval $(call BuildPackage,$(PKG_NAME)))
$(eval $(call BuildPackage,libmosquitto-x))
$(eval $(call BuildPackage,libmosquittopp-x))
$(eval $(call BuildPackage,mosquitto_broker-x))

