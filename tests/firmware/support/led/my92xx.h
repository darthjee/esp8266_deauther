// Fake of the vendored my92xx, force-included so that its guard makes led.cpp
// skip the real header.
#pragma once

#define _my92xx_h

#include <map>

enum my92xx_model_t { MY92XX_MODEL_MY9291, MY92XX_MODEL_MY9231 };

struct my92xx_cmd_t {};

#define MY92XX_COMMAND_DEFAULT my92xx_cmd_t{}

namespace fake {
    struct My92 {
        int                             model = -1;
        int                             chips = 0;
        int                             di    = -1;
        int                             dcki  = -1;
        bool                            state = false;
        unsigned                        updates = 0;
        std::map<unsigned, unsigned>    channels;
    };

    // The only driver, which led.cpp keeps to itself.
    inline My92& my92() {
        static My92 instance;
        return instance;
    }
}

class my92xx {
  public:
    my92xx(my92xx_model_t model, unsigned char chips, unsigned char di, unsigned char dcki, my92xx_cmd_t) {
        fake::my92().model = model;
        fake::my92().chips = chips;
        fake::my92().di    = di;
        fake::my92().dcki  = dcki;
    }

    void setChannel(unsigned char channel, unsigned int value) {
        fake::my92().channels[channel] = value;
    }

    void setState(bool state) {
        fake::my92().state = state;
    }

    void update() {
        ++fake::my92().updates;
    }
};
