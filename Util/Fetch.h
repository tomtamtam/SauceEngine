#pragma once

#include <curl/curl.h>
#include <expected>
#include <memory>

namespace Sauce
{
    using Curl = std::unique_ptr<CURL, decltype(&curl_easy_cleanup)>;
    class HttpClient
    {
    private:
        Curl m_Curl;
        static HttpClient *m_Client;
        static HttpClient *GetInstance();
        int m_Timeout;
    public:
        HttpClient();
        ~HttpClient();
        std::expected<std::string, std::string> Fetch(const std::string &url);

        int GetTimeout() const;
        void SetTimeout(int timeout);
    };
}
