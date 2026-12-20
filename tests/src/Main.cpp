#include "fixtures/TestSites.hpp"
#include "minilog/minilog.hpp"
#include <catch2/catch_session.hpp>

int main(int argc, const char* argv[]) {
    minilog::info("Generating test sites...");

    tests::DefaultTestMonolith();
    tests::PrefixedTestMonolith();

    tests::DefaultBaseTestSite();

    tests::DefaultBlogTestSite();

    minilog::info("Test sites generated. Loading test suite...");

    auto sess = Catch::Session();
    return sess.run(argc, argv);
}
