#include <catch2/catch_test_macros.hpp>

#include "fixtures/TestSiteFixture.hpp"
#include "fixtures/TestSites.hpp"

TEST_CASE(
    "Verify that the alt monolith render location is correct"
) {
    const auto& testSite = tests::PrefixedTestMonolith();
    
    REQUIRE(
        testSite.gen->getConfig().output()
        ==
        testSite.output()
    );
    REQUIRE(testSite.output().filename() == testSite.outputDir());
    auto expected = testSite.output() / "_violet-meta.json";
    INFO("Expected: " << expected.string());

    REQUIRE(std::filesystem::exists(expected));
}
