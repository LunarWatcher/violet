#include <catch2/catch_test_macros.hpp>

#include "fixtures/TestSiteFixture.hpp"
#include "fixtures/TestSites.hpp"

TEST_CASE(
    "Test loadPage path handling"
) {
    const auto& testSite = tests::DefaultTestMonolith();

    auto data = testSite.getDebug("stdlib/loadPage.html");
    REQUIRE(data.size() == 4);

    REQUIRE(
        data.at("loadpage-abs")
        ==
        data.at("loadpage-rel")
    );
    REQUIRE(
        data.at("loadpage-abs")
        ==
        data.at("loadpage-rel-abusive")
    );

    REQUIRE(data.at("loadpage-abs").contains("\"test\":\"rawrr :3\""));

    REQUIRE(
        data.at("loadpage-test")
        ==
        "rawrr :3"
    );
}
