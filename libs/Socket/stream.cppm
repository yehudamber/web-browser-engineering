export module Socket:Stream;

import std;

namespace Socket
{

export template <typename S>
concept Stream = requires(S& s, const std::span<const std::byte>& constSpan,
                          const std::span<std::byte>& mutableSpan) {
    { s.send(constSpan) };
    { s.receive(mutableSpan) } -> std::convertible_to<std::span<const std::byte>>;
};

template <Stream S> class Buffer
{
    class Iterator
    {
    public:
        using value_type = std::byte;
        using difference_type = std::ptrdiff_t;
        using iterator_concept = std::input_iterator_tag;

        Iterator(const Iterator&) = delete;
        void operator=(const Iterator&) = delete;

        Iterator(Iterator&& other) : m_parent(other.m_parent) { }
        Iterator& operator=(Iterator&& other) { m_parent = other.m_parent; }

        value_type operator*() const { return m_parent->current(); }

        Iterator& operator++()
        {
            m_parent->advance();
            return *this;
        }

        void operator++(int) { ++*this; }

        bool operator==(std::default_sentinel_t) const { return m_parent->end(); }

    private:
        explicit Iterator(Buffer& parent) : m_parent(std::addressof(parent)) { }

        Buffer* m_parent;

        friend Buffer;
    };

public:
    explicit Buffer(S& stream) : m_stream(std::addressof(stream)) { advance(); }

    bool end() const { return !m_stream; }

    std::byte current() const { return m_data.front(); }

    void advance()
    {
        if (m_data.size() > 1)
        {
            m_data = m_data.subspan(1);
        }
        else
        {
            m_data = m_stream->receive(m_buffer);
            if (m_data.empty())
            {
                m_stream = nullptr;
            }
        }
    }

    auto view() { return std::ranges::subrange(Iterator(*this), std::default_sentinel); }

private:
    static constexpr auto SIZE = 128uz;

    std::array<std::byte, SIZE> m_buffer;
    std::span<const std::byte> m_data;
    S* m_stream;
};

export template <Stream S> auto receive(S& stream) { return Buffer(stream); }

}
