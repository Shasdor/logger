#include "logger/Logger.h"
#include <cstdio>
#include <fstream>
#include <gtest/gtest.h>
#include <thread>
#include <vector>

using namespace logger;

class ConcurrentLoggerTests : public ::testing::Test {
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

TEST_F(ConcurrentLoggerTests, ConcurrentLoggingTest) {
  Logger logger(testLogFile, LogLevel::DEBUG);

  auto logWorker = [&logger](int id) {
    for (int i = 0; i < 10; ++i) {
      logger.log("Thread " + std::to_string(id) + " message " +
                     std::to_string(i),
                 LogLevel::INFO);
    }
  };

  std::vector<std::thread> threads;
  for (int i = 0; i < 5; ++i) {
    threads.emplace_back(logWorker, i);
  }

  for (auto &t : threads) {
    t.join();
  }

  std::string content = getLogFileContent();
  int count = std::count(content.begin(), content.end(), '\n');
  EXPECT_EQ(count, 50);
}

TEST_F(ConcurrentLoggerTests, RaceConditionTest) {
  Logger logger(testLogFile, LogLevel::DEBUG);
  std::atomic<bool> ready = false;

  std::thread writer([&]() {
    while (!ready.load()) {
    }
    for (int i = 0; i < 50; ++i) {
      logger.log("Concurrent log", LogLevel::INFO);
    }
  });

  std::thread levelChanger([&]() {
    ready = true;
    for (int i = 0; i < 50; ++i) {
      logger.setLogLevel(i % 2 == 0 ? LogLevel::ERROR : LogLevel::DEBUG);
    }
  });

  writer.join();
  levelChanger.join();

  std::string content = getLogFileContent();
  int count = std::count(content.begin(), content.end(), '\n');
  EXPECT_GT(count, 0);
}

TEST_F(ConcurrentLoggerTests, ConcurrentGetLogLevelTest) {
  Logger logger(testLogFile, LogLevel::INFO);

  auto getter = [&logger]() {
    for (int i = 0; i < 100; ++i) {
      logger.getLogLevel();
    }
  };

  std::thread t1(getter), t2(getter), t3(getter);
  t1.join();
  t2.join();
  t3.join();

  SUCCEED();
}
