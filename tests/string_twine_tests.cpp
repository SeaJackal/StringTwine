#include <gtest/gtest.h>
#include <string_view>

import std;
import StringTwine;

namespace sea_jackal
{
namespace
{

TEST(StringTwineTest, SimpleTest)
{
    auto result =
        static_cast<std::string>(StringTwine("Hello") + " " + "world" + "!");
    EXPECT_EQ(result, "Hello world!");
}

TEST(StringTwineTest, FromTwines)
{
    StringTwine first{"hello"};
    StringTwine second{" "};
    StringTwine third{"world,"};
    auto result =
        static_cast<std::string>(first + second + third + second + first);
    EXPECT_EQ(result, "hello world, hello");
}

TEST(StringTwineTest, MixedTest)
{
    StringTwine first{"hello"};
    std::string_view second{" "};
    std::string third{"world,"};
    auto result =
        static_cast<std::string>(first + second + third + second + first);
    EXPECT_EQ(result, "hello world, hello");
}

TEST(StringTwineTest, EmptyTest)
{
    StringTwine empty{""};
    StringTwine pure_empty{std::string_view{}};
    auto result = static_cast<std::string>(StringTwine("") + "Hello" +
                                           pure_empty + " world!" + empty);
    EXPECT_EQ(result, "Hello world!");
}

TEST(StringTwineTest, DoubleTest)
{
    StringTwine first{"hello"};
    auto result = static_cast<std::string>(first + first);
    EXPECT_EQ(result, "hellohello");
}

TEST(StringTwineTest, DangleTest)
{
    #ifdef DANGLE
        auto result = StringTwine("Hello ") + "world!";
        EXPECT_EQ(static_cast<std::string>(result), "Hello world!");
    #endif
}
} // namespace
} // namespace sea_jackal