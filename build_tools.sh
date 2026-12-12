#!/bin/sh

# Compatibility entry point for older checkouts and build instructions.
exec make -f make_tools.mk tools CXX="${1:-g++}"
