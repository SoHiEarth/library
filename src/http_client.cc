#include "library/http_client.h"

std::string HttpEscape(const std::string &input) {
  CURL *curl = curl_easy_init();
  if (!curl) {
    throw std::runtime_error("Failed to initialize CURL");
  }
  char *escaped =
      curl_easy_escape(curl, input.c_str(), static_cast<int>(input.size()));
  if (!escaped) {
    curl_easy_cleanup(curl);
    throw std::runtime_error("URL encoding failed");
  }
  std::string result(escaped);
  curl_free(escaped);
  curl_easy_cleanup(curl);
  return result;
}

std::string HttpGet(const std::string &url) {
  CURL *curl = curl_easy_init();
  if (!curl)
    throw std::runtime_error("Failed to initialize CURL");
  std::string response;
  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
  curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
  curl_easy_setopt(curl, CURLOPT_USERAGENT, "Library");
  CURLcode result = curl_easy_perform(curl);
  long status = 0;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);
  std::string error;
  if (result != CURLE_OK)
    error = curl_easy_strerror(result);
  else if (status != 200)
    error = "HTTP status " + std::to_string(status);
  curl_easy_cleanup(curl);
  if (!error.empty())
    throw std::runtime_error("HTTP request failed: " + error);
  return response;
}
