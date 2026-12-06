#include <gtest/gtest.h>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <cstring>
#include <memory>
#include <string>

#include "FileParser.hpp"

class TestFileParser : public ::testing::Test
{
protected:
  void SetUp() override
  {
    const auto* testInfo = ::testing::UnitTest::GetInstance()->current_test_info();
    const auto uniqueId = std::chrono::steady_clock::now().time_since_epoch().count();
    _fileName = ::testing::TempDir() + testInfo->test_suite_name() + "_" +
                testInfo->name() + "_" + std::to_string(uniqueId) + ".txt";
    _fileContent = "Hello World!";

    ASSERT_TRUE(createFile(_fileName)) << "Failed to create test input file: " << _fileName;
    _parser = std::make_unique<input::FileParser>(_fileName.c_str());
  }

  void TearDown() override
  {
    _parser.reset();
    if (_fileCreated)
    {
      EXPECT_EQ(std::remove(_fileName.c_str()), 0)
        << "Failed to remove test input file: " << _fileName;
    }
  }

  std::unique_ptr<input::FileParser> _parser;
  std::string                        _fileName;
  std::string                        _fileContent;
  bool                               _fileCreated = false;

private:
  bool createFile(const std::string&);
};

bool TestFileParser::createFile(const std::string& name)
{
  std::ofstream file(name.c_str());
  if (!file)
  {
    return false;
  }

  _fileCreated = true;
  file << _fileContent << std::endl;
  return static_cast<bool>(file);
}

TEST_F(TestFileParser, CheckFileSize)
{
  EXPECT_EQ(_parser->getFileSize(), sizeof('\0') + _fileContent.length());
}

TEST_F(TestFileParser, CheckFileContent)
{
  auto file = _parser->getFile();
  EXPECT_TRUE(0 == std::memcmp(&file[0], _fileContent.c_str(), _fileContent.length()));
}

