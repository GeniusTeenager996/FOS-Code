#!/bin/bash

source ~/opt/petalinux/2020.2/environment-setup-cortexa9t2hf-neon-xilinx-linux-gnueabi

make clean
make

scp client root@192.168.1.56:/home/root