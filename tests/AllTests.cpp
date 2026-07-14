#include "LruCacheTests.cpp"
#include "RouterTests.cpp"
#include "RateLimiterTests.cpp"
#include "GatewayTests.cpp"

int main()
{
    runLruCacheTests();

    runRouterTests();

    runRateLimiterTests();

    runGatewayTests();

    return 0;
}