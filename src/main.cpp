#include <string>
#include <grpcpp/grpcpp.h>
#include <grpcpp/ext/proto_server_reflection_plugin.h>
#include <grpcpp/server_builder.h>
#include <spdlog/spdlog.h>
#include "service/CommandService.h"

// gRPC 서버 구조 설명
//
// [전체 흐름]
// 1. 클라이언트가 gRPC 요청을 보냄
// 2. grpc::Server가 요청을 수신
// 3. 등록된 Service의 메서드를 호출
// 4. Service가 응답을 생성하여 반환
// 5. 클라이언트가 응답을 수신
//
// [파일 구조]
// src/
// ├── main.cpp                    <- 서버 시작점 (현재 파일)
// └── service/
//     ├── CommandService.h        <- 서비스 인터페이스 정의
//     └── CommandService.cpp      <- 서비스 로직 구현

int main(int argc, char** argv) {
    // 로그 레벨 설정 (debug, info, warn, error)
    spdlog::set_level(spdlog::level::info);

    // 서버 주소 설정
    std::string server_address("0.0.0.0:8080");
    grpc::EnableDefaultHealthCheckService(true);
    grpc::reflection::InitProtoReflectionServerBuilderPlugin();

    // 서비스 인스턴스 생성
    CommandService command_service;

    // 서버 빌더 설정
    grpc::ServerBuilder builder;

    // 1. 수신 포트 추가 (InsecureServerCredentials = TLS 없음)
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.AddChannelArgument(GRPC_ARG_MAX_CONCURRENT_STREAMS, -1);
    builder.AddChannelArgument(GRPC_ARG_KEEPALIVE_TIME_MS, 10000);
    builder.AddChannelArgument(GRPC_ARG_HTTP2_MAX_PINGS_WITHOUT_DATA, 0);

    // 2. 서비스 등록 (여러 서비스 등록 가능)
    builder.RegisterService(&command_service);
    // builder.RegisterService(&another_service);  // 다른 서비스 추가 예시

    // 3. 서버 빌드 및 시작
    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    spdlog::info("Server listening on {}", server_address);

    // 4. 서버 종료까지 대기 (Ctrl+C로 종료)
    server->Wait();

    return 0;
}
