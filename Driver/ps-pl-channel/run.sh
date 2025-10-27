#!/bin/bash

source  ~/opt/petalinux/2020.2/environment-setup-cortexa9t2hf-neon-xilinx-linux-gnueabi

file=$(basename "$(pwd)")".ko"

make clean
make

set -x

scp ${file} root@192.168.1.57:/home/root/

set +x