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
	${OBJECTDIR}/_ext/2aa7f496/simulator.o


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
LDLIBSOPTIONS=../../../../boost_1_66_0/stage/lib/libboost_system.a ../../deps/precompiled/libpthread.so ../Socket/dist/Release/GNU-Linux/libsocket.a

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator: ../../../../boost_1_66_0/stage/lib/libboost_system.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator: ../../deps/precompiled/libpthread.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator: ../Socket/dist/Release/GNU-Linux/libsocket.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator: ${OBJECTFILES}
	${MKDIR} -p ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}
	${LINK.cc} -o ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator ${OBJECTFILES} ${LDLIBSOPTIONS}

${OBJECTDIR}/_ext/56252444/StopWatch.o: ../../src/StopWatch.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps/rx -I../../deps -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/StopWatch.o ../../src/StopWatch.cpp

${OBJECTDIR}/_ext/56252444/periodic_timer.o: ../../src/periodic_timer.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps/rx -I../../deps -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/periodic_timer.o ../../src/periodic_timer.cpp

${OBJECTDIR}/_ext/2aa7f496/simulator.o: ../../src/tests/simulator.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/2aa7f496
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps/rx -I../../deps -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/2aa7f496/simulator.o ../../src/tests/simulator.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}
	${RM} -r ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libpthread.so
	${RM} ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/simulator

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
