#include "../include/HttpRequest.h"

using namespace std;

HttpRequest::HttpRequest(HttpMethod method,
                         const string& path,
                         const string& body)
    : method_(method),
      path_(path),
      body_(body)
{
}

HttpMethod HttpRequest::getMethod() const
{
    return method_;
}

const string& HttpRequest::getPath() const
{
    return path_;
}

const string& HttpRequest::getBody() const
{
    return body_;
}

void HttpRequest::addHeader(const string& key,
                            const string& value)
{
    headers_[key] = value;
}

string HttpRequest::getHeader(const string& key) const
{
    auto it = headers_.find(key);

    if (it == headers_.end())
    {
        return "";
    }

    return it->second;
}