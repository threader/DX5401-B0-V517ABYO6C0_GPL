#!/bin/sh
# autogen.sh -- Autotools bootstrapping
#
touch NEWS 
touch README
touch AUTHORS
touch ChangeLog
libtoolize --copy --force
aclocal &&\
autoheader &&\
autoconf &&\
automake --add-missing --copy
