export module Socket:SslWrapper;

import std;
import :Stream;
import :TcpClient;

namespace Socket
{

export template <Stream S> class SslWrapper;

template <Stream S> SslWrapper(S&) -> SslWrapper<S>;

template <> class SslWrapper<TcpClient>
{
public:
    explicit SslWrapper(TcpClient&);

    void send(std::span<const std::byte>);

    std::span<const std::byte> receive(std::span<std::byte> buffer);
};

}