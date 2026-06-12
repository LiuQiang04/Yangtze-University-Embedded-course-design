# ARM 嵌入式课程设计 - 交叉编译项目

ARM 开发板交叉编译项目，包含三个子程序：

| 子项目                | 说明                                  | 编译方式                    |
| --------------------- | ------------------------------------- | --------------------------- |
| **8段逆序流水灯**     | LED 流水灯效果，直接操作 GPIO 寄存器  | `arm-linux-gcc`             |
| **SQLite 数据库演示** | ARM 版 SQLite3 数据库操作演示         | `arm-linux-gcc`             |
| **Qt LED 控制程序**   | Qt Embedded 4.7 GUI 界面控制 8 个 LED | `cmake + find_package(Qt4)` |

---

## 目录

1. [项目结构](#项目结构)
2. [三个阶段概览](#三个阶段概览)
3. [方式 A：Docker 编译（推荐）](#方式-adocker-编译推荐)
4. [方式 B：Linux/虚拟机 编译](#方式-blinux虚拟机-编译)
5. [开发板部署](#开发板部署)

---

## 项目结构

```
.
├── 8led/                        # 子项目 1：8段逆序流水灯
│   ├── led7.c                   # 源代码
│   └── bsp.h                    # 头文件
├── sqlite/                      # 子项目 2：SQLite 数据库演示
│   ├── sqlite_demo.c
│   ├── sqlite3.c / sqlite3.h
│   └── main.c
├── qt/                          # 子项目 3：Qt LED 控制程序
│   └── 8ledtest/
│       ├── CMakeLists.txt
│       ├── main.cpp / myled.cpp
│       └── myled.ui
├── env/                         # 编译依赖（压缩包形式）
│   ├── arm-linux-gcc-4.5.1-...tgz    # ARM 交叉编译器
│   ├── QT4.7.0.tar.gz                # Qt Embedded SDK
│   ├── target-qte-4.7.0.tgz          # Qt ARM 运行时库
│   ├── drive/BQA8_leds.ko            # LED 驱动模块
│   └── toolchain-arm.cmake           # CMake 工具链文件
├── start.sh                    # ★ 唯一编译入口
├── deploy_install.sh           # 环境部署脚本（仅一次）
├── Dockerfile                  # Docker 镜像构建
└── README.md
```

> 只需记住 3 个脚本：`deploy_install.sh`（环境搭建）、`start.sh`（编译）、`qt_run_board.sh`（开发板运行 Qt）

---

## 三个阶段概览

```
┌─────────────────────────────────────────────────────┐
│ 阶段一：环境搭建（一次性的）                          │
│                                                     │
│ Docker 方式:  docker build -t <镜像名> .              │
│ VM/Linux 方式: bash deploy_install.sh               │
│                                                     │
│ → 部署 ARM 交叉编译器                                │
│ → 部署 Qt Embedded SDK                              │
└─────────────────────────────────────────────────────┘
                          ↓
┌─────────────────────────────────────────────────────┐
│ 阶段二：编译（每次改代码后）                          │
│                                                     │
│ Docker 方式:  docker run <镜像名>                    │
│ VM/Linux 方式: bash start.sh                        │
│                                                     │
│ → output/8led/led7                                  │
│ → output/sqlite/sqlite_demo                         │
│ → output/qt/8ledtest + BQA8_leds.ko + qt_run_board.sh
│ → output/deploy_board.sh + output.tar.gz            │
└─────────────────────────────────────────────────────┘
                          ↓
┌─────────────────────────────────────────────────────┐
│ 阶段三：开发板运行                                   │
│                                                     │
│ 1. 把 output/ 传到开发板                             │
│ 2. sh deploy_board.sh（首次，加载驱动）              │
│ 3. 运行各程序（见下方）                              │
└─────────────────────────────────────────────────────┘
```

---

## 方式 A：Docker 编译（推荐）

### 阶段一：构建镜像（仅一次）

```bash
docker build -t <镜像名> .
```

### 阶段二：编译

```bash
# 编译全部，自动打包
docker run -it --rm <镜像名>

# 编译后进入 bash 查看产物
docker run -it --name <容器名> <镜像名> bash
# 容器内: ls output/ 查看编译产物
```

### 改代码后

```bash
docker build -t <镜像名> .
docker run -it --rm <镜像名>
```

---

## 方式 B：Linux/虚拟机 编译

### 前置要求

- Linux 系统 + `cmake build-essential tar`
- `env/` 目录有 `arm-linux-gcc-*.tgz` 和 `QT4.7.0.tar.gz`

### 阶段一：部署依赖（仅一次）

```bash
sudo bash deploy_install.sh
```

### 阶段二：编译

```bash
bash start.sh
```

产物在 `output/` 目录，自动打包为 `output.tar.gz`。

---

## 开发板部署

### 1. 获取产物

```bash
# 从 Docker 容器复制
docker cp <容器名>:/app/output.tar.gz .

# 或挂载目录
docker run -it --rm -v "<宿主机输出路径>:/app/output" <镜像名>
```

### 2. 传到开发板

编译产物是 `output.tar.gz`，需要传到 ARM 开发板上。根据宿主机系统选择合适方式。

#### 宿主机为 Windows

使用 Python 内置 HTTP 服务器 + 开发板 wget 下载：

```bash
# 在 Windows 上（产物所在目录）
cd <output.tar.gz所在目录>
python -m http.server 8000

# 在开发板上
wget http://<Windows的IP>:8000/output.tar.gz
tar -xzf output.tar.gz
cd output
```

> **注意**：确保 Windows 防火墙允许 8000 端口，且开发板与 Windows 在同一局域网。

#### 宿主机为 Linux

**方式一：Docker + 开发板直连**

```bash
# 在宿主机上构建并运行容器后，直接 scp 传到开发板
# 前提：开发板已配置 SSH 且宿主机能 ping 通开发板
docker cp <容器名>:/app/output.tar.gz .
scp output.tar.gz root@<开发板IP>:/root/
```

**方式二：Docker 内直传（网络打通时）**

在 `docker run` 时让容器与宿主机共享网络：

```bash
docker run -it --rm --network=host <镜像名> bash
# 容器内通过 scp/tftp 传到开发板
scp /app/output.tar.gz root@<开发板IP>:/root/
```

**方式三：TFTP 传输**

如果开发板支持 TFTP，在宿主机上启动 TFTP 服务，开发板通过 tftp 命令下载：

```bash
# 需提前配置好 tftp-hpa 等服务端
```

#### 通用方式（U 盘）

```bash
# 将 output.tar.gz 复制到 U 盘
# 插入开发板，挂载后解压
mount /dev/sda1 /mnt
cp /mnt/output.tar.gz /root/
tar -xzf output.tar.gz
```

> **SSH 说明**：
> - 大多 ARM 开发板的 root 账户默认无密码，直接 `ssh root@<开发板IP>` 即可登录。
> - **如果提示密码或连接被拒绝**，可能是 Linux 密码策略禁止空密码 SSH 登录。解决方式：
>   1. 通过串口（如使用 Windows 超级终端）登录开发板
>   2. 执行 `passwd root` 设置一个 root 密码
>   3. 或修改 `/etc/ssh/sshd_config`，设置 `PermitEmptyPasswords yes` 并重启 sshd
> - 查阅开发板手册获取默认串口登录参数（通常为 115200 8N1）。

> **Windows 宿主机的连接工具**：
> Windows 自带的 CMD/PowerShell 无法直接处理 SSH、Telnet 或串口等协议（尤其老旧串口协议），建议安装以下现代终端软件来连接开发板：
> - **PuTTY**（轻量免费，支持 SSH / Telnet / 串口）— https://www.putty.org
> - **MobaXterm**（功能更全，含 SFTP 文件传输）— https://mobaxterm.mobatek.net
> - **Windows Terminal**（微软官方，搭配 OpenSSH 客户端使用）
>
> 使用串口连接时，参数通常为：波特率 115200、数据位 8、停止位 1、无校验、无流控。

### 3. 首次部署（加载驱动）

```bash
cd <开发板上output的路径>
sh deploy_board.sh
```

### 4. 运行各程序

```bash
# LED 流水灯
cd 8led && ./led7

# SQLite 演示
cd sqlite && ./sqlite_demo

# Qt LED 控制（自动加载驱动 + Qt 环境）
cd qt && sh qt_run_board.sh
```
