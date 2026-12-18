#pragma once

#include "iris/data/DataObject.hpp"
#include "iris/data/DataPointer.hpp"
#include "violet/generate/templates/ext/SafeCastEnum.hpp"

namespace violet {

enum class SortMethod {
    Start, // Special: used for range checks. Will disappear after C++26. DO NOT EXPOSE!
    ByCreationDate,
    ByLastModifiedDate,
    ByTitle,
    End // Special: same as start. Will disappear after C++26. DO NOT EXPOSE!
};

enum class SortDirection {
    Start, // Special: used for range checks. Will disappear after C++26. DO NOT EXPOSE!
    Ascending,
    Descending,
    End // Special: same as start. Will disappear after C++26. DO NOT EXPOSE!
};

// TODO: rename
struct SortKey {
    iris::DataPointer key;
    SortDirection dir = SortDirection::Descending;

    SortKey(const std::string& src) : key(src) {}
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
};

}
