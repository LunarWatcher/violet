add_executable(tests
    src/Main.cpp

    src/config/PrefixValidationTests.cpp

    src/e2e/GenerateCommandTests.cpp
    src/e2e/SelfTests.cpp

    src/escaping/UrlEscapingTests.cpp

    src/fixtures/LoadWorkspace.cpp

    src/integration/BasicSiteGenerationTests.cpp
    src/integration/BlogIntegrationTests.cpp

    src/integration/monolith/AbsPathTests.cpp
    src/integration/monolith/GlobalMacroTests.cpp
    src/integration/monolith/JsonLoadingTests.cpp
    src/integration/monolith/ListPagesPaginatedTests.cpp
    src/integration/monolith/ListPagesTests.cpp
    src/integration/monolith/LoadPageTests.cpp
    src/integration/monolith/PathRenderTests.cpp
    src/integration/monolith/ThemeAssetsWithTemplatesTests.cpp
    src/integration/monolith/TreePagesTests.cpp

    src/parsing/ListTests.cpp
    src/parsing/MarkdownTests.cpp
    src/parsing/QuoteTests.cpp
    src/parsing/UrlTranslationTests.cpp

    src/parsing/ext/SafeCastEnumTests.cpp

    src/parsing/frontmatter/DateParsingTests.cpp

    src/parsing/markdown/AngleBracketLinkTests.cpp
    src/parsing/markdown/ChecklistTests.cpp
    src/parsing/markdown/EscapingTests.cpp
    src/parsing/markdown/FootnoteTests.cpp
    src/parsing/markdown/HTMLCommentTests.cpp
    src/parsing/markdown/HorizontalRuleTests.cpp
    src/parsing/markdown/IDifyTests.cpp
    src/parsing/markdown/ImageTests.cpp
    src/parsing/markdown/LinkTests.cpp
    src/parsing/markdown/LinkableTests.cpp
    src/parsing/markdown/StrikeTests.cpp
    src/parsing/markdown/TemplateParsing.cpp
    src/parsing/markdown/ToCGenerationTests.cpp

    # Regression tests are prefixed with the number of an associated issue (on Codeberg)
    src/parsing/markdown/regression/17-ListShapedListContent.cpp
    src/parsing/markdown/regression/18-CodeBlockCharactersEaten.cpp
    src/parsing/markdown/regression/35-RelativeURLs.cpp

    src/parsing/urls/UrlValidityTests.cpp

    src/path/PathTests.cpp

    src/utils/FileReader.cpp
)

Include(FetchContent)

# set(CATCH_CONFIG_DEFAULT_REPORTER "explicit" CACHE STRING "" FORCE)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.16.1
)

FetchContent_MakeAvailable(Catch2)

target_link_libraries(tests Catch2::Catch2 violetsrc stc stc::testutil)

target_include_directories(tests PUBLIC src/)

target_compile_definitions(tests PUBLIC -DTEST_ROOT_PATH="${CMAKE_CURRENT_SOURCE_DIR}")

# vim:ft=cmake
