#pragma once

#include <agrpc/asio_grpc.hpp>
#include <boost/asio/awaitable.hpp>
#include "../../proto/command.grpc.pb.h"

// CommandService: Handles asynchronous gRPC requests for Command service
class CommandService {
public:
    using RPC = agrpc::ServerRPC<&command::CommandGrpc::AsyncService::RequestCommand>;

    // Registers the request handler for 'Command' RPC
    static void register_service(agrpc::GrpcContext& grpc_context, command::CommandGrpc::AsyncService& service);

private:
    // Implementation of the command logic
    static boost::asio::awaitable<void> handle_command(RPC& rpc, command::CommandRequest& request);

    // Business logic
    static bool process_command(const std::string& correlation_id);
};
