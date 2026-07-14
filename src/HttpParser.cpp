#include "../include/HttpParser.h"

#include <sstream>

using namespace std;

HttpRequest HttpParser::parse(
    const string& rawRequest)
{
    istringstream stream(rawRequest);

    string method;
    string path;
    string version;

    stream >> method;
    stream >> path;
    stream >> version;

    return HttpRequest(
        parseMethod(method),
        path);
}

HttpMethod HttpParser::parseMethod(
    const string& method)
{
    if(method == "GET")
        return HttpMethod::GET;

    if(method == "POST")
        return HttpMethod::POST;

    if(method == "PUT")
        return HttpMethod::PUT;

    if(method == "DELETE")
        return HttpMethod::DELETE;

    return HttpMethod::GET;
}