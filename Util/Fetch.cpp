#include "Fetch.h"
#include <expected>
#include <print>
#include <string>

namespace Sauce
{
    HttpClient *HttpClient::GetInstance()
    {
        if(m_Client == nullptr)
            m_Client = new HttpClient();

        return m_Client;
    }

    HttpClient::HttpClient()
        : m_Curl{curl_easy_init(), curl_easy_cleanup}
    {
        if(!m_Curl)
            std::println("failed to initialize curl");
    }

    static std::size_t keep(char *data, std::size_t size, std::size_t n, void *out) {
       static_cast<std::string *>(out)->append(data, size * n);
       return size * n;
    }

    std::expected<std::string, std::string> HttpClient::Fetch(const std::string &url)
    {
        std::string text;

        curl_easy_setopt(m_Curl.get(), CURLOPT_URL, url.c_str());
        curl_easy_setopt(m_Curl.get(), CURLOPT_WRITEFUNCTION, keep);
        curl_easy_setopt(m_Curl.get(), CURLOPT_WRITEDATA, &text);
        curl_easy_setopt(m_Curl.get(), CURLOPT_FAILONERROR, 1L);
        curl_easy_setopt(m_Curl.get(), CURLOPT_TIMEOUT, m_Timeout);

        CURLcode result = curl_easy_perform(m_Curl.get());
        if(result != CURLE_OK) {
            return std::unexpected(curl_easy_strerror(result));
        }
        return text;
    }

    int HttpClient::GetTimeout() const { return m_Timeout; }
    void HttpClient::SetTimeout(int timeout) { m_Timeout = timeout; }
}
