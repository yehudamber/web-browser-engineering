export module Socket:TcpClient;

import std;

namespace Socket
{

export class TcpClient
{
public:
    explicit TcpClient(std::string_view host, int port);

    void send(std::span<const std::byte>);

    std::span<const std::byte> receive(std::span<std::byte> buffer);
};

}