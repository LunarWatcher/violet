{# expected; 3 4 2 1 5 #}
{% set byModified = listPagesPaginated("/datedContent/", violet.sort.by_last_modified_date) %}
{# expected; 3 4 2 1 5 #}
{% set byModifiedDescExplicit = listPagesPaginated("/datedContent/", violet.sort.by_last_modified_date | SortDirDesc) %}

{# expected; 5 1 2 4 3 #}
{% set byModifiedAsc = listPagesPaginated("/datedContent/", violet.sort.by_last_modified_date | SortDirAsc) %}

\[\[violet-test(byModified):||{{ byModified }}||\]\]
\[\[violet-test(byModifiedDescExplicit):||{{ byModifiedDescExplicit }}||\]\]
\[\[violet-test(byModifiedAsc):||{{ byModifiedAsc }}||\]\]

{# expected; 1 2 3 4 5 #}
{% set byTitle = listPagesPaginated("/datedContent/", violet.sort.by_title) %}
{% set byTitleAscExplicit = listPagesPaginated("/datedContent/", violet.sort.by_title | SortDirAsc) %}

{# expected; 5 4 3 2 1 #}
{% set byTitleDesc = listPagesPaginated("/datedContent/", violet.sort.by_title | SortDirDesc) %}

\[\[violet-test(byTitle):||{{ byTitle }}||\]\]
\[\[violet-test(byTitleAscExplicit):||{{ byTitleAscExplicit }}||\]\]
\[\[violet-test(byTitleDesc):||{{ byTitleDesc }}||\]\]

{# expected; 3 4 1 5 2 #}
{% set byCreated = listPagesPaginated("/datedContent/", violet.sort.by_creation_date) %}

\[\[violet-test(byCreated):||{{ byCreated }}||\]\]

{# expected; 1 2 3 4 5 #}
{% set byCustomFieldDesc = listPagesPaginated("/datedContent/", "data.sort" | SortDirDesc) %}
{# expected; 4 3 2 1 5 #}
{% set byCustomFieldAsc = listPagesPaginated("/datedContent/", "data.sort" | SortDirAsc) %}

\[\[violet-test(byCustomFieldDesc):||{{ byCustomFieldDesc }}||\]\]
\[\[violet-test(byCustomFieldAsc):||{{ byCustomFieldAsc }}||\]\]

