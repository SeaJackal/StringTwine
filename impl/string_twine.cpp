module;
#include <cassert>

module StringTwine;

namespace sea_jackal
{
StringTwine::StringTwine(std::string_view str) noexcept
    : children_length_(str.length()), children_{.string = str.data()}
{
}

StringTwine::StringTwine(const char *str) noexcept
    : StringTwine((assert(str != nullptr), std::string_view(str)))
{
}

StringTwine::StringTwine(const std::string &str) noexcept
    : StringTwine(std::string_view(str))
{
}

StringTwine::StringTwine(const StringTwine &left,
                         const StringTwine &right) noexcept
    : children_length_(left.children_length_ + right.children_length_),
      left_(&left),
      children_{.right = &right}
{
}

StringTwine::operator std::string() const &&
{
    std::string result;
    result.reserve(children_length_);

    std::stack<const StringTwine *, std::vector<const StringTwine *>> nodes{};
    nodes.push(this);

    while (!nodes.empty())
    {
        const StringTwine *current = nodes.top();
        nodes.pop();
        if (current->left_ != nullptr)
        {
            nodes.push(current->children_.right);
            nodes.push(current->left_);
        }
        else
        {
            result += std::string_view(current->children_.string,
                                       current->children_length_);
        }
    }
    return result;
}

StringTwine operator+(const StringTwine &first,
                      const StringTwine &second) noexcept
{
    return {first, second};
}
} // namespace sea_jackal