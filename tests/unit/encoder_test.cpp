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

TEST(DecodeTorrentTest, InfoBytesSurviveAfterInputDestruction) {
    decodedTorrentData result;

    {
        std::string input = "d4:infod4:name4:testee";

        result = decodeTorrent(input);
    }

    // Original input has now been destroyed.

    EXPECT_EQ(result.infoBytes, "d4:name4:teste");

    // Also verify that the decoded root is still accessible.
    ASSERT_TRUE(std::holds_alternative<bencodeDict>(result.root.value));

    const auto& root = std::get<bencodeDict>(result.root.value);

    EXPECT_TRUE(root.contains("info"));
}

TEST(DecodeTorrentTest, RejectsMissingInfoDictionary) {
    std::string input = "d4:name4:test e";

    EXPECT_THROW(decodeTorrent(input), std::runtime_error);
}

TEST(DecodeTorrentTest, RejectsNonDictionaryInfo) {
    std::string input = "d4:info4:test e";

    EXPECT_THROW(decodeTorrent(input), std::runtime_error);
}

TEST(DecodeTorrentTest, RejectsNonDictionaryRoot) {
    std::string input = "4:test";

    EXPECT_THROW(decodeTorrent(input), std::runtime_error);
}

TEST(DecodeTorrentTest, RejectsTrailingData) {
    std::string input = "d4:infod4:name4:testee extra";

    EXPECT_THROW(decodeTorrent(input), std::runtime_error);
}
