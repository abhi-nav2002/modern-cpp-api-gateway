#include "../include/HttpResponse.h"

using namespace std;

HttpResponse::HttpResponse()
    : statusCode_(200)
{
}

void HttpResponse::setStatus(int status)
{
    statusCode_ = status;
}

void HttpResponse::setBody(const string& body)
{
    body_ = body;
}

void HttpResponse::addHeader(const string& key,
                             const string& value)
{
    headers_[key] = value;
}

int HttpResponse::getStatus() const
{
    return statusCode_;
}

const string& HttpResponse::getBody() const
{
    return body_;
}

string HttpResponse::getHeader(const string& key) const
{
    auto it = headers_.find(key);

    if (it == headers_.end())
    {
        return "";
    }

    return it->second;
}