#!/bin/bash

PWD=$(pwd)
OPALDIR=$(pwd | awk -F/ '{print $NF}')
ZYREPO=$(which zyrepo)
OPALDIR=$(pwd | awk -F/ '{print $NF}')
DBG=""
ACT="compile"


if [ "$1" == "" ] || [ "$1" == "-?" ] || [ "$1" == "help" ]; then
	echo "[opal20mk usgae 1]: $0 <cmd>"
	echo "	<cmd>: compile | clean | show | pull | install"
	echo "		compile: compile selected package"
	echo "		clean: clean selected package"
	echo "		show: display packages in zyxel directory"
	echo "		pull: pull the latest repository"
	echo "		install: execute make install commands"
	echo ""
	echo "	ex: ./opal20mk compile"
	echo ""
	echo "[opal20mk usgae 2]: $0 <package> <dbg|clean>"
	echo "	ex: ./opal20mk zcmd"
	echo "	ex: ./opal20mk zcmd dbg"
	echo "	ex: ./opal20mk zcmd clean"
	echo "	ex: ./opal20mk install"
	echo "	ex: ./opal20mk show"
	echo "	ex: ./opal20mk help"
	exit;
elif [ "$1" == "priv" ] || [ "$1" == "pub" ] || [ "$1" == "privc" ] || [ "$1" == "pubc" ] || [ "$1" == "target" ] || [ "$1" == "targetc" ] || [ "$1" == "sdk" ]; then
	echo "[Zyxel Software Packages]: "
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" != "opal" ]; then
	    cd opal
	fi
	echo ">> ============================================="
	if [ "$1" == "priv" ] || [ "$1" == "privc" ]; then
		ls ${PWD}/package/private/zyxel/
		BDIR="${PWD}/package/private/zyxel"
	elif [ "$1" == "pub" ] || [ "$1" == "pubc" ]; then
		ls ${PWD}/package/public-zyxel
		BDIR="${PWD}/package/public-zyxel"
	elif [ "$1" == "target" ]; then
		BDIR="${PWD}/target/linux"
	elif [ "$1" == "sdk" ]; then
		BDIR="${PWD}/package/private/broadcom/brcmsdk"
	fi
	echo "<< ============================================="
	echo ""

	if [ "$1" != "target" ] && [ "$1" != "targetc" ] && [ "$1" != "sdk" ]; then
		echo "============================================="
		echo "[Enter your $1 package]: "
		read PKG
		echo "============================================="
	fi
	echo ""
	echo "Run: make $BDIR/$PKG/{complie|clean] V=s"
	echo "Compiling ......"
	echo ""

	if [ "$1" == "priv" ]; then
		make package/private/zyxel/$PKG/{clean,compile} V=s
	elif [ "$1" == "pub" ]; then
		make package/public-zyxel/$PKG/{clean,compile} V=s
	elif [ "$1" == "privc" ]; then
		make package/private/zyxel/$PKG/clean V=s
	elif [ "$1" == "pubc" ]; then
		make package/public-zyxel/$PKG/clean V=s
	elif [ "$1" == "target" ]; then
		make target/linux/compile V=s
	elif [ "$1" == "targetc" ]; then
		make target/linux/clean V=s
	elif [ "$1" == "sdk" ]; then
		make package/brcmsdk/compile V=s
	fi
	exit;
elif [ "$1" == "show" ]; then
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" != "opal" ]; then
	    cd opal
	fi
	echo "Private >> ============================================="
	ls package/private/zyxel/
	echo "Private << ============================================="
	echo ""
	echo "Public >> ============================================="
	ls package/public-zyxel/
	echo "Public << ============================================="
	echo ""
	exit;
elif [ "$1" == "checkout" ]; then
	echo "Running command: ${ZYREPO} checkout -b $2...."
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" == "opal" ]; then
	    cd ..
	fi
	${ZYREPO} checkout -b $2
	exit;
elif [ "$1" == "del_branch" ]; then
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" == "opal" ]; then
	    cd ..
	fi
    read -p "Force delete remote and local branches? [Y/N]" DEL_BRANCH
    if [ "$DEL_BRANCH" == "Y" ]; then
        #if [ "$(git branch | grep $2)" != "" ]; then
	        ${ZYREPO} foreach -c "git branch -D $2"
        #fi
        #if [ "$(git branch -a | grep \"origin\/$2\")" != "" ]; then
	        ${ZYREPO} foreach -c "git push origin --delete $2"
        #fi
    fi
	exit;
elif [ "$1" == "upload" ]; then
	echo "Running command: ${ZYREPO} upload -m yes"
	echo ""
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" == "opal" ]; then
	    cd ..
	fi
    if [ "$2" == "" ]; then
        read -p "Enter your brnach to upload: " sync_branch;
        if [ "$(git branch | grep $sync_branch)" == "" ]; then
            echo "Your branch \"$sync_branch\" is not exist!Please check again ...";
            exit;
        fi
    else
        sync_branch=$2;
    fi
    read -p "Do you really want to upload your commit($sync_branch)? [y|n]" yes_to_sync_branch;
    if [ "$yes_to_sync_branch" == "y" ] || [ "$yes_to_sync_branch" == "Y" ]; then
        ${ZYREPO} branch -b $sync_branch;
        ${ZYREPO} upload -m yes;
    fi
	exit;
elif [ "$1" == "branch" ]; then
	echo "Running command: ${ZYREPO} branch -b $2"
	echo ""
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" == "opal" ]; then
	    cd ..
	fi
    ${ZYREPO} branch -b $2
	exit;
elif [ "$1" == "pull" ]; then
	echo "Running command: ${ZYREPO} foreach -c \"git pull\" ...."
	echo ""
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" == "opal" ]; then
	    cd ..
	fi
	${ZYREPO} foreach -c "git pull"
	exit;
elif [ "$1" == "install" ]; then
	echo "Install: make ${PWD}/package/install ${DBG}; make ${PWD}/target/linux/install ${DBG}\n"
#	make ${PWD}/package/install ${DBG}; make ${PWD}/target/linux/install ${DBG};
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" != "opal" ]; then
	    cd opal
	fi
	make package/install ${DBG} V=s; make target/linux/install ${DBG} V=s;
	echo "make install down\n"
	exit;
elif [ "$1" == "extract" ]; then
	echo "Extract: make ${PWD}/target/kernel/prepare; make ${PWD}/package/prepare;"
    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" != "opal" ]; then
	    cd opal
	fi
	make target/kernel/prepare; make package/prepare;
	echo "Extract done!"
	exit;
elif [ "$1" == "mr_prepare" ]; then
	echo "Suppose we are at develop branch, now!"
    echo ""
	if [ "$OPALDIR" == "opal" ]; then
	    cd ..
	fi
	echo "Running command: ${ZYREPO} foreach -c \"git pull\" ...."
	echo ""
    ${ZYREPO} foreach -c \"git pull\"

    read -p "Enter your branch name: " MR_BRANCH
    if [ "$MR_BRANCH" != "bugfix-"* ]; then
        MR_BRANCH="bugfix-$MR_BRANCH"
    fi
    ${ZYREPO} branch -b $MR_BRANCH

    # check if directory in $<root>/opal build folder
	if [ "$OPALDIR" != "opal" ]; then
	    cd opal
        make V=s
		exit;
    fi
elif [ "$1" == "release" ] || [ "$1" == "release_dc" ] || [ "$1" == "release_all" ]; then
    AUTO_RELEASE=""

	if [ "$OPALDIR" != "opal" ]; then
        # pull to code base to the latest
	    ${ZYREPO} foreach -c "git pull"
	    cd opal
    else
	    cd ..
        # pull to code base to the latest
	    ${ZYREPO} foreach -c "git pull"
	    cd opal
	fi

    if [ -d ../brcm_504 ]; then
        # broadcomd project
        ZCFG_PLATFORM="BROADCOM"
    elif [ -d ../econet_old ]; then
        # eonet project
        ZCFG_PLATFORM="ECONET"
    else
        echo -e "Unknown platform!!\n"
        exit
    fi

    # support schedule build firmware with command input, Project proifle
    if [ "$2" != "" ]; then
        # get project profile
        RELEASE_PRJ=$(echo "$2" | awk -F'PRJ=' '{print$2}')
        if [ "$ZCFG_PLATFORM" == "BROADCOM" ]; then
            PRJ_EXIST=$(find -L defconfig -name ${RELEASE_PRJ}.defconfig)
        elif [ "$ZCFG_PLATFORM" == "ECONET" ]; then
            PRJ_EXIST=$(find -L configs -name ${RELEASE_PRJ}.defconfig)
        else
            echo -e "Unknown platform!!\n"
        fi

        DST_FOLDER="package/private/zyxel/zcfg/defcfg/$RELEASE_PRJ"
        if [ "$PRJ_EXIST" != "" ]; then
            if [ "$3" != "" ]; then
                FCS_RELEASE=$(echo "$3" | awk -F'FCS=' '{print$2}')
                DST_EXIST=$(find -L ${DST_FOLDER}/ -name zcfg_config${FCS_RELEASE}.json)
                if [ "DST_EXIST" != "" ]; then
                    RELEASE_DST="zcfg_config${FCS_RELEASE}.json"
                else
                    RELEASE_DST="zcfg_config.json"
                fi
            else
                # use default DST: zcfg_config.json
                RELEASE_DST="zcfg_config.json"
            fi
            EXE_CLEAN="Y"
            EXE_TARBALL="Y"
            AUTO_RELEASE="Y"
        else
            RELEASE_PRJ=""
        fi
    fi

    if [ "${AUTO_RELEASE}" != "Y" ]; then
        if [ "$ZCFG_PLATFORM" == "BROADCOM" ]; then
            PRJ_PROFILES=$(find -L defconfig -name *.defconfig | awk -F'/' '{print $3}' | sed "s,.defconfig,,g")
        elif [ "$ZCFG_PLATFORM" == "ECONET" ]; then
            PRJ_PROFILES=$(find -L configs -name *.defconfig | awk -F'/' '{print $3}' | sed "s,.defconfig,,g")
        else
            echo -e "Unknown platform!!\n"
            exit
        fi
        echo "${PRJ_PROFILES}"

        # select the project that you are going to release
        echo ""
        read -p "Your project profile to release? " RELEASE_PRJ
        echo ""
        if [ "${RELEASE_PRJ}" == "" ]; then
            echo "[Err]: Unknown Project!!!"
            exit
        else
            echo "Rlease Project: ${RELEASE_PRJ}\n"
        fi

        # select the dst/fsc to release
        DST_FOLDER="package/private/zyxel/zcfg/defcfg/$RELEASE_PRJ"
        AVAILABLE_DST=$(find -L ${DST_FOLDER}/ -name zcfg_config*.json | awk -F"${RELEASE_PRJ}\/" '{print $2}')
        echo "${AVAILABLE_DST}"
        echo ""
        read -p "Your prouct DST to release?" RELEASE_DST
        if [ "${RELEASE_DST}" == "" ]; then
            echo "[Err]: Unknown DST file!!!"
            exit
        else
            echo "Project DST ${RELEASE_DST}!!!"
            FCS_RELEASE=""
            if [ "RELEASE_DST" != "zcfg_config.json" ]; then
               FCS_RELEASE=$(echo ${RELEASE_DST} | sed "s,zcfg_config,,g" | sed "s,.json,,g")
               echo "FCS_Release=${FCS_RELEASE}"
            fi
        fi

        # do we need to clean the contents, first?
        read -p "Execute \"make clean\"? [Y/N] " EXE_CLEAN

        # do we need to clean the contents, first?
        read -p "tarball your source code after FW generated? [Y/N]" EXE_TARBALL
    fi

    if [ "${EXE_CLEAN}" == "Y" ] || [ "$EXE_CLEAN" == "y" ]; then
        make clean
    fi
    # compile the project, and make sure there are no compile issues
    make P=$RELEASE_PRJ V=s

    if [ ${ZCFG_PLATFORM} == "BROADCOM" ]; then
        PRODUCT_PROFILE="defconfig/${RELEASE_PRJ}/${RELEASE_PRJ}.defconfig"
    elif [ ${ZCFG_PLATFORM} == "ECONET" ]; then
        PRODUCT_PROFILE="configs/${RELEASE_PRJ}/${RELEASE_PRJ}.defconfig"
    fi
    PRODUCT_NAME=$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_MRD_PRODUCT_NAME | sed 's/"//g' | awk -F'=' '{print $2}')
    SERIAL_NO=$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_MRD_SERIAL_NO | sed 's/"//g' | awk -F'=' '{print $2}')
    FIRMWARE_ORIG_VERSION=$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_ZYXEL_FIRMWARE_VERSION | awk -F'=' '{print $2}' | sed 's/"//g')
    if [ "${FCS_RELEASE}" != "" ]; then
        TMPVER=$(cat .config | grep -w CONFIG_ZYXEL_FIRMWARE_VERSION | awk -F'=' '{print $2}' | sed 's/"//g' | grep "_${FCS_RELEASE}")
        if [ "$TMPVER" == "" ]; then
            FIRMWARE_TMP_VERSION=${FIRMWARE_ORIG_VERSION}_${FCS_RELEASE}
            FIRMWARE_DC_VERSION=${FIRMWARE_ORIG_VERSION}_${FCS_RELEASE}_$(date +"%Y%m%d")
        else
            FIRMWARE_DC_VERSION=${FIRMWARE_ORIG_VERSION}_$(date +"%Y%m%d")
        fi
    else
        FIRMWARE_DC_VERSION=${FIRMWARE_ORIG_VERSION}_$(date +"%Y%m%d")
    fi

    if [ "$1" == "release_dc" ]; then
        #echo "Original version: ${FIRMWARE_ORIG_VERSION}"
        #echo "DateCode version: ${FIRMWARE_DC_VERSION}"
        sed "s/${FIRMWARE_ORIG_VERSION}/${FIRMWARE_DC_VERSION}/g" -i .config
        FIRMWARE_VERSION=$(echo ${FIRMWARE_DC_VERSION} | sed 's/[".()]//g')
    else
        if [ "${FIRMWARE_TMP_VERSION}" != "" ]; then
            sed "s/${FIRMWARE_ORIG_VERSION}/${FIRMWARE_TMP_VERSION}/g" -i .config
            FIRMWARE_VERSION=$(echo ${FIRMWARE_TMP_VERSION} | sed 's/[".()]//g')
        else
            FIRMWARE_VERSION=$(echo ${FIRMWARE_ORIG_VERSION} | sed 's/[".()]//g')
        fi
    fi
    #FIRMWARE_VERSION=$(echo ${FIRMWARE_ORIG_VERSION} | grep -w CONFIG_ZYXEL_FIRMWARE_VERSION | sed 's/[".()]//g' | awk -F'=' '{print $2}')
    FIRMWARE_VERSION_EXT=$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_ZYXEL_FIRMWARE_VERSION_EXT | sed 's/[".()]//g' | awk -F'=' '{print $2}')
    FIRMWARE_ID=$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_ZYXEL_FIRMWARE_ID | sed 's/"//g' | awk -F'=' '{print $2}')
    TARGET_BOARD=$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_TARGET_BOARD | sed 's/"//g' | awk -F'=' '{print $2}')
    SUBTARGET_BOARD=$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_TARGET_SUBTARGET | sed 's/"//g' | awk -F'=' '{print $2}')
    echo "PLATFORM=$ZCFG_PLATFORM"
    echo "PRODUCT_NAME="$(cat .config | grep -w CONFIG_MRD_PRODUCT_NAME | sed 's/"//g' | awk -F'=' '{print $2}')
    echo "SERIAL_NO="$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_MRD_SERIAL_NO | sed 's/"//g' | awk -F'=' '{print $2}')
    echo "FIRMWARE_VERSION=${FIRMWARE_VERSION}"
    echo "FIRMWARE_VERSION_EXT="$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_ZYXEL_FIRMWARE_VERSION_EXT | sed 's/[".()]//g' | awk -F'=' '{print $2}')
    echo "FIRMWARE_ID="$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_ZYXEL_FIRMWARE_ID | sed 's/"//g' | awk -F'=' '{print $2}')
    echo "TARGET_BOARD="$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_TARGET_BOARD | sed 's/"//g' | awk -F'=' '{print $2}')
    echo "SUBTARGET_BOARD="$(cat ${PRODUCT_PROFILE} | grep -w CONFIG_TARGET_SUBTARGET | sed 's/"//g' | awk -F'=' '{print $2}')
    #echo bin/targets/${TARGET_BOARD}/${SUBTARGET_BOARD}/zyxel/ras.bin

    RELEASE_FODLER=${RELEASE_PRJ}_${FIRMWARE_VERSION}
    if [ -d ${RELEASE_FODLER} ]; then
        rm -rf ${RELEASE_FODLER}
    fi

    mkdir ${RELEASE_FODLER};
    #echo "release folder: ${RELEASE_FODLER}"
    # Record the git commit ID file
	echo "Running command: ${ZYREPO} foreach -c \"git rev-parse HEAD\" ...."
    echo " " > ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    ${ZYREPO} foreach -c "git rev-parse HEAD" >> ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    #echo "$(${ZYREPO} foreach -c "git rev-parse HEAD" | sed '/=/d' | sed '/;/d' |awk -F':' '{print$1}')" >> ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "/=\ /d" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "/opal20/d" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    #sed -i "s/opal20/* opal20/g" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "2i * opal20/opalcicd :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "4i * opal20/opal20/manifest :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "6i * opal20/zyrepo :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "8i * opal20/platform/openwrt_19_opal :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "10i * opal20/sdk/broadcom/brcm_504 :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "12i * opal20/zyxel/zyxel_private :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "14i * opal20/zyxel/zyxel_public :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "16i * opal20/opensource/share_open :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "18i * opal20/sdk/share_3rd_party :" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt

    sed -i "1i Branch: $(git branch | grep '*' | awk -F' ' '{print$2}')" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "1i ---------------------- Git Version ----------------------" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "1i Profile: $PRODUCT_NAME.defconfig\n" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "1i Project: $PRODUCT_NAME" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "1i Update/Issues Fix:\n[Put your comments here]\n" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    sed -i "1i Based on ${FIRMWARE_ORIG_VERSION} to relese ${FIRMWARE_DC_VERSION}\n" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    if [ "${FIRMWARE_VERSION_EXT}" != "" ]; then
        sed -i "1i Ext. Version: ${FIRMWARE_VERSION_EXT}\n" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt
    fi
    sed -i "1i ${FIRMWARE_VERSION}.bin\n" ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt

    # copy ROM file
    cp ${DST_FOLDER}/TE_config.rom ${RELEASE_FODLER}/

    # running make to generate release binary firmware file
    make P=$PRODUCT_NAME V=s
    if [ "${FCS_RELEASE}" != "" ]; then
        make P=$PRODUCT_NAME fcs R=${FCS_RELEASE} V=s
    fi

    ZLOADER_VERSION=$(cat package/private/zyxel/zloader/zloader-2.0/version.h | grep CONFIG_ZLOADER_VERSION | awk -F' ' '{print$3}' | sed "s/\"//g")
    echo -e "Product: $PRODUCT_NAME \n" > ${RELEASE_FODLER}/${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt
    echo -e "Firmware: $(echo $FIRMWARE_VERSION | awk -F\"${FIRMWARE_ID}\" '{print$1}') \n" >> ${RELEASE_FODLER}/${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt
    echo -e "Bootbase: V${ZLOADER_VERSION} \n" >> ${RELEASE_FODLER}/${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt

    # depending on the platform to copy image to release folder
    if [ "$ZCFG_PLATFORM" == "BROADCOM" ]; then
        BIN_PATH="bin/targets/${TARGET_BOARD}/${SUBTARGET_BOARD}/zyxel"
        SMTIMG_PATH="bin/targets/${TARGET_BOARD}/${SUBTARGET_BOARD}/zyxel/for_programming"
    elif [ "$ZCFG_PLATFORM" == "ECONET" ]; then
        echo "Trying to generate release for $ZCFG_PLATFORM-$PRODUCT_NAME ...."
        ECO_TARGET=$(ls ../econet_old/ | grep -v econet)
        BIN_PATH="bin/${ECO_TARGET}/zyxel"
        SMTIMG_PATH="bin/${ECO_TARGET}/zyxel"
    fi

    ZYBIND="../staging_dir/host/bin/zyImgBind"
    EXPBOOT="../staging_dir/host/bin/ExpressBoot3.0.exe"
    EXPBOOT_ENG="../staging_dir/host/bin/ExpressBoot_eng.exe"
    EXP_INPUT=expin.txt
    EXP_INPUT_ENG=expin_eng.txt

    echo "Trying to generate release for $ZCFG_PLATFORM-$PRODUCT_NAME ...."
    if [ -f ${BIN_PATH}/ras.bin ]; then
        # generate expressboot file
        cp ${BIN_PATH}/ras.bin  ${RELEASE_FODLER}/${FIRMWARE_VERSION}.bin
        if [ -f ${BIN_PATH}/ras_sign.bin ]; then 
            cp ${BIN_PATH}/ras_sign.bin  ${RELEASE_FODLER}/${FIRMWARE_VERSION}_sign.bin
        fi
        if [ -f ${BIN_PATH}/ras_sign_enc.bin ]; then 
            cp ${BIN_PATH}/ras_sign_enc.bin  ${RELEASE_FODLER}/${FIRMWARE_VERSION}_sign_enc.bin
        fi
        cp ${BIN_PATH}/zld.bin  ${RELEASE_FODLER}/${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm

        # running make production to generate release binary firmware production file 
        if [ "$1" == "release" ] || [ "$1" == "release_all" ]; then
            cp ${BIN_PATH}/ras.bin ${BIN_PATH}/ras2.bin

            if [ "${FIRMWARE_TMP_VERSION}" != "" ]; then
                sed "s/${FIRMWARE_TMP_VERSION}/${FIRMWARE_DC_VERSION}/g" -i .config
                sed "s/${FIRMWARE_TMP_VERSION}/${FIRMWARE_DC_VERSION}/g" -i ${PRODUCT_PROFILE}
            else
                sed "s/${FIRMWARE_ORIG_VERSION}/${FIRMWARE_DC_VERSION}/g" -i .config
                sed "s/${FIRMWARE_ORIG_VERSION}/${FIRMWARE_DC_VERSION}/g" -i ${PRODUCT_PROFILE}
            fi
            #chagne version
            make P=$PRODUCT_NAME fcs
            make P=$PRODUCT_NAME production

            echo "Trying to generate production SMT firmware ..."
            if [ -f ${SMTIMG_PATH}/*.SMT ]; then
                cp ${SMTIMG_PATH}/*.SMT ${RELEASE_FODLER}/
            fi

            echo "Trying to generate engineering ExpressBoot ..."
            cd ${RELEASE_FODLER}
            if [ -f ${ZYBIND} ]; then
                if [ ! -f ${EXPBOOT_ENG} ]; then
                    echo "File not available! (${EXPBOOT_ENG})\n"
                fi
                if [ ! -f ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm ]; then
                    echo "File not available! (${FIRMWARE_ID}.bm)\n"
                fi
                if [ ! -f "./TE_config.rom" ]; then
                    echo "File not available! (TE_config.rom)\n"
                fi
                if [ ! -f ${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt ]; then
                    echo "File not available! (${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt)\n"
                fi
                # input file for engineering expressboot generation
                #echo "ExpName: ${FIRMWARE_VERSION}_ExpressBoot_eng.exe" > ${EXP_INPUT_ENG}
                #echo "ExpBoot: ${EXPBOOT_ENG}" >> ${EXP_INPUT_ENG}
                #echo "FWLoader: ${FIRMWARE_ID}.bm" >> ${EXP_INPUT_ENG}
                #echo "DefConf: TE_config.rom" >> ${EXP_INPUT_ENG}
                #echo "VerInfo: ${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt" >> ${EXP_INPUT_ENG}
                # generate expressboot with config file
                #ln -sf ${EXPBOOT_ENG} ExpressBoot.exe
                #../${ZYBIND} rf=${EXP_INPUT_ENG}
                ${ZYBIND} -o ${FIRMWARE_VERSION}_ExpressBoot_eng.exe -e ${EXPBOOT_ENG} -b ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm -r TE_config.rom -i ${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt 

                #rm ${EXP_INPUT_ENG}
                chmod +x ${FIRMWARE_VERSION}_ExpressBoot_eng.exe
            fi
            cd ..
        fi

        echo "Trying to generate formal ExpressBoot ..."
        cd ${RELEASE_FODLER}
        if [ -f ${ZYBIND} ]; then
            # input file for expressboot generation
            #echo "ExpName: ${FIRMWARE_VERSION}_ExpressBoot.exe" > ${EXP_INPUT}
            #echo "ExpBoot: ../${EXPBOOT}" >> ${EXP_INPUT}
            #echo "FWLoader: ${FIRMWARE_ID}.bm" >> ${EXP_INPUT}
            #echo "FWImage: ${FIRMWARE_VERSION}.bin" >> ${EXP_INPUT}
            #echo "VerInfo: ${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt" >> ${EXP_INPUT}

            # generate expressboot with config file
            #ln -sf ${EXPBOOT} ExpressBoot.exe
            #../${ZYBIND} rf=${EXP_INPUT}
            if [ -f ${BIN_PATH}/${FIRMWARE_VERSION}_sign_enc.bin ]; then 
                ${ZYBIND} -o ${FIRMWARE_VERSION}_ExpressBoot.exe -e ${EXPBOOT} -b ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm -f ${FIRMWARE_VERSION}_sign_enc.bin -i ${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt 
            elif [ -f ${BIN_PATH}/${FIRMWARE_VERSION}_sign.bin ]; then 
                ${ZYBIND} -o ${FIRMWARE_VERSION}_ExpressBoot.exe -e ${EXPBOOT} -b ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm -f ${FIRMWARE_VERSION}_sign.bin -i ${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt 
            else
                ${ZYBIND} -o ${FIRMWARE_VERSION}_ExpressBoot.exe -e ${EXPBOOT} -b ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm -f ${FIRMWARE_VERSION}.bin -i ${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt 
            fi

            #rm ${EXP_INPUT}
            chmod +x ${FIRMWARE_VERSION}_ExpressBoot.exe
        fi
        cd ..

        sed "s/${FIRMWARE_DC_VERSION}/${FIRMWARE_ORIG_VERSION}/g" -i .config

        # running make production to generate release binary firmware production file 
        if [ "$1" == "release_all" ]; then
            DST_COUNT=$(find -L ${DST_FOLDER} -name zcfg_config*.json | wc -l)
            let DST_COUNT=DST_COUNT-1
            for i in $(seq 1 $DST_COUNT); do
                DSTFCS=$(find -L ${DST_FOLDER} -name zcfg_config*.json ! -name zcfg_config.json | sed "s,${DST_FOLDER}/zcfg_config,,g" | sed "s,.json,,g" | sed -n ${i}p)
                echo "DSTFCS $DSTFCS"
                FIRMWARE_TMP_VERSION=${FIRMWARE_ORIG_VERSION}_${DSTFCS}
                FIRMWARE_DC_VERSION=${FIRMWARE_ORIG_VERSION}_${DSTFCS}_$(date +"%Y%m%d")

                # update FW version
                sed "s/${FIRMWARE_ORIG_VERSION}/${FIRMWARE_TMP_VERSION}/g" -i .config

                make P=$PRODUCT_NAME fcs R=${DSTFCS} V=s

                rm -rf ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS};mkdir ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS};
                # copy TE_ROM and engineering exp tool from generic version
                cp ${RELEASE_FODLER}/${FIRMWARE_VERSION}_release_notes.txt ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_VERSION}_${DSTFCS}_release_notes.txt
                cp ${RELEASE_FODLER}/TE_config.rom ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/
                cp ${RELEASE_FODLER}/${FIRMWARE_VERSION}_ExpressBoot_eng.exe ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_VERSION}_${DSTFCS}_ExpressBoot_eng.exe
                # copy exp info from generic version
                cp ${RELEASE_FODLER}/${FIRMWARE_ID}_EXPRESSINFO_$(date +"%Y%m%d").txt ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_ID}_${DSTFCS}_EXPRESSINFO_$(date +"%Y%m%d").txt
                sed "s/${FIRMWARE_VERSION}/${FIRMWARE_VERSION}_${DSTFCS}/g" -i ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_ID}_${DSTFCS}_EXPRESSINFO_$(date +"%Y%m%d").txt

                cp ${BIN_PATH}/ras.bin ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_VERSION}_${DSTFCS}.bin
                if [ -f ${BIN_PATH}/ras_sign.bin ]; then 
                    cp ${BIN_PATH}/ras_sign.bin ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_VERSION}_${DSTFCS}_sign.bin
                fi
                if [ -f ${BIN_PATH}/ras_sign_enc.bin ]; then 
                    cp ${BIN_PATH}/ras_sign_enc.bin ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_VERSION}_${DSTFCS}_sign_enc.bin
                fi
                cp ${BIN_PATH}/zld.bin  ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm

                # create production FW
                # this depends on the encryption mechanism of flash partition, so different platform, file system may have different ways  
                # because we have no idea whether the encryption header needed to be included in the firmware or not
                #if [ -f ${BIN_PATH}/ras_sign_enc.bin ]; then 
                #    cp ${BIN_PATH}/ras_sign_enc.bin ${BIN_PATH}/ras2.bin
                #elif [ -f ${BIN_PATH}/ras_sign.bin ]; then
                #    cp ${BIN_PATH}/ras_sign.bin ${BIN_PATH}/ras2.bin
                #else
                    cp ${BIN_PATH}/ras.bin ${BIN_PATH}/ras2.bin
                #fi

                sed "s/${FIRMWARE_TMP_VERSION}/${FIRMWARE_DC_VERSION}/g" -i .config

                #chagne version
                make P=$PRODUCT_NAME fcs
                make P=$PRODUCT_NAME production
                echo "Trying to generate production SMT firmware ..."
                if [ -f ${SMTIMG_PATH}/*.SMT ]; then
                    cp ${SMTIMG_PATH}/*.SMT ${RELEASE_PRJ}_${FIRMWARE_VERSION}_${DSTFCS}/
                fi
                sed "s/${FIRMWARE_DC_VERSION}/${FIRMWARE_ORIG_VERSION}/g" -i .config

                cd ${RELEASE_FODLER}_${DSTFCS}
                if [ -f ${FIRMWARE_VERSION}_${DSTFCS}_sign_enc.bin ]; then 
                    ${ZYBIND} -o ${FIRMWARE_VERSION}_${DSTFCS}_ExpressBoot.exe -e ${EXPBOOT} -b ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm -f ${FIRMWARE_VERSION}_${DSTFCS}_sign_enc.bin -i ${FIRMWARE_ID}_${DSTFCS}_EXPRESSINFO_$(date +"%Y%m%d").txt 
                elif [ -f ${FIRMWARE_VERSION}_${DSTFCS}_sign.bin ]; then
                    ${ZYBIND} -o ${FIRMWARE_VERSION}_${DSTFCS}_ExpressBoot.exe -e ${EXPBOOT} -b ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm -f ${FIRMWARE_VERSION}_${DSTFCS}_sign.bin -i ${FIRMWARE_ID}_${DSTFCS}_EXPRESSINFO_$(date +"%Y%m%d").txt 
                else
                    ${ZYBIND} -o ${FIRMWARE_VERSION}_${DSTFCS}_ExpressBoot.exe -e ${EXPBOOT} -b ${FIRMWARE_ID}$(echo ${ZLOADER_VERSION} | sed "s/\.//g").bm -f ${FIRMWARE_VERSION}_${DSTFCS}.bin -i ${FIRMWARE_ID}_${DSTFCS}_EXPRESSINFO_$(date +"%Y%m%d").txt 
                fi
                chmod +x ${FIRMWARE_VERSION}_${DSTFCS}_ExpressBoot.exe
                cd ..
            done
        fi

        #FWNAME=${FIRMWARE_VERSION}
        #cd ${RELEASE_FODLER}
        #zip ${FWNAME}.zip ./*
        #if [ -f ../${FWNAME}.zip ]; then
        #    cp -f ../${FWNAME}.zip ../${FWNAME}_bkup.zip
        #    rm ../${FWNAME}.zip
        #fi
        #mv ${FWNAME}.zip ..
        #cd ..
    fi

    FWNAME=${FIRMWARE_VERSION}
    # do we need to clean the contents, first?
    #read -p "tarball your source code to ${PRODUCT_NAME}_${FWNAME}-$(date +"%Y%m%d").tgz? [Y/N]" EXE_TARBALL
    if [ "$EXE_TARBALL" == "Y" ] || [ "$EXE_TARBALL" == "y" ]; then
        echo "source code compress is running in background!!!!!"
        cd ..
        echo "Compress path: $(pwd)\n"
        if [ -f ${RELEASE_PRJ}_${FWNAME}-$(date +"%Y%m%d").tgz ]; then
            rm ${RELEASE_PRJ}_${FWNAME}-$(date +"%Y%m%d").tgz
        fi
        tar zcf ${RELEASE_PRJ}_${FWNAME}-$(date +"%Y%m%d").tgz ./* &
    fi

    #elif [ "$ZCFG_PLATFORM" == "ECONET" ]; then
    #    echo "Trying to generate release for $ZCFG_PLATFORM-$PRODUCT_NAME ...."
    #fi
    echo "$PRODUCT_NAME (${FWNAME}.zip) firmware release done."
	exit;
elif [ "$1" == "get_commit_id" ]; then
	if [ "$OPALDIR" == "opal" ]; then
	    cd ..
	fi
	echo "Running command: ${ZYREPO} foreach -c \"git rev-parse HEAD\" ...."
	echo ""
    ${ZYREPO} foreach -c "git rev-parse HEAD"
	exit;
else
	if [ "$OPALDIR" != "opal" ]; then
	    cd opal
	    if [ "$OPALDIR" != "opal" ]; then
		    echo "[Err]: Please enter to opal dir for build, first!"
            exit;
	    fi
	fi

    BUILD_ACT=$2
    BUILD_DIR=$(find -L package -name $1)
    if [ "$BUILD_ACT" == "" ]; then
        read -p "Input action for this build: [compile, clean, ..]" BUILD_ACT
        if [ "$BUILD_ACT" == "" ]; then
		    echo "[Err]: Unsupported action!"
		    exit;
        fi
    fi
	if [ ! -d ${BUILD_DIR} ]; then
		echo "[Err]: Unsupported package: [$1]"
		exit;
	fi

    if [ "$2" == "rebuild" ]; then
        echo "make $BUILD_DIR/{clean,compile} V=s done"
        make ${BUILD_DIR}/{clean,compile} V=s
        make package/install V=s
        make target/install V=s
    else
        make ${BUILD_DIR}/${BUILD_ACT} V=s
        echo "make $BUILD_DIR/$BUILD_ACT V=s done"
    fi
fi

if [ "$2" == "dbg" ]; then
	DBG="V=s"
elif [ "$2" == "clean" ]; then
	ACT="clean"
elif [ "$2" == "rebuild" ]; then
	ACT="{clean,compile}"
fi
# check if directory in $<root>/opal build folder
if [ "$OPALDIR" != "opal" ]; then
    cd opal
fi

echo "Build: make ${PWD}/package/private/zyxel/$1/${ACT} ${DBG}\n"
#	make ${PWD}/package/private/zyxel/$1/compile ${DBG}
#make package/private/zyxel/$1/${ACT} ${DBG}
#make $BUILD_DIR
#echo "make $1 $ACT down\n"

