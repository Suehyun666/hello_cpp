#include "CommandService.h"

#include <boost/asio/detached.hpp>

void CommandService::register_service(agrpc::GrpcContext& grpc_context, command::CommandGrpc::AsyncService& service) {
    agrpc::register_awaitable_rpc_handler<RPC>(
        grpc_context.get_executor(), service,
        [&](RPC& rpc, command::CommandRequest& request) -> boost::asio::awaitable<void> {
            co_await handle_command(rpc, request);
        },
        boost::asio::detached
    );
}

boost::asio::awaitable<void> CommandService::handle_command(RPC& rpc, command::CommandRequest& request) {
    const std::string& id = request.correlation_id();
    // spdlog::debug("Received command with correlation_id: {}", id);

    bool result = process_command(id);

    command::CommandReply reply;
    reply.set_correlation_id(id);
    reply.set_success(result);

    co_await rpc.finish(reply, grpc::Status::OK);
}

bool CommandService::process_command(const std::string& id) {
    // Determine success based on id or just return true as before
    return true;
}
