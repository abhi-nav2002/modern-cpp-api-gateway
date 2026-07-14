#pragma once

#include <string>
#include <unordered_map>

using namespace std;

enum class HttpMethod
{
    GET,
    POST,
    PUT,
    DELETE,
    UNKNOWN
};

class HttpRequest
{
public:
    HttpRequest() = default;

    HttpRequest(HttpMethod method,
                const string& path,
                const string& body = "");

    HttpMethod getMethod() const;

    const string& getPath() const;

    const string& getBody() const;

    void addHeader(const string& key,
                   const string& value);

    string getHeader(const string& key) const;

private:
    HttpMethod method_ = HttpMethod::UNKNOWN;

    string path_;

    string body_;

    unordered_map<string, string> headers_;
};