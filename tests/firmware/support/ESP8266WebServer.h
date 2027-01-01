// Stand-in for the package's `ESP8266WebServer.h`. It keeps the handlers given
// to on() and onNotFound(), lets a test request a URI, and records the
// responses instead of sending them.
#pragma once

#include <functional>
#include <map>
#include <string>
#include <vector>

#include <Arduino.h>
#include <FS.h>

enum HTTPMethod { HTTP_ANY, HTTP_GET, HTTP_POST };

struct FakeResponse {
  int code = 0;
  String type;
  std::map<std::string, std::string> headers;
  std::string body;  // may hold binary data
  bool fromProgmem = false;
};

class ESP8266WebServer {
  public:
    using Handler = std::function<void()>;

    std::map<std::string, Handler> handlers;
    Handler notFound;
    std::vector<FakeResponse> responses;
    int port;
    int begins  = 0;
    int handled = 0;  // handleClient() calls

    explicit ESP8266WebServer(int port) : port(port) {}

    void reset() {
      *this = ESP8266WebServer(port);
    }

    // ===== What the firmware calls ===== //

    void on(const String& uri, HTTPMethod method, Handler handler) {
      (void)method;
      handlers[uri.c_str()] = handler;
    }

    void onNotFound(Handler handler) {
      notFound = handler;
    }

    void begin() {
      ++begins;
    }

    void handleClient() {
      ++handled;
    }

    const String& uri() const {
      return _uri;
    }

    bool hasArg(const String& name) const {
      return _args.count(name.c_str()) > 0;
    }

    String arg(const String& name) const {
      auto found = _args.find(name.c_str());

      return found == _args.end() ? String() : String(found->second.c_str());
    }

    void sendHeader(const String& name, const String& value) {
      _headers[name.c_str()] = value.c_str();
    }

    void send(int code, const String& type, const String& content) {
      addResponse(code, type, std::string(content.c_str(), content.length()), false);
    }

    void send_P(int code, PGM_P type, PGM_P content, size_t length) {
      addResponse(code, String(type), std::string(content, length), true);
    }

    // Adds the gzip header as the package's server does for a `.gz` file.
    template<typename T>
    size_t streamFile(T& file, const String& contentType) {
      std::string body;

      while (file.available()) body += static_cast<char>(file.read());

      if (String(file.name()).endsWith(".gz") && (contentType != "application/x-gzip") &&
          (contentType != "application/octet-stream")) {
        sendHeader("Content-Encoding", "gzip");
      }
      addResponse(200, contentType, body, false);
      return body.size();
    }

    // ===== What a test calls ===== //

    // Runs the handler of `uri`, or the not-found one, and returns what it
    // answered. A response with code 0 means nothing was sent.
    FakeResponse request(const String& uri, const std::map<std::string, std::string>& args = {}) {
      const size_t before = responses.size();

      _uri  = uri;
      _args = args;
      _headers.clear();

      auto found = handlers.find(uri.c_str());

      if (found != handlers.end()) found->second();
      else if (notFound) notFound();

      return responses.size() > before ? responses[before] : FakeResponse();
    }

  private:
    void addResponse(int code, const String& type, const std::string& body, bool fromProgmem) {
      responses.push_back({ code, type, _headers, body, fromProgmem });
      _headers.clear();
    }

    String _uri;
    std::map<std::string, std::string> _args;
    std::map<std::string, std::string> _headers;
};
