#
#   source code makefile
#
LIB_NAME      := libzytl_measure_twl
PKG_VERSION   := 1.0
PKG_NAME_VER  := $(LIB_NAME)-$(PKG_VERSION)
PKG_SRC_DIR   := $(ZYXEL_PUBLIC_PACKAGE)/$(LIB_NAME)/$(PKG_NAME_VER)

OBJS1        = $(PKG_SRC_DIR)/TWLsender.o
OBJS2        = $(PKG_SRC_DIR)/TWLreflector.o
CURRENT_DIR = $(shell pwd)

.PHONY : $(LIB_NAME)

all: clean $(LIB_NAME)

$(LIB_NAME) : $(OBJS1) $(OBJS2)
	$(CC) -shared -o $(LIB_NAME).so $(OBJS1) $(OBJS2)

clean:
	rm -rf *.so