#pragma once

#include <string>

#include "HttpRequest.h"

using namespace std;

class HttpParser
{
public:

    static HttpRequest parse(
        const string& rawRequest);

private:

    static HttpMethod parseMethod(
        const string& method);
};