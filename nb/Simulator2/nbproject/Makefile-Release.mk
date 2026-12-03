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
	${OBJECTDIR}/_ext/56252444/StopWatch.o \
	${OBJECTDIR}/_ext/56252444/periodic_timer.o \
	${OBJECTDIR}/_ext/2aa7f496/simulator2.o \
	${OBJECTDIR}/_ext/79fe9b7b/trans_net_mod.o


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
LDLIBSOPTIONS=../../../../boost_1_66_0/stage/lib/libboost_system.a /usr/lib/x86_64-linux-gnu/libpthread.so ../bsock_async/dist/Release/GNU-Linux/libbsock_async.a

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator2

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator2: ../../../../boost_1_66_0/stage/lib/libboost_system.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator2: /usr/lib/x86_64-linux-gnu/libpthread.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator2: ../bsock_async/dist/Release/GNU-Linux/libbsock_async.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator2: ${OBJECTFILES}
	${MKDIR} -p ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}
	${LINK.cc} -o ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator2 ${OBJECTFILES} ${LDLIBSOPTIONS}

${OBJECTDIR}/_ext/56252444/StopWatch.o: ../../src/StopWatch.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps/rx -I../../deps -I../../include/trans_net -I../../include/socket/interface -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/StopWatch.o ../../src/StopWatch.cpp

${OBJECTDIR}/_ext/56252444/periodic_timer.o: ../../src/periodic_timer.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps/rx -I../../deps -I../../include/trans_net -I../../include/socket/interface -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/periodic_timer.o ../../src/periodic_timer.cpp

${OBJECTDIR}/_ext/2aa7f496/simulator2.o: ../../src/tests/simulator2.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/2aa7f496
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps/rx -I../../deps -I../../include/trans_net -I../../include/socket/interface -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/2aa7f496/simulator2.o ../../src/tests/simulator2.cpp

${OBJECTDIR}/_ext/79fe9b7b/trans_net_mod.o: ../../src/trans_net/trans_net_mod.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/79fe9b7b
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps/rx -I../../deps -I../../include/trans_net -I../../include/socket/interface -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/79fe9b7b/trans_net_mod.o ../../src/trans_net/trans_net_mod.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}
	${RM} -r ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libpthread.so
	${RM} ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator2

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
