#pragma once

#include "violet/algorithm/SortMethod.hpp"
#include "violet/generate/templates/types/RenderContext.hpp"
#include <compare>
#include <iris/iris.hpp>

namespace violet {

struct SingleSortCacheKey {
    std::vector<SortKey> method;
    std::string resolvedScope;

    std::weak_ordering operator<=>(const SingleSortCacheKey& other) const {
        // TODO: why is vector weak_ordering? Seems to cooperate fine with strong ordering but not the other way around
        auto i = (method <=> other.method);
        if (i == 0) {
            i = (resolvedScope <=> other.resolvedScope);
        }
        return i;
    }
};
struct DualSortCacheKey {
    std::vector<SortKey> leafMethod;
    std::vector<SortKey> nodeMethod;
    std::string resolvedScope;

    std::weak_ordering operator<=>(const DualSortCacheKey& other) const {
        auto i = (nodeMethod <=> other.nodeMethod);
        if (i == 0) {
            i = (leafMethod <=> other.leafMethod);
            if (i == 0) {
                i = (resolvedScope <=> other.resolvedScope);
            }
        }
        return i;
    }
};

class IrisManager;
class FileFunctions {
private:
    IrisManager& man;

    // TODO: the conversion itself likely doesn't incur all that much overhead. Maybe it's better for memory use to
    // store pointers to the frontmatter objects?
    std::map<DualSortCacheKey, iris::DataObject> treePagesCache;
    std::map<SingleSortCacheKey, iris::DataObject> listPagesCache;

    std::vector<SortKey> decodeSortKey(const iris::DataObject& src);
public:
    FileFunctions(IrisManager& man);

    iris::DataObject listPages(iris::Arguments& args, RenderContext* ctx);
    iris::DataObject treePages(iris::Arguments& args, RenderContext* ctx);

    iris::DataObject listPagesByTaxonomy(iris::Arguments& args);

    iris::DataObject listPagesPaginated(iris::Arguments& args, RenderContext* ctx);

    iris::DataObject paginatedUrl(iris::Arguments& args);

    iris::DataObject abspath(iris::Arguments& args, RenderContext* ctx);

    iris::DataObject loadPage(iris::Arguments& args, RenderContext* ctx);
    iris::DataObject loadJson(iris::Arguments& args, RenderContext* ctx);
    iris::DataObject render(iris::Arguments& args);

    void clear();
};

}
