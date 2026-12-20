#pragma once

#include "iris/data/DataObject.hpp"
#include "iris/data/DataPointer.hpp"
#include "iris/exceptions.hpp"
#include "violet/conf/Frontmatter.hpp"
#include "violet/generate/templates/ext/SafeCastEnum.hpp"
#include <compare>
#include <functional>

namespace violet {

enum class SortDirection {
    Start, // Special: used for range checks. Will disappear after C++26. DO NOT EXPOSE!
    Ascending,
    Descending,
    End // Special: same as start. Will disappear after C++26. DO NOT EXPOSE!
};

struct SortKey {
    iris::DataPointer key;
    SortDirection dir = SortDirection::Descending;

    SortKey(const char* src);
    SortKey(const std::string& src);

    SortKey(const iris::DataObject& obj);

    operator iris::DataObject();

    // TODO: test to make sure this isn't ill-formed (should be doable with `.size()`, based on the exciting way the bad
    // AoC Vec2 operator< fucked over the size but not the iterator)
    std::strong_ordering operator<=>(const SortKey& other) const;

    static std::vector<SortKey> decodeSortKey(const iris::DataObject& src);
};
using SortMethod = std::vector<SortKey>;

inline static const SortMethod DefaultSortByTitle {
    SortMethod { "title" }
};

extern std::function<bool(const Frontmatter& a, const Frontmatter& b)> synthesizeFrontmatterSort(
    const SortMethod& sortMethod
);
extern std::function<bool(const Frontmatter* a, const Frontmatter* b)> synthesizeFrontmatterPtrSort(
    const SortMethod& sortMethod
);

}
