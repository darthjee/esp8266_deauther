// The globals of the sketch that `radio_tests` needs: the real `attack` and
// `scan`, and `cli`. `CLI` is the only faked firmware class: exec() records
// its input.
#include "radio_globals.h"

#include <DNSServer.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <ESP8266WiFi.h>

#include "radio_fakes.h"

namespace wifi {
  extern ESP8266WebServer server;
  extern DNSServer dns;
}  // namespace wifi

Attack attack;
Scan scan;
CLI cli;
FakeMDNS MDNS;

CLI::CLI() {}

CLI::~CLI() {}

void CLI::exec(String input) {
  fake::cliInputs.push_back(input);
}

namespace fake {
  std::vector<String> cliInputs;

  void reset() {
    radio = Radio();
    WiFi  = FakeWiFiScan();
    cliInputs.clear();
    wifi::server.reset();
    wifi::dns = DNSServer();
    MDNS      = FakeMDNS();
  }
}  // namespace fake
