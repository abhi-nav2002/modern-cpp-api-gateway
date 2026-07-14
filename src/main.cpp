#include "../include/Gateway.h"

#include <iostream>
#include <vector>

using namespace std;

int main()
{
    Gateway gateway(
        5,      // Cache Capacity
        10,     // Token Bucket Capacity
        5.0);   // Refill Rate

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

    gateway.addRoute(
        HttpMethod::GET,
        "/hello",
        [](const HttpRequest&)
        {
            HttpResponse response;
            response.setStatus(200);
            response.setBody("Hello from API Gateway");

            return response;
        });

    gateway.addRoute(
        HttpMethod::GET,
        "/users",
        [](const HttpRequest&)
        {
            HttpResponse response;
            response.setStatus(200);
            response.setBody("Users Endpoint");

            return response;
        });

    vector<HttpRequest> requests =
    {
        HttpRequest(HttpMethod::GET, "/health"),
        HttpRequest(HttpMethod::GET, "/users"),
        HttpRequest(HttpMethod::GET, "/health"),   // Cache Hit
        HttpRequest(HttpMethod::GET, "/hello"),
        HttpRequest(HttpMethod::GET, "/users"),    // Cache Hit
        HttpRequest(HttpMethod::GET, "/unknown")   // 404
    };

    cout << "=====================================\n";
    cout << "Mini API Gateway Demo\n";
    cout << "=====================================\n\n";

    for (const auto& request : requests)
    {
        HttpResponse response =
            gateway.processRequest(
                "ClientA",
                request);

        cout << "Request : "
             << request.getPath()
             << endl;

        cout << "Status  : "
             << response.getStatus()
             << endl;

        cout << "Body    : "
             << response.getBody()
             << endl;

        cout << "-----------------------------\n";
    }

    cout << "\n";

    gateway.printMetrics();

    return 0;
}
/*#include <iostream>

#include "../include/LruCache.h"

using namespace std;

int main()
{
    LruCache cache(3);

    cache.put("A", "1");
    cache.put("B", "2");
    cache.put("C", "3");

    cache.print();

    auto value = cache.get("A");

    if (value)
    {
        cout << "GET A = "
             << *value
             << endl;
    }

    cache.print();

    cache.put("D", "4");

    cache.print();

    if (!cache.get("B"))
    {
        cout << "B evicted\n";
    }

    cache.remove("A");

    cache.print();

    cout << "Size = "
         << cache.size()
         << endl;

    return 0;
}
#include <iostream>
#include <thread>

#include "../include/TokenBucketRateLimiter.h"

using namespace std;

int main()
{
    TokenBucketRateLimiter limiter(3, 1);

    cout << "\nUSER1\n";

    for (int i = 0; i < 5; i++)
    {
        cout
            << (limiter.allow("user1")
                    ? "Allowed"
                    : "Denied")
            << endl;
    }

    cout << "\nUSER2\n";

    for (int i = 0; i < 3; i++)
    {
        cout
            << (limiter.allow("user2")
                    ? "Allowed"
                    : "Denied")
            << endl;
    }

    return 0;
}
#include <iostream>

#include "../include/MetricsCollector.h"

using namespace std;

int main()
{
    MetricsCollector metrics;

    metrics.recordRequest();
    metrics.recordRequest();
    metrics.recordRequest();

    metrics.recordAllowedRequest();
    metrics.recordAllowedRequest();

    metrics.recordRateLimitedRequest();

    metrics.recordCacheHit();
    metrics.recordCacheHit();

    metrics.recordCacheMiss();

    metrics.printReport();

    return 0;
}
#include "../tests/ThreadPoolTests.cpp"

int main()
{
    runThreadPoolTests();

    return 0;
}
#include "../include/Router.h"
#include <iostream>

using namespace std;

int main()
{
    Router router;

    router.addRoute("/health",
        [](const HttpRequest&)
        {
            HttpResponse response;
            response.setStatus(200);
            response.setBody("Healthy");

            return response;
        });

    router.addRoute("/users",
        [](const HttpRequest&)
        {
            HttpResponse response;
            response.setStatus(200);
            response.setBody("Users Endpoint");

            return response;
        });

    HttpRequest request(HttpMethod::GET, "/abc");

    HttpResponse response = router.route(request);

    cout << "Status : " << response.getStatus() << endl;
    cout << "Body   : " << response.getBody() << endl;

    return 0;
}
#include "../include/Gateway.h"
#include <iostream>

using namespace std;

int main()
{
    HttpResponse response;

response.setStatus(200);
response.setBody("Hello World");

cout << HttpSerializer::serialize(response);
    string request =
"GET /health HTTP/1.1\r\n"
"Host: localhost\r\n"
"\r\n";

HttpRequest req =
    HttpParser::parse(request);

cout << req.getPath() << endl;
    Gateway gateway(
        3,      // cache size
        5,      // bucket capacity
        1.0);   // refill 1 token/sec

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

    gateway.addRoute(
        HttpMethod::GET,
        "/users",
        [](const HttpRequest&)
        {
            HttpResponse response;
            response.setStatus(200);
            response.setBody("Users Endpoint");

            return response;
        });

    vector<HttpRequest> requests =
    {
        HttpRequest(HttpMethod::GET, "/health"),
        HttpRequest(HttpMethod::GET, "/users"),
        HttpRequest(HttpMethod::GET, "/unknown")
    };

    for(const auto& request : requests)
    {
        HttpResponse response =
            gateway.processRequest(
                "ClientA",
                request);

        cout << "=========================\n";

        cout << "Path   : "
             << request.getPath()
             << endl;

        cout << "Status : "
             << response.getStatus()
             << endl;

        cout << "Body   : "
             << response.getBody()
             << endl;
    }

    cout << "\n";

    gateway.printMetrics();

    return 0;
}*/