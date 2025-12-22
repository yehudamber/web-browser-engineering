export module Display;

import std;

export void display(const std::string_view& content)
{
    auto inTag = false;
    for (auto c : content)
    {
        if (c == '<')
        {
            inTag = true;
        }
        else if (c == '>')
        {
            inTag = false;
        }
        else if (!inTag)
        {
            std::putchar(c);
        }
    }
}