# Centralized makefile for building the application and learning some of the C++ build rules
# Compilation tags
CXX := g++ #compiler we are using to build our application
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -g #compiler flags
CPPFLAGS := -I. #tells the compiler to look for the root of the directory (this alleviates relative paths for our files!)
BUILD_DIR := build #just the classic build dir
#TARGET := 


