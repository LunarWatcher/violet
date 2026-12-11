#include <catch2/catch_test_macros.hpp>

#include "fixtures/TestSiteFixture.hpp"

TEST_CASE_PERSISTENT_FIXTURE(
    (tests::TestSiteFixture<tests::SiteVariant::TestMonolith, true>),
    "Verify that listPages on monolith/treePages doesn't expose README.md when index.md is present"
) {
    SECTION("Verify raw listPages output") {
        auto data = getDebug("treePages/index.html");
        REQUIRE(data.contains("listPages"));

        // I do not like having to hard-code a string this long here, but it work shaped
        REQUIRE(
            data.at("listPages")
            ==
            R"([{"data":{},"taxonomies":{},"violet_internals.path":"/treePages/README.md","table_of_contents":"","hidden":false,"layout":"single_page","type":"_default","violet_internals.type":2,"url":"/treePages/index.html","title":"Root"},{"data":{},"taxonomies":{},"violet_internals.path":"/treePages/folder/index.md","table_of_contents":"","hidden":false,"layout":"single_page","type":"_default","violet_internals.type":2,"url":"/treePages/folder/index.html","title":"index"}])"
        );
    }
}

TEST_CASE_PERSISTENT_FIXTURE(
    (tests::TestSiteFixture<tests::SiteVariant::TestMonolith, true>),
    "Verify listPages path handling"
) {
    auto data = getDebug("stdlib/listPages-up.html");

    REQUIRE(data.size() == 3);

    REQUIRE(
        data.at("listPages-abs")
        ==
        data.at("listPages-rel")
    );
    REQUIRE(
        data.at("listPages-abs")
        ==
        data.at("listPages-rel-abusive")
    );

    REQUIRE(
        data.at("listPages-abs").contains(R"("title":"Static tree for listPages tests")")
    );
    const std::string titleStr = "\"title\":\"";
    auto str = data.at("listPages-abs");
    size_t pos = 0;
    size_t count = 0;
    while ((pos = str.find(titleStr, pos )) != std::string::npos) {
        ++count;
        pos += titleStr.length();
    }

    INFO(str);
    REQUIRE(count == 1);
}
