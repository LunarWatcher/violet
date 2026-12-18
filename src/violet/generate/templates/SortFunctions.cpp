#include "SortFunctions.hpp"
#include "iris/exceptions.hpp"
#include "violet/algorithm/SortMethod.hpp"
#include "IrisManager.hpp"

namespace violet {

SortFunctions::SortFunctions(IrisManager& man) {
    man.getEnv().add_callback("SortBy", [this](iris::Arguments& args) -> iris::DataObject {
        return this->SortBy(args);
    });
    man.getEnv().add_callback("SortDirAsc", 1, [this](iris::Arguments& args) -> iris::DataObject {
        return this->SortDirAsc(args);
    });
    man.getEnv().add_callback("SortDirDesc", 1, [this](iris::Arguments& args) -> iris::DataObject {
        return this->SortDirDesc(args);
    });
}

iris::DataObject SortFunctions::SortBy(iris::Arguments& args) {
    if (args.size() >= 1) {
        throw iris::CallbackError(
            "SortBy currently allows 0 parameters. In the future, it will allow 1 (chained sort pipe calls) "
            "to allow multi-key sort, but this is not yet implemented."
        );
    }
    return iris::Array {
        SortKey {
            args.at(0)->get<std::string>()
        }
    };
}

// TODO; I'm not entirely convinced that this is better than raw object access and then validating at sort time.
iris::DataObject SortFunctions::SortDirAsc(iris::Arguments& args) {
    auto arr = args.at(0)->get<iris::Array>();
    if (arr.empty()) {
        throw iris::CallbackError(
            "SortDirAsc may not be the first function call in a sort descriptor."
        );
    }
    SortKey tmp = *args.back();
    tmp.dir = SortDirection::Ascending;

    arr.back() = tmp;
    return arr;
}

iris::DataObject SortFunctions::SortDirDesc(iris::Arguments& args) {
    auto arr = args.at(0)->get<iris::Array>();
    if (arr.empty()) {
        throw iris::CallbackError(
            "SortDirDesc may not be the first function call in a sort descriptor."
        );
    }
    SortKey tmp = *args.back();
    tmp.dir = SortDirection::Descending;

    arr.back() = tmp;
    return arr;
}

}
