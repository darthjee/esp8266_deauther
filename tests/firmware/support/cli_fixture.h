// Fixture of `cli_tests`, on top of radio_fixture.h. Every test gets its own
// CLI, with an empty queue and no delay; the global `cli` is not used.
#pragma once

#include <memory>
#include <string>

#include "cli_fakes.h"
#include "radio_fixture.h"
#include "wifi.h"

// Puts a byte in the receive buffer of the package's mock UART (MockUART.cpp).
extern "C" void uart_new_data(const int uart_nr, uint8_t data);

class CliTest : public RadioTest {
  protected:
    void SetUp() override {
      RadioTest::SetUp();
      // No attack is left running, and no packet statistics of another test.
      attack = Attack();
      scan   = Scan();
      Serial.setRxBufferSize(2048);
      wifi::begin();
      fake::reset();
      fake::resetCli();
      autosaveTime = 0;
      console.reset(new CLI());
    }

    // Runs `code` and returns what it printed.
    template<typename Code>
    static std::string output(Code code) {
      ::testing::internal::CaptureStdout();
      code();
      return ::testing::internal::GetCapturedStdout();
    }

    // Runs a line as typed, and returns what it printed.
    std::string run(const String& line) {
      return output([&] {
        console->runLine(line);
      });
    }

    // Puts `text` in the serial receive buffer.
    static void type(const std::string& text) {
      for (char c : text) uart_new_data(0, c);
    }

    std::string update() {
      return output([&] {
        console->update();
      });
    }

    // Runs the next queued command, if any, without printing the others.
    std::string runQueued(int commands) {
      std::string printed;

      for (int i = 0; i < commands; i++) printed += update();
      return printed;
    }

    static void writeText(const char* path, const char* content) {
      File file = LittleFS.open(path, "w");

      file.print(content);
      file.close();
    }

    static String readText(const char* path) {
      File file = LittleFS.open(path, "r");

      if (!file) return String();

      return file.readString();
    }

    std::unique_ptr<CLI> console;
};

// How often `part` appears in `text`.
inline size_t countOf(const std::string& text, const std::string& part) {
  size_t count = 0;

  for (size_t at = text.find(part); at != std::string::npos; at = text.find(part, at + part.size())) count++;
  return count;
}

// True when `text` contains `part`.
inline ::testing::AssertionResult Contains(const std::string& text, const std::string& part) {
  if (text.find(part) != std::string::npos) return ::testing::AssertionSuccess();

  return ::testing::AssertionFailure() << '"' << part << "\" is not in \"" << text << '"';
}
