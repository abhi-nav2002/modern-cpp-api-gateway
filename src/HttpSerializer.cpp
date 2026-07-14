#include "../include/HttpSerializer.h"

using namespace std;

string HttpSerializer::serialize(const HttpResponse& response)
{
    string httpResponse;

    httpResponse += "HTTP/1.1 ";
    httpResponse += to_string(response.getStatus());
    httpResponse += " ";
    httpResponse += getStatusText(response.getStatus());
    httpResponse += "\r\n";

    httpResponse += "Content-Type: text/plain\r\n";

    httpResponse += "Content-Length: ";
    httpResponse += to_string(response.getBody().size());
    httpResponse += "\r\n";

    httpResponse += "Connection: close\r\n";

    httpResponse += "\r\n";

    httpResponse += response.getBody();

    return httpResponse;
}

string HttpSerializer::getStatusText(int statusCode)
{
    switch (statusCode)
    {
        case 200:
            return "OK";

        case 201:
            return "Created";

        case 400:
            return "Bad Request";

        case 404:
            return "Not Found";

        case 429:
            return "Too Many Requests";

        case 500:
            return "Internal Server Error";

        default:
            return "Unknown";
    }
}