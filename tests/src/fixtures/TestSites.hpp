#pragma once

#include "TestSiteFixture.hpp"
#include "fixtures/LoadWorkspace.hpp"

// This file exists because catch2 doesn't offer particularly good handling of globals.
// The functions here force single generation of the various test sites, while allowing the sites to be generated before
// any tests run. This also allows site generation failures to be traced more easily.
namespace tests {

inline const auto& DefaultTestMonolith() {
    static tests::TestSiteFixture<tests::SiteVariant::TestMonolith, true> instance;
    return instance;
}

inline const auto& PrefixedTestMonolith() {
    static tests::TestSiteFixture<tests::SiteVariant::TestMonolith, true, "/prefix", "pages-prefix"> instance;
    return instance;
}

inline const auto& DefaultBaseTestSite() {
    static tests::TestSiteFixture<tests::SiteVariant::BaseTestSite, true> instance;
    return instance;
}

inline const auto& DefaultBlogTestSite() {
    static tests::TestSiteFixture<tests::SiteVariant::BlogTestSite, true> instance;
    return instance;
}

}
