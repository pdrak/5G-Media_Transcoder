FROM docker5gmedia/5gmedia-base-gpu

ADD transcoder /action/exec

RUN chmod +x /action/exec

RUN mkdir /vtrans_libs

ADD libpthread.so /vtrans_libs

ADD libdl-2.23.so /vtrans_libs

ADD libcudart.so.8.0.61 /vtrans_libs

ADD libnppc.so.8.0.61 /vtrans_libs

ADD libnppicc.so.8.0.61 /vtrans_libs

ADD libnppicom.so.8.0.61 /vtrans_libs

ADD libnppig.so.8.0.61 /vtrans_libs

ADD libnppisu.so.8.0.61 /vtrans_libs

ENV LD_LIBRARY_PATH /vtrans_libs







