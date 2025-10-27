#!/bin/bash

# 1. 设置环境变量
source ~/opt/petalinux/2020.2/environment-setup-cortexa9t2hf-neon-xilinx-linux-gnueabi

file=collect-hal-demo

# 2. 交叉编译代码
make clean
make

set -x

# 3. 把可执行程序复制到开发板上
scp ${file} root@192.168.1.57:/home/root

set +x