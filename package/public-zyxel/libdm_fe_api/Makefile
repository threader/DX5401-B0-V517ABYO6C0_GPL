include $(TOPDIR)/rules.mk

PKG_NAME:=libdm_fe_api
PKG_VERSION:=1.0
PKG_BUILD_DIR:=$(BUILD_DIR)/$(PKG_NAME)-$(PKG_VERSION)
PKG_RELEASE:=1

PKG_FIXUP:=autoreconf
PKG_INSTALL:=1

include $(INCLUDE_DIR)/package.mk
	

PKG_BUILD_DEPENDS:=zcfg

# Source settings (i.e. where to find the source codes)
# This is a custom variable, used below
SOURCE_DIR:=$(TOPDIR)/package/public-zyxel/$(PKG_NAME)/$(PKG_NAME)-$(PKG_VERSION)

define Package/$(PKG_NAME)
  SECTION:=net
  CATEGORY:=Zyxel Packages
  TITLE:=The libdm_fe_api library for Data module  
  DEPENDS:=+libzcfg_fe_rdm_access +libzcfg_fe_rdm_string +libzcfg_msg +libzcfg_fe_schema +libzos
endef

define CheckDependencies
endef

# Package preparation instructions; create the build directory and copy the source code. 
# The last command is necessary to ensure our preparation instructions remain compatible with the patching system.
define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	cp -af $(SOURCE_DIR)/* $(PKG_BUILD_DIR)
	$(Build/Patch)
endef

define Package/$(PKG_NAME)/description
  The library provides API for access Data module via Zyxel FrontEnd bus   
endef

define Build/InstallDev
	$(INSTALL_DIR) $(1)/usr/include/
	$(CP) $(PKG_INSTALL_DIR)/usr/include/dm_fe_api.h $(1)/usr/include/
	$(CP) $(PKG_INSTALL_DIR)/usr/include/dm_fe_define.h $(1)/usr/include/
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_INSTALL_DIR)/usr/lib/libdm_fe_api.so* $(1)/usr/lib/
endef

define Package/$(PKG_NAME)/install
	$(INSTALL_DIR) $(1)/usr/lib
	$(CP) $(PKG_INSTALL_DIR)/usr/lib/libdm_fe_api.so* $(1)/usr/lib/
endef

$(eval $(call BuildPackage,$(PKG_NAME)))

