# C++ gRPC Server

## CLion CMake option
```
-DCMAKE_TOOLCHAIN_FILE=/home/stanislav/vcpkg/scripts/buildsystems/vcpkg.cmake
```

## Generate proto files
```bash
cd proto

$HOME/vcpkg/installed/x64-linux/tools/protobuf/protoc -I. \
    --cpp_out=. \
    --grpc_out=. \
    --plugin=protoc-gen-grpc=$HOME/vcpkg/installed/x64-linux/tools/grpc/grpc_cpp_plugin \
    command.proto
```

## Run
Server listens on `0.0.0.0:8080`
