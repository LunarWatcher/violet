#include "TreePagesData.hpp"
#include "violet/algorithm/SortMethod.hpp"

namespace violet {

iris::DataObject TreePagesData::convert(
    const SortMethod& leafSort,
    const SortMethod& folderSort
) {
    std::vector<TreePagesData> rawFlatSubfolders;

    std::sort(items.begin(), items.end(), synthesizeFrontmatterSort(leafSort));
    auto folderSortFunc = synthesizeFrontmatterSort(folderSort);

    rawFlatSubfolders.reserve(subfolders.size());
    for (const auto& [_, v] : subfolders) {
        rawFlatSubfolders.push_back(v);
    }

    std::sort(
        rawFlatSubfolders.begin(),
        rawFlatSubfolders.end(),
        [&](const TreePagesData& a, const TreePagesData& b) -> bool {
            if (!a.index && !b.index) {
                return a.folder_name < b.folder_name;
            } else if (!a.index || !b.index) {
                return a.index.has_value();
            }
            return folderSortFunc(*a.index, *b.index);
        }
    );

    std::vector<iris::DataObject> flatSubfolders;
    flatSubfolders.reserve(rawFlatSubfolders.size());

    for (auto& it : rawFlatSubfolders) {
        flatSubfolders.push_back(it.convert(leafSort, folderSort));
    }
    
    return iris::Object {
        {"folder_name", folder_name},
        {"items", items},
        {"subfolders", flatSubfolders},
        {"index", index.has_value() ? iris::DataObject(*index) : iris::DataObject(nullptr) }
    };
}


}
