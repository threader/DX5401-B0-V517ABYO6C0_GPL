include $(TOPDIR)/rules.mk
PKG_NAME:=libwebsockets-x
X_ALIAS:=libwebsockets
PKG_VERSION:=4.3.1
PKG_BUILD_DIR:=$(BUILD_DIR)/$(X_ALIAS)-$(PKG_VERSION)
PKG_RELEASE=1

PKG_SOURCE:=$(X_ALIAS)-$(PKG_VERSION).tar.gz
PKG_SOURCE_URL:=@ZyXEL_SITE/opensource/libs
#LOCAL_SRC:=$(TOPDIR)/package/libs/$(PKG_NAME)/$(PKG_NAME)-$(PKG_VERSION)
CMAKE_INSTALL:=1

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

CMAKE_OPTIONS += -DDOCUMENTATION=OFF
TARGET_LDFLAGS += -lcap

define Package/$(PKG_NAME)
  SECTION:=libs
  CATEGORY:=Libraries
  URL:=https://libwebsockets.org
  DEPENDS:=+libopenssl +libcap
  TITLE:= The libwebsockets packages
endef

define Package/$(PKG_NAME)/description
Libwebsockets is a simple-to-use, MIT-license, pure C library providing client and server
for http/1, http/2, websockets, MQTT and other protocols in a security-minded,
lightweight, configurable, scalable and flexible way. It's easy to build and
cross-build via cmake and is suitable for tasks from embedded RTOS through mass
cloud serving.

It supports a lot of lightweight ancilliary implementations for things like JSON,
CBOR, JOSE, COSE, and supports OpenSSL and MbedTLS v2 and v3 out of the box for everything.
It's very gregarious when it comes to event loop sharing, supporting libuv, libevent, libev,
sdevent, glib and uloop, as well as custom event libs.
endef

define Package/$(PKG_NAME)/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_BUILD_DIR)/lib/libwebsockets.so.19 $(1)/usr/lib
	$(LN) libwebsockets.so.19 $(1)/usr/lib/libwebsockets.so
endef


$(eval $(call BuildPackage,$(PKG_NAME)))

