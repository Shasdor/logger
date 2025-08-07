#include "logger/Logger.h"
#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>
#include <string>

using namespace logger;

class LoggerTests : public ::testing::Test {
protected:
  void TearDown() override { std::remove(testLogFile.c_str()); }
  std::string getLogFileContent() {
    std::ifstream in(testLogFile);
    std::ostringstream contents;
    contents << in.rdbuf();
    return contents.str();
  }

  const std::string testLogFile = "test_logFile.txt";
};

TEST_F(LoggerTests, LogMessageTest) {
  Logger logger(testLogFile, LogLevel::DEBUG);
  logger.log("Debug msg", LogLevel::DEBUG);
  logger.log("Info msg", LogLevel::INFO);
  logger.log("Error msg", LogLevel::ERROR);

  std::string content = getLogFileContent();
  EXPECT_NE(content.find("Debug msg"), std::string::npos);
  EXPECT_NE(content.find("Info msg"), std::string::npos);
  EXPECT_NE(content.find("Error msg"), std::string::npos);
}

TEST_F(LoggerTests, LogLevelTest) {
  Logger logger(testLogFile, LogLevel::ERROR);
  ASSERT_FALSE(logger.log("test", LogLevel::INFO));
  std::string content = getLogFileContent();
  EXPECT_TRUE(content.empty());
}

TEST_F(LoggerTests, ChangeLogLevelTest) {
  Logger logger(testLogFile, LogLevel::INFO);
  logger.setLogLevel(LogLevel::ERROR);
  ASSERT_FALSE(logger.log("test", LogLevel::INFO));
  std::string content = getLogFileContent();
  EXPECT_TRUE(content.empty());
  logger.setLogLevel(LogLevel::INFO);
  ASSERT_TRUE(logger.log("test", LogLevel::INFO));
  content = getLogFileContent();
  EXPECT_TRUE(content.find("test") != std::string::npos);
}

TEST_F(LoggerTests, GetLogLevelTest) {
  Logger logger(testLogFile, LogLevel::INFO);
  logger.setLogLevel(LogLevel::ERROR);
  EXPECT_EQ(LogLevel::ERROR, logger.getLogLevel());
}

TEST_F(LoggerTests, FileIsClosedOnDestructionTest) {
  {
    Logger logger(testLogFile, LogLevel::DEBUG);
    logger.log("Message before destruction", LogLevel::DEBUG);
  }
  std::ifstream file(testLogFile);
  EXPECT_TRUE(file.is_open());
}
