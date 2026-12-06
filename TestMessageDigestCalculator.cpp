#include <gtest/gtest.h>
#include <array>
#include <cstring>
#include "MessageDigestCalculator.hpp"

TEST(TestMessageDigestCalculator, CheckMsgDigestWithFixedInput)
{
  // inputMsgDigest generated from 'Hello World' string via SHA-1 online tool
  const char input[] = {'H','e','l','l','o',' ','W','o','r','l','d'};
  const std::array<uint32_t, 5> inputMsgDigest = {0xa4d55a8, 0xd778e502, 0x2fab7019, 0x77c5d840, 0xbbc486d0};

  std::vector<char> inputV(input, input + (sizeof(input) / sizeof(input[0])));
  sha1::MessageDigestCalculator _sha1(inputV);

  const auto messageDigest = _sha1.getMsgDigest();
  EXPECT_TRUE(messageDigest == inputMsgDigest);
}

TEST(TestMessageDigestCalculator, CheckMsgDigestWithMultipleBlocks)
{
  const std::array<uint32_t, 5> expectedMsgDigest = {
    0x7f900025, 0x7a4918d7, 0x072655ea, 0x468540cd, 0xcbd42e0c
  };
  std::vector<char> input(100, 'a');
  sha1::MessageDigestCalculator calculator(input);

  EXPECT_TRUE(calculator.getMsgDigest() == expectedMsgDigest);
}

TEST(TestMessageDigestCalculator, CheckPaddingBoundariesAndPreservesInput)
{
  struct TestCase
  {
    std::size_t inputSize;
    std::array<uint32_t, 5> expectedDigest;
  };
  const std::array<TestCase, 6> testCases = {{
    {0,  {{0xda39a3ee, 0x5e6b4b0d, 0x3255bfef, 0x95601890, 0xafd80709}}},
    {55, {{0xc1c8bbdc, 0x22796e28, 0xc0e15163, 0xd20899b6, 0x5621d65a}}},
    {56, {{0xc2db330f, 0x6083854c, 0x99d4b5bf, 0xb6e8f29f, 0x201be699}}},
    {63, {{0x03f09f5b, 0x158a7a8c, 0xdad920bd, 0xdc29b81c, 0x18a551f5}}},
    {64, {{0x0098ba82, 0x4b5c1642, 0x7bd7a112, 0x2a5a442a, 0x25ec644d}}},
    {65, {{0x11655326, 0xc708d703, 0x19be2610, 0xe8a57d9a, 0x5b959d3b}}}
  }};

  for (const auto& testCase : testCases)
  {
    SCOPED_TRACE(testCase.inputSize);
    std::vector<char> input(testCase.inputSize, 'a');
    const auto originalInput = input;

    sha1::MessageDigestCalculator calculator(input);

    EXPECT_TRUE(calculator.getMsgDigest() == testCase.expectedDigest);
    EXPECT_TRUE(input == originalInput);
  }
}
