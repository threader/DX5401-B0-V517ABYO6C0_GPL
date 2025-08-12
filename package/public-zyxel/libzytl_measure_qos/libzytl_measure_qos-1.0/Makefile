#
#   source code makefile
#
LIB_NAME      := libzytl_measure_qos
PKG_VERSION   := 1.0
PKG_NAME_VER  := $(LIB_NAME)-$(PKG_VERSION)
PKG_SRC_DIR   := $(ZYXEL_PUBLIC_PACKAGE)/$(LIB_NAME)/$(PKG_NAME_VER)

OBJS        = $(PKG_SRC_DIR)/UDPechoPlusClient.o
CURRENT_DIR = $(shell pwd)

.PHONY : $(LIB_NAME)

all: clean $(LIB_NAME)

$(LIB_NAME) : $(OBJS)
	$(CC) -shared -o $(LIB_NAME).so $(OBJS)

clean:
	rm -rf *.so
