cmake_minimum_required(VERSION 3.10)
project(hello_server)

set(CMAKE_CXX_STANDARD 20)

find_package(gRPC CONFIG REQUIRED)
find_package(Protobuf CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(asio-grpc CONFIG REQUIRED)

add_definitions(-DAGRPC_ASIO_HAS_CO_AWAIT)

add_executable(hello_server
        src/main.cpp
        src/service/CommandService.cpp
        proto/command.pb.cc
        proto/command.grpc.pb.cc
)

target_link_libraries(hello_server PRIVATE
        gRPC::grpc++
        gRPC::grpc++_reflection
        protobuf::libprotobuf
        spdlog::spdlog
        asio-grpc::asio-grpc
)
