// Fixture of the display executables, on top of radio_fixture.h. Every test
// gets its own DisplayUI, after setup(), with released buttons and the main
// menu on screen.
#pragma once

#include <cstdlib>
#include <new>
#include <string>
#include <vector>

#include "DisplayUI.h"
#include "display_fakes.h"
#include "pins.h"
#include "radio_fixture.h"
#include "rtc_fakes.h"

class DisplayTest : public RadioTest {
  protected:
    void SetUp() override {
      RadioTest::SetUp();
      // No attack is left running, and no packet statistics of another test.
      attack = Attack();
      scan   = Scan();
      pins::reset();
      fake::display     = fake::Display();
      fake::rtc         = fake::Rtc();
      fake::buttonClock = 10000;

      createUi();
      ui->setup();
      catchUpClock();
    }

    void TearDown() override {
      // The menus and buttons are leaked, as the board never frees them.
      ui->~DisplayUI();
      std::free(ui);
      RadioTest::TearDown();
    }

    // In zeroed memory, as the sketch's global: setup() reads the current menu
    // before anything sets it.
    void createUi() {
      void* memory = std::calloc(1, sizeof(DisplayUI));

      ui = new (memory) DisplayUI();
    }

    // Without a real-time clock, the clock starts at 0 ms and gains one second
    // per frame until it reaches currentTime (#64). This lets it get there.
    void catchUpClock() {
      for (uint32_t i = 0; i <= currentTime / 1000; i++) ui->update(true);
    }

    // Draws a frame and returns its texts, top to bottom.
    std::vector<std::string> frame() {
      ui->update(true);
      return drawnTexts();
    }

    // The texts of the last frame.
    static std::vector<std::string> drawnTexts() {
      std::vector<std::string> texts;

      for (const fake::Text& text : fake::display.texts) texts.push_back(text.text);
      return texts;
    }

    // Lets `ms` pass for the buttons and polls them.
    void tick(uint32_t ms) {
      fake::buttonClock += ms;
      ui->update();
    }

    // Holds the button on `pin` down for `ms`, then releases it. The pull-up
    // buttons read LOW when pressed.
    void holdFor(uint8_t pin, uint32_t ms) {
      pins::setLevel(pin, LOW);
      tick(10);
      tick(ms);
      pins::setLevel(pin, HIGH);
      tick(10);
      tick(50);
    }

    void click(uint8_t pin) {
      holdFor(pin, 50);
    }

    // Long enough for one hold action of any button (A needs 800 ms).
    void hold(uint8_t pin) {
      holdFor(pin, 800);
    }

    DisplayUI* ui = nullptr;
};
