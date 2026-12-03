FROM docker5gmedia/5gmedia-base-gpu:0.2

ADD transcoderlauncher /action/exec

ADD executables /executables

ADD conf /conf

RUN chmod +x /action/exec

RUN chmod +x /executables

ENV NVIDIA_VISIBLE_DEVICES all

ENV NVIDIA_DRIVER_CAPABILITIES video,compute,utility

