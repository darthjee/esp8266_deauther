// Fixture of the display executables, on top of radio_fixture.h. Every test
// gets its own DisplayUI, after setup(), with released buttons and the main
// menu on screen.
#pragma once

#include <algorithm>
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

    // The entry under the cursor, without the cursor.
    std::string cursor() {
      for (const std::string& row : frame()) {
        if (!row.empty() && (row[0] == CURSOR)) return row.substr(1);
      }
      return "";
    }

    // Moves the cursor down to the first entry starting with `entry`.
    void goTo(const std::string& entry) {
      for (int i = 0; i < 100; i++) {
        if (cursor().rfind(entry, 0) == 0) return;
        click(BUTTON_DOWN);
      }
      ADD_FAILURE() << "no menu entry \"" << entry << '"';
    }

    // Clicks A on an entry of the current menu.
    void choose(const std::string& entry) {
      goTo(entry);
      click(BUTTON_A);
    }

    // Holds A on an entry of the current menu.
    void holdOn(const std::string& entry) {
      goTo(entry);
      hold(BUTTON_A);
    }

    // Every entry of the current menu, collected by moving the cursor down
    // until the frame repeats. Starts at [BACK] when there is one, otherwise at
    // the cursor.
    std::vector<std::string> entries() {
      const std::vector<std::string> start = frame();
      std::vector<std::string> list;

      do {
        list.push_back(cursor());
        click(BUTTON_DOWN);
      } while (frame() != start && list.size() < 100);

      const auto back = std::find(list.begin(), list.end(), "[BACK]");

      if (back != list.end()) std::rotate(list.begin(), back, list.end());
      return list;
    }

    // Whether the screen's font is the one of the menus. DisplayUI.h gives
    // every translation unit its own copy of it, so the bytes are compared.
    static bool hasMenuFont() {
      return memcmp(fake::display.font, DejaVu_Sans_Mono_12, sizeof(DejaVu_Sans_Mono_12)) == 0;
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
