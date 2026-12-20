---
{
    "title": "File operation functions"
}
---
# File operation functions

{{ page.table_of_contents }}

## Sort methods

This section describes the sort functions used to describe arbitrary sort methods.

### Base syntax

Simply passing `"field_name"` (or one of the `violet.sort.*` constants) to any method requiring a sort method invokes default sort of that field.

The `violet.sort.*` constants may also correspond to non-standard default sorts, for example in how `by_last_modified_date` first sorts by `last_modified` and then by `date`, even though it technically only corresponds to one field.

### Defaults

The default sort direction is descending. All new fields will have the same default. This is with the excption of the default sort for `"title"`. `"title"` default sorts ascending instead, to avoid breaking sites that rely on this being the default.

### Extended syntax

`base syntax | ModifyingFunction`

Where `base syntax` is either a string or one of the `violet.sort.*` constants, and `ModifyingFunctions` is one of the functions described in this section.

In iris, the `|` syntax is syntactic sugar for invoking a function. The functions used for assembling a sort method are described in the next section.

### Functions

#### `SortBy`

Can be used to explicitly define a key, or in the future, define extra sort keys. Will currently throw if `SortBy` is used twice. 

When used on the first key in a sort definition, using SortBy is redundant, but not illegal. As an example, both these calls are identical:

```jinja
{{ listPages(".", violet.sort.by_creation_date) }}
{{ listPages(".", SortBy(violet.sort.by_creation_date)) }}
```

#### `SortDirAsc`

Overrides the sort direction to be ascending.

Example:
```jinja
{{ listPages(".", violet.sort.by_creation_date | SortDirAsc) }}
```

#### `SortDirDesc`

Overrides the sort direction to be descending. This is the default for most sorts, and is often redundant, but still provided for easy readability. Using it even if it is technically redundant is still recommended, as the default sort may be subject to change in the future.

```jinja
{{ listPages(".", violet.sort.by_creation_date | SortDirDesc) }}
```

## `render(frontmatterRef)`

*Added in 0.9.0*

This function is used to render content in other files. To render content in the current file, the correct method is to use `{% include "content" %}`.

The output varies by what filetype the frontmatter is for:

* Markdown files: Processed HTML
* Everything else: raw text content

The frontmatter must never be built by hand, but rather be the `page` object for the page currently being rendered, or be a page object associated with one of the file iteration functions `listPages`, `treePages`, etc.; the list functions are declared on this page

### Arguments

#### `frontmatterRef`

The frontmatter object to render.

### Return value

```json
{
    "content": "The rendered or literal content of the associated file"
}
```

The return value is an object to allow for future expansions (notably, a generated `.summary`)


## `listPages(location[, sortMethod])`

This function recursively lists pages from the provided `location`. The return value is a flat list of frontmatters (see [the frontmatter schema spec](/schemas/Frontmatter.md)).

### Arguments

#### `location`

A location relative to the provided `object`. For example:

* `listPages("/")`: Lists pages relative to the site root. Useful for listing out the entire site
* `listPages(".")`: Lists pages relative to the folder the current page being rendered. Useful if you only care about subtrees from a given page
* `listPages("/some/specific/folder")`: lists the content of a specific folder. Can be useful for certain manual lists.

#### `sortMethod`

Defaults to `violet.sort.by_title`.

Must be a string corresponding to a key in the [page object](/schemas/page.md), or a compound object created by using sort method calls. See [the section on sort methods](#sort-methods) for more information.

## `treePages(location[, sortMethod[, leafSortMethod]])`

Similar to `listPages`, but returns an object in the following format:
```json
{
    "folder_name": "folder_name",
    "items": [ { ...frontmatter } ],
    "subfolders": [
        {
            "folder_name": "subfolder",
            "items": [ { ...frontmatter }],
            "subfolders": [ ... ]
        },
        { ... }
    ],
    "index": { ... optional frontmatter },
}
```

Where:
* `folder_name` is a string with the folder name, or null of treePages was run in the site root.
  * The site root folder name is always excluded, because it's assumed that all sites have an index, while that isn't guaranteed for subfolders within a site. Additionally, due to worktrees or just internal folder name prefs, there's no guarantee that the folder name for the site is going to be stable or even public.
* `items` is an array of the pages for the provided context, with the exception of `index.html` (index.md/README.md)
* `subfolders` is an array of subfolders in the provided context. The values are more of the same object currently being described
* `index`: `index.md`/`README.md`'s frontmatter, or null if the section doesn't have an index file.

This function can be used when hierarchy is important.

### Arguments

#### `location`

Where to list. May be a relative path or an absolute path

* `treePages("/")`: Lists pages relative to the site root. Useful for listing out the entire site
* `treePages(".")`: Lists pages relative to the folder the current page is in. Useful if you only care about subtrees from a given page
* `treePages("/some/specific/folder")`: lists the content of a specific folder. Can be useful for certain manual lists.

#### `sortMethod`

Defaults to `violet.sort.by_title`.

Must be a string corresponding to a key in the [page object](/schemas/page.md), or a compound object created by using sort method calls. See [the section on sort methods](#sort-methods) for more information.

This defines the sort method for the pages. If `leafSortMethod` is also supplied, this specifies how to sort the group nodes (folders).

**Note:** The data objects for pages and folders are separated in the data object, so no sorting method allows interchangeably mixing folder trees and individual files.

#### `leafSortMethod` (enum constant: `violet.sort`)

Defaults to `sortMethod`.

This sort method specifies how to sort the leaf items, i.e. non-README files.

Must be a string corresponding to a key in the [page object](/schemas/page.md), or a compound object created by using sort method calls. See [the section on sort methods](#sort-methods) for more information.

## `listPagesByTaxonomy(taxonomy, value)`

Equivalent to `listPages`, but scoped to a provided `taxonomy` with a `value`

For example, given the frontmatter
```markdown
---
{
    "taxonomies": {
        "tags": ["tag"]
    }
}
---
```

The following code:
```markdown
{{ listPagesByTaxonomy("series", "Series 1") }}
```

Will list the pages with the series `"Series 1"`.

Note that the taxonomy functionality is underdeveloped at this time, and this has little use outside clear article relationships. This function is primarily intended for use with the `series` and similarly scoped taxonomies, and not tags. See [Taxonomies](/Taxonomies.md) for more info.

## `paginatedUrl(base_url, page_number)`

Given a paginated URL prefix, this function returns the paginated URL for page `page_number`.

Example:
```markdown
Only valid in a paginated page list:
{{ paginatedUrl(listing.base_path, 69) }}

Valid anywhere:
{{ paginatedUrl("/blog/posts", 69) }}
```

Output:

> Only valid in a paginated page list: current/path/page/69/
>
> Valid anywhere: /blog/posts/page/69

Standard practice in URLs is to chain it with `abspath()`
```html
<a href="{{ abspath(paginatedUrl(listing.base_path, 69)) }}>Text</a>"
```

## `listPagesPaginated(location, sortMethod[, pageSize[, pageNumber]])`

Equivalent to `listPages`, but returns up to `pageSize` entries at page `pageNumber`, as determined by the `sortMethod`.

Returns an empty list if `pageNumber` exceeds the number of available pages.

### Arguments

#### `location`

Either an absolute path (the path is relative to the site), or a relative patht (the path is relative to the page being rendered).

#### `sortMethod`

Defaults to `violet.sort.by_title`.

Must be a string corresponding to a key in the [page object](/schemas/page.md), or a compound object created by using sort method calls. See [the section on sort methods](#sort-methods) for more information.

#### `pageSize`

The size of each page. Default value: 50

#### `pageNumber`

The page number to load. Default value: 1

## `loadPage(filename_or_path)`

This function is used to load the frontmatter `page` object from a different file. It can be useful if you need to refer to a different page's metadata.

Example use:

```jinja
{% set post = loadPage("/pages/some_page.md") %}

<h3> <a href="{{ abspath( post.url ) }}">{{ post.title }}</a> </h3>
<p>{{ post.summary }}</p>
```

#### `filename_or_path`

A path to the file.

* If the path is absolute: the path is relative to the site root (the folder containing `violet.json`)
* If relative: the path is relative to the page being rendered


## `loadJson(filename_or_path)`

This function is used to load JSON files into variables. Can be useful if you need to contain large amounts of structured data and don't want to do so in iris templates directly.

Example use:

```jinja
With an absolute path (only works relative to the site being generated):
{% set linkCategories = loadJson("/_templates/outlinks/data.json") %}
With a relative path (renders relative to the current page being rendered)
{% set linkCategories = loadJson("data.json") %}
```

If you keep JSON files alongside content, and don't want them to be included in the finished render, use the [exclude property in `violet.json`](/Config.md).

> [!note]
>
> Due to limitations in iris, relative paths are relative to the `page` or `site` object, as there currently is no way to get the current file being rendered. Consequently, there is no way to specify path that's relative to a template name; use an absolute path instead in these cases.

### Arguments



#### `filename_or_path`

A path to the file.

* If the path is absolute: the path is relative to the site root (the folder containing `violet.json`)
* If relative: the path is relative to the page being rendered

## `abspath(path[, translate = true])`

Converts a path to an absolute path. Relative paths are relative to the page being rendered, while absolute paths are treated as relative to the site root.

This SHOULD be used for all non-relative paths, as this function also respects and prepends `prefix`. If you use an absolute path on a site with a `prefix` without using this function, or otherwise prepending `prefix`, the path will render incorrectly.

> [!info]
>
> In the future, when `translate = true`, this function will possibly warn about non-existent URLs in a way similar to the markdown URL warning. This is not implemented at this time, however.

### Arguments

#### `path`

The path to make absolute

#### `translate`

Whether or not to translate `.md` paths. This is set to conditionally true by default; if `%` appears in the provided path, `translate` is true, and false if it doesn't appear. You can override this behaviour by explicitly supplying `true` or `false`.

When true, `path` is additionally URL escaped and potentially altered outright with regard to current URL translation rules. Examples:

* `some folder/Some file.md` -\> `some%20folder/some-file.html`
* `some folder/Some file.png` -\> `some%20folder/Some%20file.png`
