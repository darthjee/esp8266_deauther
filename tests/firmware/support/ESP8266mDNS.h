// Stand-in for the package's `ESP8266mDNS.h`: it only records the names.
#pragma once

#include <vector>

#include <Arduino.h>

class FakeMDNS {
  public:
    std::vector<String> names;

    bool begin(const char* name) {
      names.push_back(String(name));
      return true;
    }
};

extern FakeMDNS MDNS;
