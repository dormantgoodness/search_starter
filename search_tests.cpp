#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "include/search.h"

using namespace std;
using namespace testing;



TEST(CleanToken, RemovesPunctuation) {
  EXPECT_EQ(cleanToken("hello!"), "hello");
  EXPECT_EQ(cleanToken(".drink"), "drink");
}

TEST(CleanToken, HandlesEmptyString) {
  EXPECT_EQ(cleanToken(""), "");
}

TEST(CleanToken, ConvertsToLowercase) {
  EXPECT_EQ(cleanToken("hello"), "hello");
  EXPECT_EQ(cleanToken("DRINK"), "drink");
}

TEST(CleanToken, HandlesPunctuationAtBothEnds) {
  EXPECT_EQ(cleanToken("!hello."), "hello");
  EXPECT_EQ(cleanToken(",drink."), "drink");
}

TEST(CleanToken, HandlesPunctuationInMiddle) {
  EXPECT_EQ(cleanToken("hel,lo"), "hel,lo");
  EXPECT_EQ(cleanToken("dri.nk"), "dri.nk");
}

TEST(CleanToken, HandlesPunctuationInMiddleAndStart) {
  EXPECT_EQ(cleanToken("!hel,lo"), "hel,lo");
  EXPECT_EQ(cleanToken(".dri,nk"), "dri,nk");
}

TEST(CleanToken, HandlesPunctuationInMiddleAndEnd) {
  EXPECT_EQ(cleanToken("hel,lo."), "hel,lo");
  EXPECT_EQ(cleanToken("dri.nk,"), "dri.nk");
}

TEST(CleanToken, IgnoresNonAlphabetic) {
  EXPECT_EQ(cleanToken("12345"), "");
  EXPECT_EQ(cleanToken("!!!"), "");
}

TEST(GatherTokens, SplitWords) {
  set<string> expected = {"hello", "world"};
  EXPECT_EQ(gatherTokens("Hello world"), expected);
}

TEST(GatherTokens, RemovesPunctuation) {
  set<string> expected = {"hello", "world"};
  EXPECT_EQ(gatherTokens("hello, world!"), expected);
}

TEST(GatherTokens, ConvertsToLowercase) {
  set<string> expected = {"hello", "world"};
  EXPECT_EQ(gatherTokens("Hello WORLD"), expected);
}

TEST(GatherTokens, HandlesBeginningSpaces) {
  set<string> expected = {"hello", "world"};
  EXPECT_EQ(gatherTokens("  Hello world"), expected);
}

TEST(GatherTokens, HandlesEndSpaces) {
  set<string> expected = {"hello", "world"};
  EXPECT_EQ(gatherTokens("Hello world  "), expected);
}

TEST(GatherTokens, SpacesBetweenTokens) {
  set<string> expected = {"hello", "world"};
  EXPECT_EQ(gatherTokens("Hello   world"), expected);
}

TEST(BuildIndex, TinyTxt) {
  string filename = "data/tiny.txt";
  map<string, set<string>> expectedIndex = {
      {"eggs", {"www.shoppinglist.com"}},
      {"milk", {"www.shoppinglist.com"}},
      {"fish", {"www.shoppinglist.com", "www.dr.seuss.net"}},
      {"bread", {"www.shoppinglist.com"}},
      {"cheese", {"www.shoppinglist.com"}},
      {"red", {"www.rainbow.org", "www.dr.seuss.net"}},
      {"gre-en", {"www.rainbow.org"}},
      {"orange", {"www.rainbow.org"}},
      {"yellow", {"www.rainbow.org"}},
      {"blue", {"www.rainbow.org", "www.dr.seuss.net"}},
      {"indigo", {"www.rainbow.org"}},
      {"violet", {"www.rainbow.org"}},
      {"one", {"www.dr.seuss.net"}},
      {"two", {"www.dr.seuss.net"}},
      {"not", {"www.bigbadwolf.com"}},
      {"trying", {"www.bigbadwolf.com"}},
      {"eat", {"www.bigbadwolf.com"}},
      {"you", {"www.bigbadwolf.com"}},
      {"i'm", {"www.bigbadwolf.com"}},
      {"to", {"www.bigbadwolf.com"}},
  };
  map<string, set<string>> studentIndex;
  int studentNumProcessed = buildIndex(filename, studentIndex);

  string indexTestFeedback =
      "buildIndex(\"" + filename + "\", ...) index incorrect\n";
  EXPECT_THAT(studentIndex, ContainerEq(expectedIndex)) << indexTestFeedback;

  string retTestFeedback =
      "buildIndex(\"" + filename + "\", ...) return value incorrect\n";
  EXPECT_THAT(studentNumProcessed, Eq(4)) << retTestFeedback;
}

TEST(BuildIndex, InvalidFilename) {
  string filename = "data/incorrect.txt";

  map<string, set<string>> studentIndex;
  int studentNumProcessed = buildIndex(filename, studentIndex);

  string indexFeedback =
      "buildIndex(\"" + filename + "\", ...) index incorrect\n";
  EXPECT_THAT(studentNumProcessed, 0) << "Incorrect File";

}

map<string, set<string>> INDEX = {
    {"hello", {"example.com", "uic.edu"}},
    {"there", {"example.com"}},
    {"according", {"uic.edu"}},
    {"to", {"uic.edu"}},
    {"all", {"example.com", "uic.edu", "random.org"}},
    {"known", {"uic.edu"}},
    {"laws", {"random.org"}},
    {"of", {"random.org"}},
    {"aviation", {"random.org"}},
    {"a", {"uic.edu", "random.org"}},
};

TEST(FindQueryMatches, NoFirstTerm) {
  set<string> expected;

  expected = {};
  EXPECT_THAT(findQueryMatches(INDEX, "nonexistent"), ContainerEq(expected));
  
}

TEST(FindQueryMatches, NoSecondTerm) {
  set<string> expected;

  expected = {};
  EXPECT_THAT(findQueryMatches(INDEX, "hello +nonexistent"), ContainerEq(expected));
  
}

TEST(FindQueryMatches, NoThirdTerm) {
  set<string> expected;

  expected = {"example.com", "uic.edu"};
  EXPECT_THAT(findQueryMatches(INDEX, "hello +all -nonexistent"), ContainerEq(expected));
  
}


TEST(FindQueryMatches, UnmodifiedTermNotInMap) {
  set<string> expected;

  expected = {"example.com", "uic.edu"};
  EXPECT_THAT(findQueryMatches(INDEX, "hello nonexistent"), ContainerEq(expected));
  
}



