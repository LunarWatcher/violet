#pragma once

#include "iris/environment.hpp"
#include "violet/conf/Frontmatter.hpp"
#include "violet/generate/FileManager.hpp"
#include "violet/conf/Config.hpp"
#include "violet/generate/cache/MetadataCache.hpp"
#include "violet/generate/templates/DateTimeFunctions.hpp"
#include "violet/generate/templates/FileFunctions.hpp"
#include "violet/generate/templates/EscapingFunctions.hpp"
#include "violet/generate/templates/LangFunctions.hpp"
#include "violet/generate/templates/SortFunctions.hpp"
#include "violet/generate/templates/types/RenderContext.hpp"
#include "violet/paginator/Paginator.hpp"

namespace violet {

class IrisManager {
public:
    Config& cfg;
    FileManager& fileManager;
    MetadataCache& metaCache;

    std::shared_ptr<iris::Environment> env;

    void reloadEnv();
    void reloadMacros();
public:
    DateTimeFunctions dateTimeFuncs;
    FileFunctions fileFuncs;
    LangFunctions langFuncs;
    EscapingFunctions escapingFuncs;
    SortFunctions sortFuncs;

    IrisManager(
        Config& cfg,
        FileManager& fileManager,
        MetadataCache& metaCache
    );

    IrisManager(IrisManager&) = delete;
    IrisManager(IrisManager&&) = delete;

    RenderContext buildCommonContext(const Frontmatter& pageFm);

    std::string renderPage(
        const std::string& fileContent,
        const std::filesystem::path& fileSource,
        const Frontmatter& fm,
        Paginator::iterator* pag
    );

    void resetCaches();

    iris::Environment& getEnv() {
        return *env;
    }
};

}
