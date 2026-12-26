
#include <gtest/gtest.h>
#include "bencode/bencode.hpp"

// String encoding
TEST(BencodeEncoder, EncodesString) {

    bencodeItem item{std::string("hello")};

    EXPECT_EQ(encode(item), "5:hello");
}

// Empty string
TEST(BencodeEncoder, EncodesEmptyString) {

    bencodeItem item{std::string("")};

    EXPECT_EQ(encode(item), "0:");
}

// Binary string
TEST(BencodeEncoder, EncodesBinaryString) {

    bencodeItem item{
        std::string("a\0b", 3)
    };

    std::string expected("3:a\0b", 5);

    EXPECT_EQ(encode(item), expected);
}

// Positive integer
TEST(BencodeEncoder, EncodesPositiveInteger) {

    bencodeItem item{std::int64_t{42}};

    EXPECT_EQ(encode(item), "i42e");
}

// Negative integer
TEST(BencodeEncoder, EncodesNegativeInteger) {

    bencodeItem item{std::int64_t{-42}};

    EXPECT_EQ(encode(item), "i-42e");
}

// Empty list
TEST(BencodeEncoder, EncodesEmptyList) {

    bencodeItem item{bencodeList{}};

    EXPECT_EQ(encode(item), "le");
}

// Empty dictionary
TEST(BencodeEncoder, EncodesEmptyDictionary) {

    bencodeItem item{bencodeDict{}};

    EXPECT_EQ(encode(item), "de");
}

// Nested list
TEST(BencodeEncoder, EncodesNestedList) {

    bencodeItem item{
        bencodeList{
            bencodeItem{std::string("hello")},
            bencodeItem{
                bencodeList{
                    bencodeItem{std::string("torrent")}
                }
            }
        }
    };

    EXPECT_EQ(
        encode(item),
        "l5:hellol7:torrentee"
    );
}

// Dictionary key ordering
TEST(BencodeEncoder, SortsDictionaryKeys) {

    bencodeItem item{
        bencodeDict{
            {"b", bencodeItem{std::int64_t{2}}},
            {"a", bencodeItem{std::int64_t{1}}}
        }
    };

    EXPECT_EQ(encode(item), "d1:ai1e1:bi2ee");
}

TEST(bencodeParser, DecodeStrings){
    EXPECT_EQ(decode("0:"), bencodeItem{std::string("")});
    EXPECT_EQ(decode("3:cat"), bencodeItem{std::string("cat")});
    EXPECT_THROW(decode("03:cat"), std::runtime_error);
    EXPECT_THROW(decode("00:"), std::runtime_error);
    EXPECT_THROW(decode("5:hey"), std::runtime_error);
}
