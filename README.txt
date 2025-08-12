ReadMe for V5.17(ABYO.6)C0


0. Introduction

  This file will show you how to build the DX5401-B0 series linux system,
  please note, the download image will overwrite the original image existed in the flash memory of EV board.


1. Files list

   A. README				- This file

   B. V517ABYO6C0_GPL.tgz	- Open Source Code of DX5401-B0 family and Open Source Code of Toolchain


2. Prepare the build OS.

   We suggest using the Linux distribution to setup your environment for reduce compatible issue.

    Install ubuntu-16.04 LTS https://releases.ubuntu.com/16.04.7/ubuntu-16.04.7-desktop-amd64.iso


3. Prepare the compiler environment

   Install the following necessary tools 

    $ sudo apt-get update
    $ sudo apt-get upgrade

    $ sudo apt-get install bash
    $ sudo apt-get install build-essential subversion git-core libncurses5-dev
    $ sudo apt-get install zlib1g-dev gawk flex quilt libssl-dev xsltproc libxml-parser-perl mercurial bzr ecj cvs libglib2.0-dev
    $ sudo apt-get install autoconf automake
	$ sudo apt-get install uuid-dev

    $ sudo update-alternatives --install /bin/sh sh /bin/bash 100

    $ sudo add-apt-repository ppa:git-core/ppa
    $ sudo apt-get update
    $ sudo apt-get install git -y

    $ sudo add-apt-repository ppa:deadsnakes/ppa
    $ sudo apt-get update
    $ sudo apt-get install python3.5 python3.5-dev python3.5-gdbm
    $ cd /usr/bin
    $ sudo rm python3
    $ sudo ln -s python3.5 python3

    $ sudo apt-get install bc libc6-dev-i386 curl -y
    $ sudo curl -sL https://deb.nodesource.com/setup_8.x | sudo -E bash -
    $ sudo apt-get update
    $ sudo apt-get install -y  --force-yes nodejs --fix-missing



4. Extract the open source code

	$ tar zxvf <FW Tarbal File>


5. Build the firmware for Web-GUI upgrade using

   Change the directory into extrated directory

	$ cd <extrated directory>

	
   Clean and build the firmware

	$ make dirclean
	$ make


6. The image is in the images directory.

    The firmware image will locate at <extrated directory>/bin/brcm963xx-glibc/zyxel/ras.bin
    You can use it update DX5401-B0 series by using the firmware update procedure.


7. If compile error, please re-run make with V=s to see what's going on

   7.1. WARNING: 'aclocal-1.14' is missing on your system.
	
   Check what version running
	
	$ aclocal --version

   If version is not 1.14, please download and install automake-1.14 manually
   
	$ wget http://ftp.gnu.org/gnu/automake/automake-1.14.tar.gz
	$ tar xvzf automake-1.14.tar.gz
	$ cd automake-1.14
	$ ./configure
	$ make
	$ sudo make install


# threader
repack dl/broadcom_sdk_502L07_pkg.tar.bz2 to broadcom_sdk_502L07_pkg.tar.xz
