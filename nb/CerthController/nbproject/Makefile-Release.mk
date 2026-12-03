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
	${OBJECTDIR}/_ext/82717935/imgui_impl_glfw.o \
	${OBJECTDIR}/_ext/82717935/imgui_impl_opengl3.o \
	${OBJECTDIR}/_ext/ce876ba3/imgui.o \
	${OBJECTDIR}/_ext/ce876ba3/imgui_demo.o \
	${OBJECTDIR}/_ext/ce876ba3/imgui_draw.o \
	${OBJECTDIR}/_ext/ce876ba3/imgui_widgets.o \
	${OBJECTDIR}/_ext/56252444/StopWatch.o \
	${OBJECTDIR}/_ext/2aa7f496/certh_controller.o \
	${OBJECTDIR}/_ext/5d1a74ad/gl3w.o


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
LDLIBSOPTIONS=../../../../boost_1_66_0/stage/lib/libboost_system.a ../Glfw/src/libglfw3.a /usr/lib/x86_64-linux-gnu/libpthread.so ../bsock_async/dist/Release/GNU-Linux/libbsock_async.a

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller: ../../../../boost_1_66_0/stage/lib/libboost_system.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller: ../Glfw/src/libglfw3.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller: /usr/lib/x86_64-linux-gnu/libpthread.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller: ../bsock_async/dist/Release/GNU-Linux/libbsock_async.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller: ${OBJECTFILES}
	${MKDIR} -p ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}
	${LINK.cc} -o ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller ${OBJECTFILES} ${LDLIBSOPTIONS} -ldl -lX11

${OBJECTDIR}/_ext/82717935/imgui_impl_glfw.o: ../../deps/imgui-master/examples/imgui_impl_glfw.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/82717935
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/82717935/imgui_impl_glfw.o ../../deps/imgui-master/examples/imgui_impl_glfw.cpp

${OBJECTDIR}/_ext/82717935/imgui_impl_opengl3.o: ../../deps/imgui-master/examples/imgui_impl_opengl3.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/82717935
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/82717935/imgui_impl_opengl3.o ../../deps/imgui-master/examples/imgui_impl_opengl3.cpp

${OBJECTDIR}/_ext/ce876ba3/imgui.o: ../../deps/imgui-master/imgui.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/ce876ba3
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/ce876ba3/imgui.o ../../deps/imgui-master/imgui.cpp

${OBJECTDIR}/_ext/ce876ba3/imgui_demo.o: ../../deps/imgui-master/imgui_demo.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/ce876ba3
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/ce876ba3/imgui_demo.o ../../deps/imgui-master/imgui_demo.cpp

${OBJECTDIR}/_ext/ce876ba3/imgui_draw.o: ../../deps/imgui-master/imgui_draw.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/ce876ba3
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/ce876ba3/imgui_draw.o ../../deps/imgui-master/imgui_draw.cpp

${OBJECTDIR}/_ext/ce876ba3/imgui_widgets.o: ../../deps/imgui-master/imgui_widgets.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/ce876ba3
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/ce876ba3/imgui_widgets.o ../../deps/imgui-master/imgui_widgets.cpp

${OBJECTDIR}/_ext/56252444/StopWatch.o: ../../src/StopWatch.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/StopWatch.o ../../src/StopWatch.cpp

${OBJECTDIR}/_ext/2aa7f496/certh_controller.o: ../../src/tests/certh_controller.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/2aa7f496
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -I../../deps/imgui-master -I../../deps/imgui-master/examples -I../Gl3w/include -I../../deps/glfw-master/include -I../../../../boost_1_66_0 -I../../include/socket -I../../deps -I../../include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/2aa7f496/certh_controller.o ../../src/tests/certh_controller.cpp

${OBJECTDIR}/_ext/5d1a74ad/gl3w.o: ../Gl3w/src/gl3w.c
	${MKDIR} -p ${OBJECTDIR}/_ext/5d1a74ad
	${RM} "$@.d"
	$(COMPILE.c) -O2 -I../Gl3w/include -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/5d1a74ad/gl3w.o ../Gl3w/src/gl3w.c

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}
	${RM} -r ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libpthread.so
	${RM} ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/certhcontroller

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
