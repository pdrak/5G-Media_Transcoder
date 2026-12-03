#
# Generated Makefile - do not edit!
#
# Edit the Makefile in the project folder instead (../Makefile). Each target
# has a -pre and a -post target defined where you can add customized code.
#
# This makefile implements configuration specific macros and targets.


# Environment
MKDIR=mkdir
CP=cp
GREP=grep
NM=nm
CCADMIN=CCadmin
RANLIB=ranlib
CC=gcc
CCC=g++
CXX=g++
FC=gfortran
AS=as

# Macros
CND_PLATFORM=GNU-Linux
CND_DLIB_EXT=so
CND_CONF=Release
CND_DISTDIR=dist
CND_BUILDDIR=build

# Include project Makefile
include Makefile

# Object Directory
OBJECTDIR=${CND_BUILDDIR}/${CND_CONF}/${CND_PLATFORM}

# Object Files
OBJECTFILES= \
	${OBJECTDIR}/_ext/2927479e/client_bsock_async.o \
	${OBJECTDIR}/_ext/2927479e/listener_bsock_async.o \
	${OBJECTDIR}/_ext/2927479e/net_messenger_async.o


# C Compiler Flags
CFLAGS=

# CC Compiler Flags
CCFLAGS=
CXXFLAGS=

# Fortran Compiler Flags
FFLAGS=

# Assembler Flags
ASFLAGS=

# Link Libraries and Options
LDLIBSOPTIONS=

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libbsock_async.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libbsock_async.a: ${OBJECTFILES}
	${MKDIR} -p ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}
	${RM} ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libbsock_async.a
	${AR} -rv ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libbsock_async.a ${OBJECTFILES} 
	$(RANLIB) ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libbsock_async.a

${OBJECTDIR}/_ext/2927479e/client_bsock_async.o: ../../src/socket/client_bsock_async.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/2927479e
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../include/socket -I../../deps -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/2927479e/client_bsock_async.o ../../src/socket/client_bsock_async.cpp

${OBJECTDIR}/_ext/2927479e/listener_bsock_async.o: ../../src/socket/listener_bsock_async.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/2927479e
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../include/socket -I../../deps -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/2927479e/listener_bsock_async.o ../../src/socket/listener_bsock_async.cpp

${OBJECTDIR}/_ext/2927479e/net_messenger_async.o: ../../src/socket/net_messenger_async.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/2927479e
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../include/socket -I../../deps -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/2927479e/net_messenger_async.o ../../src/socket/net_messenger_async.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
