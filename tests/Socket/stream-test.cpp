import std;
import boost.ut;
import Socket;

// Mock stream implementations for testing
class MockStream
{
public:
    explicit MockStream(std::vector<std::byte> data) : m_data(std::move(data)), m_pos(0) { }

    void send(std::span<const std::byte> data)
    {
        m_sentData.insert(m_sentData.end(), data.begin(), data.end());
    }

    std::span<const std::byte> receive(std::span<std::byte> buffer)
    {
        if (m_pos >= m_data.size())
        {
            return std::span<const std::byte>{};
        }

        auto remaining = m_data.size() - m_pos;
        auto toCopy = std::min(remaining, buffer.size());
        std::copy_n(m_data.data() + m_pos, toCopy, buffer.data());
        m_pos += toCopy;

        return std::span<const std::byte>(buffer.data(), toCopy);
    }

    const std::vector<std::byte>& getSentData() const { return m_sentData; }

private:
    std::vector<std::byte> m_data;
    std::vector<std::byte> m_sentData;
    std::size_t m_pos;
};

class EmptyStream
{
public:
    void send(std::span<const std::byte> data)
    {
        // Do nothing
    }

    std::span<const std::byte> receive(std::span<std::byte> buffer)
    {
        return std::span<const std::byte>{};
    }
};

int main()
{
    using namespace boost::ut;

    "Stream concept validation"_test = []
    {
        static_assert(Socket::Stream<MockStream>);
        static_assert(Socket::Stream<EmptyStream>);
    };

    "Buffer basic functionality"_test = []
    {
        std::vector<std::byte> data = { std::byte{ 1 }, std::byte{ 2 }, std::byte{ 3 } };
        MockStream stream(data);
        auto buffer = Socket::receive(stream);

        expect(!buffer.end());
        expect(buffer.current() == std::byte{ 1 });
    };

    "Buffer advancement"_test = []
    {
        std::vector<std::byte> data = { std::byte{ 1 }, std::byte{ 2 }, std::byte{ 3 } };
        MockStream stream(data);
        auto buffer = Socket::receive(stream);

        expect(buffer.current() == std::byte{ 1 });
        buffer.advance();
        expect(buffer.current() == std::byte{ 2 });
        buffer.advance();
        expect(buffer.current() == std::byte{ 3 });
        buffer.advance();
        expect(buffer.end());
    };

    "Buffer with empty stream"_test = []
    {
        EmptyStream stream;
        auto buffer = Socket::receive(stream);

        expect(buffer.end());
    };

    "Buffer iterator move semantics"_test = []
    {
        std::vector<std::byte> data = { std::byte{ 1 }, std::byte{ 2 } };
        MockStream stream(data);
        auto buffer_range = Socket::receive(stream);

        auto it = buffer_range.view().begin();
        auto it2 = std::move(it);

        expect(*it2 == std::byte{ 1 });
    };

    "Buffer range iteration"_test = []
    {
        std::vector<std::byte> data = { std::byte{ 10 }, std::byte{ 20 }, std::byte{ 30 } };
        MockStream stream(data);
        auto buffer_range = Socket::receive(stream);

        std::vector<std::byte> received;
        for (auto byte : buffer_range.view())
        {
            received.push_back(byte);
        }

        expect(received.size() == 3);
        expect(received[0] == std::byte{ 10 });
        expect(received[1] == std::byte{ 20 });
        expect(received[2] == std::byte{ 30 });
    };

    "Buffer iterator sentinel comparison"_test = []
    {
        std::vector<std::byte> data = { std::byte{ 1 } };
        MockStream stream(data);
        auto buffer_range = Socket::receive(stream);

        auto it = buffer_range.view().begin();
        auto sentinel = std::default_sentinel;

        expect(it != sentinel);
        ++it;
        expect(it == sentinel);
    };

    "Receive function factory"_test = []
    {
        std::vector<std::byte> data = { std::byte{ 5 }, std::byte{ 6 } };
        MockStream stream(data);

        auto buffer = Socket::receive(stream);

        expect(!buffer.end());
        expect(buffer.current() == std::byte{ 5 });
    };

    "Large data handling"_test = []
    {
        // Test with data larger than buffer SIZE (128)
        std::vector<std::byte> data(200);
        for (std::size_t i = 0; i < data.size(); ++i)
        {
            data[i] = std::byte(i % 256);
        }

        MockStream stream(data);
        auto buffer_range = Socket::receive(stream);

        std::vector<std::byte> received;
        for (auto byte : buffer_range.view())
        {
            received.push_back(byte);
        }

        expect(received.size() == data.size());
        expect(received[0] == std::byte{ 0 });
        expect(received[199] == std::byte{ 199 });
    };
}
