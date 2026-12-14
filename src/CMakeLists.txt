cmake_minimum_required(VERSION 4.2)
project(src)

set(CMAKE_CXX_STANDARD 14)

add_executable(src
        main.cpp
        byte_packer.cpp
        byte_packer.h
        binary_writer.cpp
        binary_writer.h
        file_format.cpp
        file_format.h
        metadata_reader.cpp
        metadata_reader.h)
