#pragma once

#include <string>

#include "HttpResponse.h"

using namespace std;

class HttpSerializer
{
public:
    static string serialize(const HttpResponse& response);

private:
    static string getStatusText(int statusCode);
};