FROM nvidia/cuda:8.0-runtime-ubuntu16.04

ADD transcoder_test_from_file /action/exec

RUN chmod +x /action/exec

RUN mkdir /vtrans_libs

ADD libpthread.so /vtrans_libs

ADD libdl-2.23.so /vtrans_libs

ADD libcudart.so.8.0 /vtrans_libs

ADD libcudart.so.8.0.61 /vtrans_libs

ADD libnppc.so.8.0 /vtrans_libs

ADD libnppc.so.8.0.61 /vtrans_libs

ADD libnppicc.so.8.0.61 /vtrans_libs

ADD libnppicom.so.8.0.61 /vtrans_libs

ADD libnppig.so.8.0.61 /vtrans_libs

ADD libnppisu.so.8.0.61 /vtrans_libs

ADD libNvPipe.so /vtrans_libs

ADD libNvPipe.so.1 /vtrans_libs

ADD libNvPipe.so.1.0.0 /vtrans_libs

ADD libnvcuvid.so.1 /vtrans_libs

ADD libnvcuvid.so.396.54 /vtrans_libs

ENV LD_LIBRARY_PATH /vtrans_libs

ENV NVIDIA_DRIVER_CAPABILITIES compute,video,utility

RUN mkdir /testdata

ADD _SpaceWars_Player1_Reconstruction_1.pay /testdata

