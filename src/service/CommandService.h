#pragma once

#include <grpcpp/grpcpp.h>
#include "../../proto/command.pb.h"
#include "../../proto/command.grpc.pb.h"

// CommandGrpc 서비스 구현 클래스
// command::CommandGrpc::Service를 상속받아 gRPC 서비스를 구현합니다.
class CommandService final : public command::CommandGrpc::Service {
public:
    // gRPC 메서드 구현
    // - context: 클라이언트 메타데이터, 타임아웃 등의 정보
    // - request: 클라이언트가 보낸 요청 데이터
    // - reply: 클라이언트에게 보낼 응답 데이터
    grpc::Status Command(grpc::ServerContext* context,
                         const command::CommandRequest* request,
                         command::CommandReply* reply) override;

private:
    // 비즈니스 로직 처리 메서드
    // 확장 시 이 메서드를 수정하거나 별도 클래스로 분리 가능
    bool ProcessCommand(const std::string& correlation_id);
};
