#!/bin/bash

# Script to install Crow framework globally so that #include <crow/crow.h> works without CMake

echo "Installing Crow framework globally..."

# Copy the Crow headers to system-wide include directory
sudo cp -r /workspaces/docker_lin/Crow/include/crow /usr/local/include/

echo "Crow framework installed successfully!"
echo "Now you can use '#include <crow/crow.h>' in any C++ project without additional CMake configuration."