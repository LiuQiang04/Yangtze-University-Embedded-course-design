FROM ubuntu:24.04

# 设置非交互式环境和编码
ENV DEBIAN_FRONTEND=noninteractive
ENV LANG=C.UTF-8
ENV LC_ALL=C.UTF-8
ENV LANGUAGE=C.UTF-8

# 更换镜像源
RUN echo "deb http://mirrors.aliyun.com/ubuntu/ noble main restricted universe multiverse" > /etc/apt/sources.list && \
    echo "deb http://mirrors.aliyun.com/ubuntu/ noble-security main restricted universe multiverse" >> /etc/apt/sources.list && \
    echo "deb http://mirrors.aliyun.com/ubuntu/ noble-updates main restricted universe multiverse" >> /etc/apt/sources.list && \
    echo "deb http://mirrors.aliyun.com/ubuntu/ noble-backports main restricted universe multiverse" >> /etc/apt/sources.list && \
    rm -f /etc/apt/sources.list.d/ubuntu.sources /etc/apt/sources.list.d/security.sources 2>/dev/null || true

# 安装基础构建工具
RUN dpkg --add-architecture i386 && \
    apt-get update && \
    apt-get install -y \
    cmake \
    build-essential \
    make \
    wget \
    curl \
    unzip \
    vim \
    net-tools \
    git \
    sudo \
    libncurses-dev \
    libc6:i386 \
    libstdc++6:i386 \
    zlib1g:i386 \
    dos2unix \
    && rm -rf /var/lib/apt/lists/*

# 创建工作目录
WORKDIR /app

# 将项目文件夹复制到工作目录
COPY ./8led/ /app/8led/
COPY ./qt/ /app/qt/
COPY ./sqlite/ /app/sqlite/
COPY ./env/ /app/env/
COPY ./start.sh /app/start.sh
COPY ./deploy_install.sh /app/deploy_install.sh

# 修复脚本文件的换行符问题
RUN find /app -type f -name "*.sh" -o -name "*.c" -o -name "*.h" | xargs dos2unix -k 2>/dev/null || true

# 给脚本添加可执行权限
RUN chmod +x /app/start.sh /app/deploy_install.sh

# 统一执行 deploy_install.sh 完成所有依赖部署
RUN bash /app/deploy_install.sh

RUN echo "============================================" && \
    echo "  构建环境准备完成" && \
    echo "  可用工具:" && \
    echo "    - arm-linux-gcc (ARM C 编译器)" && \
    echo "    - arm-linux-g++ (ARM C++ 编译器)" && \
    echo "  运行方式:" && \
    echo "    docker run --rm -v \$PWD/output:/app/output <image> bash start.sh" && \
    echo "============================================"

# 默认命令
CMD ["/bin/bash", "-c", "./start.sh && exec bash"]
