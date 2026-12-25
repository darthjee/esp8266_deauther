// Stand-in for the package's `DNSServer.h`: it only records the calls.
#pragma once

#include <Arduino.h>
#include <IPAddress.h>

enum class DNSReplyCode { NoError = 0, NonExistentDomain = 3 };

class DNSServer {
  public:
    DNSReplyCode errorReplyCode = DNSReplyCode::NonExistentDomain;
    int starts                  = 0;
    int port                    = 0;
    String domain;
    IPAddress ip;
    int processed = 0;  // processNextRequest() calls

    void setErrorReplyCode(const DNSReplyCode& code) {
      errorReplyCode = code;
    }

    bool start(uint16_t newPort, const String& newDomain, const IPAddress& newIp) {
      ++starts;
      port   = newPort;
      domain = newDomain;
      ip     = newIp;
      return true;
    }

    void processNextRequest() {
      ++processed;
    }
};
