# MemOpt – Adaptive Linux Memory Optimization Daemon

## Build

mkdir build
cd build
cmake ..
make

## Install

sudo cp memopt /usr/local/bin/
sudo cp memopt.service /etc/systemd/system/
sudo systemctl enable memopt
sudo systemctl start memopt

## CLI

sudo shiv-memopt --status