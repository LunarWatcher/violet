#include "SortMethod.hpp"
#include "iris/exceptions.hpp"
#include <cassert>

namespace violet {

SortKey::SortKey(const char* src) : SortKey(std::string(src)) {}

SortKey::SortKey(const std::string& src)
    : key(src), dir(src == "title" ? SortDirection::Ascending : SortDirection::Descending)
{}

SortKey::SortKey(const iris::DataObject& obj)
    : key(obj.at("key").get<iris::String>()),
      dir(
          safeCastEnum<SortDirection>(obj.at("dir").get<iris::Int>())
              .or_else([]() -> std::optional<SortDirection> {
                  [[unlikely]]
                  throw std::runtime_error(
                      "Bad deserialization of sort direction. This only happens if the data type was tampered with"
                  );
              })
              .value()
         )
{}

SortKey::operator iris::DataObject() {
    iris::Object obj;
    obj["key"] = key.join();
    obj["dir"] = static_cast<int>(dir);
    return obj;
}

std::strong_ordering SortKey::operator<=>(const SortKey& other) const {
    auto i = (this->key.path <=> other.key.path);
    if (i == 0) {
        i = (this->dir <=> other.dir);
    }
    return i;
}

std::vector<SortKey> SortKey::decodeSortKey(const iris::DataObject& src) {
    if (src.is_string()) {
        return std::vector<SortKey> {
            SortKey(src.get<iris::String>())
        };
    } else if (src.is_array()) {
        std::vector<SortKey> out;
        const auto& old = src.get<iris::Array>();
        if (old.empty()) {
            throw iris::CallbackError(
                "sortMethod got an empty array. If you did not pass an empty array explicitly "
                "(which is illegal syntax), this is a developer error"
            );
        }
        std::transform(
            old.cbegin(),
            old.cend(),
            std::back_inserter(out),
            [](const auto& dataObject) {
                return SortKey(dataObject);
            }
        );
        return out;
    } else {
        [[unlikely]]
        throw iris::CallbackError(
            std::format(
                "Illegal type passed to sort key: expected string (name of an indexable column) or pipe syntax, "
                "got {}",
                src.type()
            )
        );
    }
}

std::function<bool(const Frontmatter& a, const Frontmatter& b)> synthesizeFrontmatterSort(
    const SortMethod& sortMethod
) {
    return [sortMethod](const Frontmatter& a, const Frontmatter& b) -> bool {
        for (auto& method : sortMethod) {

            auto fieldA = a.get(method.key);
            auto fieldB = b.get(method.key);
            if (fieldA == nullptr || fieldB == nullptr) {
                return fieldA != nullptr;
            } else if (fieldA.type() != fieldB.type()) [[unlikely]] {
                throw iris::CallbackError(std::format("Type mismatch in field {}", method.key.join()));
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

std::function<bool(const Frontmatter* a, const Frontmatter* b)> synthesizeFrontmatterPtrSort(
    const SortMethod& sortMethod
) {
    auto impl = synthesizeFrontmatterSort(sortMethod);
    return [impl](const Frontmatter* a, const Frontmatter* b) -> bool {
        assert(a != nullptr);
        assert(b != nullptr);
        return impl(*a, *b);
    };
}

}
