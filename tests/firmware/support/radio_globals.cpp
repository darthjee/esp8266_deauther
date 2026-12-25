// The globals of the sketch that `radio_tests` and `cli_tests` need: the real
// `attack` and `scan`, and `cli`, whose definition each executable picks: the
// fake of fake_cli.cpp in `radio_tests`, the real CLI.cpp in `cli_tests`.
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
