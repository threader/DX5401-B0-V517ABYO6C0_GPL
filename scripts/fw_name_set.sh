#!/bin/sh

FW_RELEASE_TYPE=$1
FW_VERSION=`cat .config | grep "CONFIG_ZYXEL_FIRMWARE_VERSION=" | cut -d'=' -f2 | cut -d'"' -f2`

if [ "$FW_RELEASE_TYPE" == "release" ]; then
if [ "${FW_VERSION##*_}" == "eng" ]; then
	grep CONFIG_ZYXEL_FIRMWARE_VERSION $TOPDIR/.config | sed -i s/$FW_VERSION/${FW_VERSION%*${FW_VERSION:(-4)}}/g $TOPDIR/.config
	echo "Change FW to release FW"
else
	echo "already release FW"
	#	exit 0
fi
else
if [ "${FW_VERSION##*_}" != "eng" ]; then
	grep CONFIG_ZYXEL_FIRMWARE_VERSION $TOPDIR/.config | sed -i s/$FW_VERSION/$FW_VERSION\_eng/g $TOPDIR/.config
	echo "Change FW to debug FW"
else
	echo "already debug FW"
	#	exit 0
fi
fi