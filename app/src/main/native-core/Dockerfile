FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    curl \
    pkg-config \
    ninja-build \
    openjdk-17-jdk \ 
    wget \
    unzip \
    libsqlite3-dev \
    && rm -rf /var/lib/apt/lists/*

# GoogleTest via source (best practice)
WORKDIR /opt
RUN git clone https://github.com/google/googletest.git && \
    cd googletest && \
    cmake -S . -B build && \
    cmake --build build && \
    cmake --install build

# Download en installeer Android NDK
# Gebruik r27c (de huidige stabiele versie)
ENV ANDROID_NDK_VERSION=r27c
ENV ANDROID_NDK_HOME=/opt/android-ndk

RUN wget -q https://dl.google.com/android/repository/android-ndk-${ANDROID_NDK_VERSION}-linux.zip \
    && unzip -q android-ndk-${ANDROID_NDK_VERSION}-linux.zip -d /opt \
    && mv /opt/android-ndk-${ANDROID_NDK_VERSION} ${ANDROID_NDK_HOME} \
    && rm android-ndk-${ANDROID_NDK_VERSION}-linux.zip

WORKDIR /workspace
#COPY . /workspace

#export ASAN_OPTIONS=detect_leaks=1:abort_on_error=1
#export TSAN_OPTIONS=halt_on_error=1