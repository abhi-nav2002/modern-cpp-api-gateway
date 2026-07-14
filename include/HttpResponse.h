#pragma once

#include <string>
#include <unordered_map>

using namespace std;

class HttpResponse
{
public:
    HttpResponse();

    void setStatus(int status);

    void setBody(const string& body);

    void addHeader(const string& key,
                   const string& value);

    int getStatus() const;

    const string& getBody() const;

    string getHeader(const string& key) const;

private:
    int statusCode_;

    string body_;

    unordered_map<string, string> headers_;
};