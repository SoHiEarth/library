#ifndef LIBRARY_HTTP_CLIENT_H
#define LIBRARY_HTTP_CLIENT_H

#include <curl/curl.h>
#include <stdexcept>
#include <string>

struct CurlGlobal {
  CurlGlobal() {
    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
      throw std::runtime_error("curl_global_init failed");
  }
  ~CurlGlobal() { curl_global_cleanup(); }
};

static CurlGlobal CurlGlobal;
static size_t WriteCallback(char *data, size_t size, size_t nmemb,
                            void *userdata) {
  const size_t bytes = size * nmemb;
  auto *response = static_cast<std::string *>(userdata);
  response->append(data, bytes);
  return bytes;
}

std::string HttpEscape(const std::string &input);
std::string HttpGet(const std::string &url);

#endif // LIBRARY_HTTP_CLIENT_H
