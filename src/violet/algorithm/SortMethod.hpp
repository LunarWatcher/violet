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

    SortKey(const char* src) : SortKey(std::string(src)) {}
    SortKey(const std::string& src) : key(src), dir(
        src == "title" ? SortDirection::Ascending : SortDirection::Descending
    ) {}

    SortKey(const iris::DataObject& obj) :
        key(
            obj.at("key").get<iris::String>()
        ),
        dir(
            safeCastEnum<SortDirection>(
                obj.at("dir").get<iris::Int>()
            )
            .or_else([]() -> std::optional<SortDirection> {
                [[unlikely]]
                throw std::runtime_error(
                    "Bad deserialization of sort direction. This only happens if the data type was tampered with"
                );
            })
            .value()
        ) {}

    operator iris::DataObject() {
        iris::Object obj;
        obj["key"] = key.join();
        obj["dir"] = static_cast<int>(dir);
        return obj;
    }

    // TODO: test to make sure this isn't ill-formed (should be doable with `.size()`, based on the exciting way the bad
    // AoC Vec2 operator< fucked over the size but not the iterator)
    std::strong_ordering operator<=>(const SortKey& other) const {
        auto i = (this->key.path <=> other.key.path);
        if (i == 0) {
            i = (this->dir <=> other.dir);
        }
        return i;
    }
};
using SortMethod = std::vector<SortKey>;

inline static const SortMethod DefaultSortByTitle {
    SortMethod { "title" }
};

inline std::function<bool(
    const Frontmatter& a,
    const Frontmatter& b
)> synthesizeFrontmatterSort(
    const SortMethod& sortMethod
) {
    return [sortMethod](const Frontmatter& a, const Frontmatter& b) -> bool {

        for (auto& method : sortMethod) {

            auto fieldA = a.get(method.key);
            auto fieldB = b.get(method.key);
            if (fieldA == nullptr || fieldB == nullptr) {
                return fieldA != nullptr;
            } else if (fieldA.type() != fieldB.type()) {
                throw iris::CallbackError(
                    std::format("Type mismatch in field {}", method.key.join())
                );
            }

            if (fieldA == fieldB) {
                continue;
            }

            if (method.dir == SortDirection::Ascending) {
                return fieldA < fieldB;
            } else if (method.dir == SortDirection::Descending) {
                return fieldA > fieldB;
            } else {
                std::unreachable();
            }
        }

        return a.internalPath > b.internalPath;
    };
}

inline std::function<bool(
    const Frontmatter* a,
    const Frontmatter* b
)> synthesizeFrontmatterPtrSort(
    const SortMethod& sortMethod
) {
    auto impl = synthesizeFrontmatterSort(sortMethod);
    return [impl](const Frontmatter* a, const Frontmatter* b) -> bool {
        return impl(*a, *b);
    };
}


}
