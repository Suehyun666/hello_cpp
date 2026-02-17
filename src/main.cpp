#include <string>
#include <memory>
#include <grpcpp/grpcpp.h>
#include <grpcpp/server_builder.h>
#include <agrpc/asio_grpc.hpp>
#include <boost/asio/signal_set.hpp>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <spdlog/spdlog.h>
#include "service/CommandService.h"

int main(int argc, char** argv) {
    spdlog::set_level(spdlog::level::info);

    const std::string server_address("0.0.0.0:8080");

    grpc::ServerBuilder builder;
    agrpc::GrpcContext grpc_context(builder.AddCompletionQueue());
    
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    
    command::CommandGrpc::AsyncService service;
    builder.RegisterService(&service);

    std::unique_ptr<grpc::Server> server(builder.BuildAndStart());
    spdlog::info("Server listening on {}", server_address);

    // Register the service handler
    CommandService::register_service(grpc_context, service);

    // Handle signals
    boost::asio::signal_set signals(grpc_context.get_executor(), SIGINT, SIGTERM);
    signals.async_wait([&](const boost::system::error_code&, int) {
        spdlog::info("Shutting down...");
        server->Shutdown();
    });

    // Run the grpc_context
    grpc_context.run();

    return 0;
}
