#pragma once

#include "violet/algorithm/SortMethod.hpp"
#include "violet/conf/Frontmatter.hpp"
namespace violet::sort {

extern bool byCreationDate(
    const Frontmatter* a,
    const Frontmatter* b
);
extern bool byLastModifiedDate(
    const Frontmatter* a,
    const Frontmatter* b
);
extern bool byTitle(
    const Frontmatter* a,
    const Frontmatter* b
);

extern bool byCreationDateRef(
    const Frontmatter& a,
    const Frontmatter& b
);
extern bool byLastModifiedDateRef(
    const Frontmatter& a,
    const Frontmatter& b
);
extern bool byTitleRef(
    const Frontmatter& a,
    const Frontmatter& b
);

}
