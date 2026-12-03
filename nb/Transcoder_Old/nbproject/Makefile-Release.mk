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
	${OBJECTDIR}/_ext/56252444/CPUImageTranscoder.o \
	${OBJECTDIR}/_ext/56252444/CortoTranscoder.o \
	${OBJECTDIR}/_ext/56252444/CortoTranscoderExtra.o \
	${OBJECTDIR}/_ext/56252444/DracoTranscoder.o \
	${OBJECTDIR}/_ext/56252444/DracoTranscoderExtra.o \
	${OBJECTDIR}/_ext/56252444/GPUImageTranscoder.o \
	${OBJECTDIR}/_ext/56252444/GPUVideoTranscoder.o \
	${OBJECTDIR}/_ext/56252444/JPEGCompressor.o \
	${OBJECTDIR}/_ext/56252444/NppJpegCoder.o \
	${OBJECTDIR}/_ext/56252444/OpenctmTranscoder.o \
	${OBJECTDIR}/_ext/56252444/OpenctmTranscoderExtra.o \
	${OBJECTDIR}/_ext/56252444/StopWatch.o \
	${OBJECTDIR}/_ext/56252444/TranStats.o \
	${OBJECTDIR}/_ext/56252444/TranStruct.o \
	${OBJECTDIR}/_ext/56252444/stbimage_impl.o \
	${OBJECTDIR}/_ext/2aa7f496/main_transcoder_multiple_qualities.o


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
LDLIBSOPTIONS=-Wl,-rpath,'../Librdkafka/src' -Wl,-rpath,'../NvPipe' ../Corto/libcorto.a ../Draco/libdraco.a ../../../../boost_1_66_0/stage/lib/libboost_system.a ../../deps/precompiled/libSimd.a ../Turbojpeg/libturbojpeg.a ../../deps/precompiled/libOpenCtmLZ4.a ../Librdkafka/src/librdkafka.so ../../../../boost_1_66_0/stage/lib/libboost_filesystem.a /usr/lib/x86_64-linux-gnu/libpthread.so ../trans_net/dist/Release/GNU-Linux/libtrans_net.a ../bsock_async/dist/Release/GNU-Linux/libbsock_async.a /usr/local/cuda/lib64/libcudart.so /usr/local/cuda/lib64/libnppc.so /usr/local/cuda/lib64/libnppicc.so /usr/local/cuda/lib64/libnppicom.so /usr/local/cuda/lib64/libnppig.so /usr/local/cuda/lib64/libnppisu.so ../NvPipe/libNvPipe.so

# Build Targets
.build-conf: ${BUILD_SUBPROJECTS}
	"${MAKE}"  -f nbproject/Makefile-${CND_CONF}.mk ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../Corto/libcorto.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../Draco/libdraco.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../../../../boost_1_66_0/stage/lib/libboost_system.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../../deps/precompiled/libSimd.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../Turbojpeg/libturbojpeg.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../../deps/precompiled/libOpenCtmLZ4.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../Librdkafka/src/librdkafka.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../../../../boost_1_66_0/stage/lib/libboost_filesystem.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: /usr/lib/x86_64-linux-gnu/libpthread.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../trans_net/dist/Release/GNU-Linux/libtrans_net.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../bsock_async/dist/Release/GNU-Linux/libbsock_async.a

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: /usr/local/cuda/lib64/libcudart.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: /usr/local/cuda/lib64/libnppc.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: /usr/local/cuda/lib64/libnppicc.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: /usr/local/cuda/lib64/libnppicom.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: /usr/local/cuda/lib64/libnppig.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: /usr/local/cuda/lib64/libnppisu.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ../NvPipe/libNvPipe.so

${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old: ${OBJECTFILES}
	${MKDIR} -p ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}
	${LINK.cc} -o ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old ${OBJECTFILES} ${LDLIBSOPTIONS}

${OBJECTDIR}/_ext/56252444/CPUImageTranscoder.o: ../../src/CPUImageTranscoder.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/CPUImageTranscoder.o ../../src/CPUImageTranscoder.cpp

${OBJECTDIR}/_ext/56252444/CortoTranscoder.o: ../../src/CortoTranscoder.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/CortoTranscoder.o ../../src/CortoTranscoder.cpp

${OBJECTDIR}/_ext/56252444/CortoTranscoderExtra.o: ../../src/CortoTranscoderExtra.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/CortoTranscoderExtra.o ../../src/CortoTranscoderExtra.cpp

${OBJECTDIR}/_ext/56252444/DracoTranscoder.o: ../../src/DracoTranscoder.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/DracoTranscoder.o ../../src/DracoTranscoder.cpp

${OBJECTDIR}/_ext/56252444/DracoTranscoderExtra.o: ../../src/DracoTranscoderExtra.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/DracoTranscoderExtra.o ../../src/DracoTranscoderExtra.cpp

${OBJECTDIR}/_ext/56252444/GPUImageTranscoder.o: ../../src/GPUImageTranscoder.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/GPUImageTranscoder.o ../../src/GPUImageTranscoder.cpp

${OBJECTDIR}/_ext/56252444/GPUVideoTranscoder.o: ../../src/GPUVideoTranscoder.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/GPUVideoTranscoder.o ../../src/GPUVideoTranscoder.cpp

${OBJECTDIR}/_ext/56252444/JPEGCompressor.o: ../../src/JPEGCompressor.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/JPEGCompressor.o ../../src/JPEGCompressor.cpp

${OBJECTDIR}/_ext/56252444/NppJpegCoder.o: ../../src/NppJpegCoder.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/NppJpegCoder.o ../../src/NppJpegCoder.cpp

${OBJECTDIR}/_ext/56252444/OpenctmTranscoder.o: ../../src/OpenctmTranscoder.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/OpenctmTranscoder.o ../../src/OpenctmTranscoder.cpp

${OBJECTDIR}/_ext/56252444/OpenctmTranscoderExtra.o: ../../src/OpenctmTranscoderExtra.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/OpenctmTranscoderExtra.o ../../src/OpenctmTranscoderExtra.cpp

${OBJECTDIR}/_ext/56252444/StopWatch.o: ../../src/StopWatch.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/StopWatch.o ../../src/StopWatch.cpp

${OBJECTDIR}/_ext/56252444/TranStats.o: ../../src/TranStats.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/TranStats.o ../../src/TranStats.cpp

${OBJECTDIR}/_ext/56252444/TranStruct.o: ../../src/TranStruct.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/TranStruct.o ../../src/TranStruct.cpp

${OBJECTDIR}/_ext/56252444/stbimage_impl.o: ../../src/stbimage_impl.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/56252444
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/56252444/stbimage_impl.o ../../src/stbimage_impl.cpp

${OBJECTDIR}/_ext/2aa7f496/main_transcoder_multiple_qualities.o: ../../src/tests/main_transcoder_multiple_qualities.cpp
	${MKDIR} -p ${OBJECTDIR}/_ext/2aa7f496
	${RM} "$@.d"
	$(COMPILE.cc) -O2 -w -DUSE_GPU -I../../include -I../../deps -I../../deps/draco-master/src -I../../deps/librdkafka-master/src -I../../deps/rapidjson-master/include -I../NvPipe/include -I/usr/local/cuda/include -I/usr/local/cuda/samples/common/inc -I/usr/local/cuda/samples/7_CUDALibraries/common/FreeImage/include -std=c++14 -MMD -MP -MF "$@.d" -o ${OBJECTDIR}/_ext/2aa7f496/main_transcoder_multiple_qualities.o ../../src/tests/main_transcoder_multiple_qualities.cpp

# Subprojects
.build-subprojects:

# Clean Targets
.clean-conf: ${CLEAN_SUBPROJECTS}
	${RM} -r ${CND_BUILDDIR}/${CND_CONF}
	${RM} -r ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/librdkafka.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libpthread.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libcudart.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libnppc.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libnppicc.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libnppicom.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libnppig.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libnppisu.so ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/libNvPipe.so
	${RM} ${CND_DISTDIR}/${CND_CONF}/${CND_PLATFORM}/transcoder_old

# Subprojects
.clean-subprojects:

# Enable dependency checking
.dep.inc: .depcheck-impl

include .dep.inc
