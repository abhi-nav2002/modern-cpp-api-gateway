#pragma once

#include <cassert>
#include <iostream>

#include "../include/Gateway.h"

using namespace std;

void runGatewayTests()
{
    cout << "\nRunning Gateway Tests...\n";

    Gateway gateway(
        10,
        10,
        10);

    gateway.addRoute(
        HttpMethod::GET,
        "/health",
        [](const HttpRequest&)
        {
            HttpResponse response;

            response.setStatus(200);
            response.setBody("Healthy");

            return response;
        });

    HttpResponse response =
        gateway.processRequest(
            "Client",
            HttpRequest(
                HttpMethod::GET,
                "/health"));

    assert(response.getStatus() == 200);

    assert(response.getBody() == "Healthy");

    cout << "Gateway Tests Passed\n";
}