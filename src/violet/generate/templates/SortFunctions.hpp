#pragma once

#include "iris/data/DataObject.hpp"
#include "iris/function_storage.hpp"

namespace violet {

class IrisManager;
class SortFunctions {
private:
public:
    SortFunctions(IrisManager& man);

    // For future compatibility
    iris::DataObject SortBy(iris::Arguments& args);

    iris::DataObject SortDirAsc(iris::Arguments& args);
    iris::DataObject SortDirDesc(iris::Arguments& args);
};

}
