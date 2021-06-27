FROM debian:buster-slim
MAINTAINER vilasfe

RUN echo 'deb http://deb.debian.org/debian buster-backports main' > /etc/apt/sources.list.d/backports.list

RUN apt-get -y update ; apt-get -y -t buster-backports install \
        cmake \
        g++ ; rm -rf /var/lib/apt/lists/*


