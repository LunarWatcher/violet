#include <catch2/catch_test_macros.hpp>

#include "fixtures/TestSites.hpp"

TEST_CASE("Global macros on the site should be loaded") {
    const auto& testSite = tests::PrefixedTestMonolith();
    auto data = testSite.getDebug("macros/mrrp.html");

    REQUIRE(data.contains("mrrp"));
    REQUIRE(data.size() == 1);

    REQUIRE(data.at("mrrp") == "*paws at violet* mrrp meow!\n");
}

