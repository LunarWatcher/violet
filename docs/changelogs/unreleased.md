---
{
    "title": "Unreleased changes",
    "type": "changelog",
    "hidden": true
}
---

## Changed

* `listPages`, `treePages`, and `listPagesPaginated`: `sortMethod` now supports a series of pipe arguments that modify the sort
  * `sortMethod` may now be a string, identifying a dot-separated key within the frontmatter object. For example, `listPages(".", "data.field")` sorts pages by the value in `data.field`.
  * The builtin `violet.sort.*` fields will remain supported (and remains recommended for builtin fields), and the existing sort methods are unchanged.
    * Potentially (but almost certainly not for real-world uses) breaking: The constants themselves are now strings instead of ints. If you have cursed code that passes ints directly to any of the methods listed, or otherwise relies on these to have a specific value, that code is now broken.
  * The fallback sort has not changed. Even with custom sorts, the filename is used as a fallback if all else fails.
  * This initial version only allows sort direction changes. Expanding into multi-key sorting will be a future release.
* BREAKING: Paginated page lists now correctly prioritize the date field over the title field when dates are missing in some fields
  * TL;DR: given two posts where the title of post A sorts before the title of post B, but post B has a date and post A does not, post B will now always sort before post A.

    Prior to this change, titles took priority over dates when a post was missing a title.

