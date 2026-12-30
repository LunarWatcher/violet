#include <catch2/catch_test_macros.hpp>

#include "parsing/markdown/fixture/MarkdownFixture.hpp"

TEST_CASE_METHOD(tests::MarkdownFixture, "HTML comments") {
    SECTION("Should be identified as a major mode") {
        REQUIRE(
            identifyMajorMode("<!-- -->")
            ==
            violet::Markdown::NodeType::HtmlComment
        );
    }
    SECTION("Should exclude content from a parse") {
        REQUIRE(
            render(
                "<!-- comment -->"
            )
            ==
            ""
        );
        REQUIRE(
            render("Paragraph <!-- comment -->")
            ==
            "<p>Paragraph </p>"
        );
        REQUIRE(
            render(R"(Paragraph <!-- comment

--> with more content)")
            ==
            "<p>Paragraph with more content</p>"
        );
    }
    SECTION("should consume content across multiple lines") {
        REQUIRE(
            render(R"(<!--
    comment
-->)")
            ==
            ""
        );
        REQUIRE(
            render(R"(<!--
comment
-->)")
            ==
            ""
        );
    }
    SECTION("should defer to paragraph parsing for trailing content") {
        REQUIRE(
            render(R"(<!--
comment
--> content)")
            ==
            "<p>content</p>"
        );
    }
    // Regression tests for https://codeberg.org/LunarWatcher/violet/issues/62
    SECTION("should not evaluate inline links") {
        REQUIRE(
            render(R"(<!--
    [link][ref]
--> content)")
            ==
            "<p>content</p>"
        );
        REQUIRE(
            render(R"(Paragraph <!--
    [link][ref]
--> content)")
            ==
            "<p>Paragraph content</p>"
        );
        // Comments are now a major mode, so this technical paragraph continuation is two paragraphs and not one
        REQUIRE(
            render(R"(Paragraph
<!--
    [link][ref]
--> content)")
            ==
            "<p>Paragraph</p><p>content</p>"
        );
        REQUIRE(
            render(R"(Paragraph

<!--
    [link][ref]
--> content)")
            ==
            "<p>Paragraph</p><p>content</p>"
        );
    }
    SECTION("Blockquotes should not be split") {
        REQUIRE(
            render(R"(> line 1
> <!-- -->
> line 2)")
            ==
            blockquote(
                paragraph("line 1") + paragraph("line 2")
            )
        );
    }
    SECTION("HTML comments inside an HTML block should be consumed") {
        REQUIRE(
            render(R"(
<p>Test <!-- comment 2 --></p>
<!-- comment -->
<p>More rawr x3</p>)")
            ==
            "\n"
            + paragraph("Test ")
            + "\n"
            + "\n" // the \n on the line is still inserted
            + paragraph("More rawr x3")
        );
        REQUIRE(
            render(R"(
<p>Test</p><!-- trailing comment --><p>More rawr x3</p>
)") // Loadbearing newline (intentionally skipped in thet last test for better coverage maybe)
            ==
            "\n"
            + paragraph("Test")
            + paragraph("More rawr x3")
            + "\n"
        );
    }
}
