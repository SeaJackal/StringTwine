export module StringTwine;

export import std;

export namespace sea_jackal
{
class StringTwine
{
public:
    StringTwine(std::string_view str);
    StringTwine(const char *str);
    StringTwine(const std::string &str);
    StringTwine(const StringTwine &left, const StringTwine &right);

    StringTwine(const StringTwine &other) = default;
    StringTwine &operator=(const StringTwine &other) = delete;
    StringTwine &operator=(StringTwine &&other) = delete;

    explicit operator std::string() const &&;
    explicit operator std::string() const & = delete;

private:
    std::size_t children_length_ = 0;
    const StringTwine *left_ = nullptr;
    union
    {
        const StringTwine *right;
        const char *string;
    } children_;
};

StringTwine operator+(const StringTwine &first, const StringTwine &second);
}; // namespace sea_jackal