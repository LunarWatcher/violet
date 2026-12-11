#include <catch2/catch_test_macros.hpp>

#include "fixtures/TestSiteFixture.hpp"

TEST_CASE_PERSISTENT_FIXTURE(
    (tests::TestSiteFixture<tests::SiteVariant::TestMonolith, true>),
    "Test loadPage path handling"
) {
    auto data = getDebug("stdlib/loadPage.html");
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
