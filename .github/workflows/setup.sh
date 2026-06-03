#!/bin/bash
set -ex

SCRIPT_DIR=$(dirname "$(realpath $0)")
PROJ_DIR=${SCRIPT_DIR}/../..

### ================== System Setups ======================
## Install System Dependencies
apt -y update
apt -y upgrade
apt -y install coreutils wget vim git
apt -y install gcc-11 g++-11 make cmake 
apt -y install clang-format 
apt -y install libboost-dev libboost-program-options-dev
apt -y install python3.11 python3-pip
apt -y install libprotobuf-dev protobuf-compiler
apt -y install openmpi-bin openmpi-doc libopenmpi-dev

uv pip install --upgrade pip

## Install Python protobuf package
uv pip install protobuf==5.29.0

### ============= Install Chakra ==================
cd ${PROJ_DIR}/extern/graph_frontend/chakra
uv pip install .

# Temporary workaround to resolve protobuf mismatch. Refer to the PR for more details.
uv pip install --upgrade protobuf

### ======================================================