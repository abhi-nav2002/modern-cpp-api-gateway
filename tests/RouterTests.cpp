#pragma once

#include <cassert>
#include <iostream>

#include "../include/Router.h"

using namespace std;

void runRouterTests()
{
    cout << "\nRunning Router Tests...\n";

    Router router;

    router.addRoute(
        HttpMethod::GET,
        "/hello",
        [](const HttpRequest&)
        {
            HttpResponse response;

            response.setStatus(200);
            response.setBody("Hello");

            return response;
        });

    HttpRequest request(
        HttpMethod::GET,
        "/hello");

    HttpResponse response =
        router.route(request);

    assert(response.getStatus() == 200);

    assert(response.getBody() == "Hello");

    cout << "Router Tests Passed\n";
}