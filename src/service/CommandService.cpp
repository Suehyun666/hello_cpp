#include "CommandService.h"
// #include <spdlog/spdlog.h>

grpc::Status CommandService::Command(grpc::ServerContext* context,
                                     const command::CommandRequest* request,
                                     command::CommandReply* reply) {
    // 1. 요청에서 correlation_id 추출
    const std::string& id = request->correlation_id();

    // 2. 로그 출력 (선택사항)
    // spdlog::debug("Received command with correlation_id: {}", id);

    // 3. 비즈니스 로직 처리
    //    여기에 실제 명령 처리 로직을 추가할 수 있습니다.
    //    예: 데이터베이스 조회, 외부 API 호출 등
    bool result = ProcessCommand(id);

    // 4. 응답 설정
    reply->set_correlation_id(id);
    reply->set_success(result);

    // 5. 성공 상태 반환
    return grpc::Status::OK;
}

// 비즈니스 로직을 처리하는 private 메서드
// 확장 시 이 부분을 수정하거나 다른 클래스로 분리할 수 있습니다.
bool CommandService::ProcessCommand(const std::string& id) {
    // TODO: 실제 비즈니스 로직 구현
    // 현재는 항상 true 반환
    return true;
}
