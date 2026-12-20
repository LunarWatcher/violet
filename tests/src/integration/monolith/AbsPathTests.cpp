#include <catch2/catch_test_macros.hpp>

#include "fixtures/TestSiteFixture.hpp"
#include "fixtures/TestSites.hpp"

TEST_CASE("Verify abspath on root node (real prefix)") {
    const auto& testSite = tests::PrefixedTestMonolith();
    auto data = testSite.getDebug("abspath.html");

    std::unordered_map<std::string, std::string> expected = {
        {"abspath-1", "/prefix"},
        {"abspath-transform", "/prefix/treePages/index.html"},
        {"abspath-notransform", "/prefix/treePages/README.md"},
        {"abspath-escape", "/prefix/etc/passwd"},
        {"abspath-rel", "/prefix/abspath.html"},
        {"abspath-rel-alt", "/prefix/abspath.html"},
    };

    REQUIRE(data.size() == expected.size());

    for (auto& [key, expectedValue] : expected) {
        INFO("Test key: " << key);
        REQUIRE(data.contains(key));
        REQUIRE(data.at(key) == expectedValue);
    }
}

TEST_CASE("Verify abspath on nested node (real prefix)") {
    const auto& testSite = tests::PrefixedTestMonolith();
    auto data = testSite.getDebug("misc/nested/abspath.html");

    std::unordered_map<std::string, std::string> expected = {
        {"abspath-1", "/prefix"},
        {"relpath", "/prefix/misc/nested"},
        {"abspath-transform", "/prefix/treePages/index.html"},
        {"abspath-notransform", "/prefix/treePages/README.md"},
        {"abspath-escape", "/prefix/etc/passwd"},
        {"abspath-rel", "/prefix/misc/nested/abspath.html"},
        {"abspath-rel-alt", "/prefix/misc/nested/abspath.html"},
    };

    REQUIRE(data.size() == expected.size());

    for (auto& [key, expectedValue] : expected) {
        INFO("Test key: " << key);
        REQUIRE(data.contains(key));
        REQUIRE(data.at(key) == expectedValue);
    }
}
