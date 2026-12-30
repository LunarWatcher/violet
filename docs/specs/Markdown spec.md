---
---
# Markdown spec

{{ page.table_of_contents }}

This document describes the currently implemented features of markdown, any extensions added by violet, and any limitations of the parser. This can also serve as an intro to markdown, but only Violet's specific flavour.

## Short version

The spec is a combination of the proper markdown RFC, for obvious reasons, GitHub-flavoured extensions, and out of necessity, extensions for iris, the templating library.

It's deeply unclear to me what to best describe as the actual source of the markdown features, since many implementations have borrowed from each other, while other implementations have done the same thing in wildly different ways. Aside the iris extensions, the markdown is meant to feel like common sense coming from most of the major platforms that feature markdown.


## Core concepts

This section describes the idea behind the parser.

### Strictness

The parser tries to be lenient where possible, but due to implementation reasons, is aggressive in how certain bits of syntax are enforced.

The leniency is designed to be intentional. If something is lax, it must be intentionally implemented. This means that there are many things that may normally be technically accepted in other markdown flavours that is simply invalid.

For example, attempting to create an `h7` is a syntax error rather than a silent conversion to a paragraph. If you try to use special syntax and those are not valid, and not within the list of exceptions, you get an error message.

In the longer term, this will include an explicit message showing the context for the error along with the error message. One notable example of this is in error messages. The following is an illegal code block:

````markdown
```immediately after the backticks is where the language would go, but occasionally, a whole
line of text can end up on it, usually due to copypasta errors.

In this parser, that's a syntax error. In other parsers, the line usually just gets gobbled, leading to confusion.
```
````

### Raw HTML and raw templates

> [!note]
>
> This section has examples that only make sense in the source view. If you're on a computer, I strongly suggest opening the devtools to inspect the render examples.

HTML in the markdown doc is not escaped. It's assumed the pages you render are trusted, and that they therefore may contain friendly HTML. To avoid breaking native HTML and introducing extra complexity in the template parsing pipeline, raw HTML is supported.

This also means that, in the event of parser limitations, the parser can be bypassed with raw HTML.

If an HTML block is identified, the rest of the block is NOT parsed as markdown. So, given:

```markdown
<button onclick='alert("hi")'>**Content**</button>
```

You'll see:

> <button onclick='alert("hi")'>**Content**</button>

> [!warning]
>
> Please note the use of the word "block".
> A block is defined roughly as any continuous group of lines each of which either (a) starts with something that looks like an HTML tag, (b) is indented, provided a previous line was an HTML block. Empty lines are not considered enough to break up a block.
> Same goes for templates.

This is considered an HTML block:

> ```markdown
> <div>
>   **content**
> </div>
> ```

and is rendered as

> <div>
>   **content**
> </div>

The content is not explicitly HTML, but the indent identifies it as part of the block. Similarly, sequential lines of HTML are all considered one block even if there is no indent:

> ```markdown
> <div>
> <p>content</p>
> </div>
> ```

> <div>
> <p>content</p>
> </div>

If there is no indent and no HTML indicators, the block breaks. This is a raw HTML block, followed by a markdown paragraph, followed by a raw HTML block:

> ```markdown
> <div>
> **content**
> </div>
> ```

> <div>
> **content**
> </div>

This makes Violet's HTML and template identification very context-dependent, and you can use this to break out of HTML parsing to add fancy syntax without breaking markdown parsing - and without markdown parsing being too aggressively in the way.

#### HTML comments

Standalone HTML comments are an exception to the above. If an HTML comment is identified, it's handled specially by violet's markdown parser.

HTML comments are skipped outright, and are not part of the rendered output. HTML comments have some additional quirks in relation to paragraphs. For context, this is one paragraph:

```markdown
line 1
line 2
```
> line 1
> line 2

While this is two:

```markdown
line 1
<!-- -->
line 2
```
> line 1
> <!-- -->
> line 2

> [!warning]
>
> While these comments technically support trailing content, meaning content after the `-->` on the same line, this is generally discouraged, as it has a lot of edge-cases. This will be improved in the future, but until then, letting comments be standalone is strongly recommended.

#### Inline templates and HTML

Inline templates and HTML, that means HTML and templates within a paragraph, are handled somewhat differently.

* HTML is not handled separately (except comments). Paragraphs with HTML inside are subject to markdown parsing. This means that any markdown elements need to be escaped if you mix HTML inside a paragraph, and then mix markdown characters illegally within parts of it.
* Templates are identified and inserted literally. Text inside `{{ templates }}` or `{% templates %}` are inserted literally, so content inside skips markdown parsing

Inline HTML may be skipped in the future, and this will be denoted as a breaking change in the changelog. However, this will require an HTML parser that violet does not currently have.

#### Escaping templates

If you start a line with {, it will be identified as a template, even if it isn't. You must therefore escape `{` if it's at the start of a line:

> ```markdown
> \{ this avoids template identification
> { this line is treated as a raw template, and is therefore not in a paragraph element
>
> Brackets anywhere else do not need escaping: { 
> ```
> > \{ this avoids template identification
> > { this line is treated as a raw template, and is therefore not in a paragraph element
> >
> > Brackets anywhere else do not need escaping: { 

See also the section on [escaping syntax elements](#escaping-syntax-elements)

#### Tangent: HTML semantics

Violet's markdown parser has no understanding of HTML and templating semantics. In theory, violet *could* parse the HTML to identify content nodes that it could them parse, but this would require an HTML parser as well, and that's a *lot* more involved.

As a consequence, violet doesn't parse markdown in HTML in part as a feature, and in part because it can't.

### UTF-8 or ascii input is required

C++ has very limited facilities in place for dealing with varied charsets. Much of the parser relies on ascii codepoints being stable in UTF-8. If your files are not ascii or UTF-8, they will likely fail to parse in all kinds of exotic ways. 

## Headers

Headers are implemented in the same way headers are elsewhere:
```markdown
# H1
## H2
### H3
#### H4
##### H5
###### H6
```

Trailing `#`s are not supported, and are rendered verbatim as text.

IDs are generated by lower-casing characters, only keeping non-latin letters and numbers (and - and \_), and replacing spaces with `-`. In the event of duplicate IDs, disambiguation is done with `-{number}`. For example, given
```markdown
## C
## C++
## C#
```

The three IDs generated would be (in order)
* `c`
* `c-1`
* `c-2`

Similarly, in the event of the entire ID decaying to nothing, numbers become the sole tiebreakers
```markdown
# æøå
```
gets the id `1`. Note that this acts weirdly when spaces are involved. For example, given
```markdown
# 여우는 예뻐요
```
The ID decays to `-`, which is technically valid, though not useful.

A better solution would be nice here, but is likely too complex to implement.

Explicitly specifying IDs is not supported in the syntax. you can get around this with raw HTML.

### `---` and `===` headers are not supported

In other markdown flavours, the following can also declare headers:

```
Header
------

Header
======
```

This is not supported by violet, because parsing it sucks and the syntax is ugly as fuck. Use the standard `#` header style instead.

Also note that in the above example, the first header using `---` will actually be rendered as a horizontal rule. See [horizontal rules](#horizontal-rules)

## Bold and italics

Bold and italics are implemented using the classic stars:

* `*italic*` *italic*
* `**bold**` **bold**
* `***bold italic***` ***bold italic***

However, due to limitations in the parser, bold italics cannot be mixed. This is because the following two bits of markdown render in two completely different ways, and determining the structure turned out to be really fucking hard:

* `***bold italic* just bold**`
* `***bold italic** just italic*`

In v1, this is not going to be supported. However, you can bypass this with some extra spaces. This is perfectly valid:

> ```markdown
> ** *bold italic* just bold**
> * **bold italic** just italic*
> ```
> ** *bold italic* just bold**
> * **bold italic** just italic*

Supporting mixed emphasis with three opens is a goal eventually, but not right now. The space variants will always be supported.

## Strike and del

Striking out text is implemented with `~~strike~~` (~~strike~~). This is rendered as `<s>strike</s>`.

If you need to use `<del>` specifically (which has a slightly different [semantic meaning in HTML](https://developer.mozilla.org/en-US/docs/Web/HTML/Reference/Elements/del)), this is also implemented as markdown (added in 0.17.0). Use `~~~del~~~` (~~~del~~~) to get `<del>strike</del>`.

## Footnotes

Footnotes use this fairly standard syntax:

```markdown
Text[^ref]

[^ref]: This is a footnote
```

> Text[^ref]

[^ref]: This is a footnote

There are no restrictions on what the ref can be, but the standard convention is to use numbers. The numbers themselves are not respected in the output, as the footnotes are numbered by order of appearance.

The footnotes are appended to the end of the document, and only use an inline link.

Like lists, footnote continuations are indented by two lines. If you want to include code in a footnote, for example, you can do it like this:
````markdown
Text[^footnote-example-2]

[^footnote-example-2]: This is a line of text

  ```cpp
  int main() {
      std::cout << "This is a C++ codeblock in a footnote" << std::endl;
  }
  ```
````

> Text[^footnote-example-2]

[^footnote-example-2]: This is a line of text

  ```cpp
  int main() {
      std::cout << "This is a C++ codeblock in a footnote" << std::endl;
  }
  ```
  

The references can also be reused. This line, for example, invokes `[^ref]`[^ref]

## Inline code and code blocks

Inline code is indicated with backticks:
```markdown
`this is inline code`
```

And code blocks are implemented as the fairly popular code fences:
````markdown
```optional-language
content
```
````

**Space-indented code blocks are not supported**. Only code fences are allowed.

Like in other parsers, increasing the number of backticks is required to escape backticks within the content. For example, in the previous code block that contains the markup for a codeblock, four backticks were used in the outer block:
`````markdown
````markdown
```optional-language
content
```
````
`````

Similarly, that block used 5 backticks in the outer block.

This same logic also applies to inline code, but inline code is more limited. Similarly to bold italics, it has no way to disambiguate that 
````markdown
```code` more content``
````

is in fact just a two-backtick inline code. Additionally, three-backtick inline code at the start of a line is currently misidentified as a code block. You can get around this by prefixing the line with a space, though I would advise you to stick to one backtick since three is redundant the vast majority of the time. This will probably be fixed at some point.

### Language rendering

Languages are rendered in HTML as a highlightjs-compatible class:
```html
<pre><code class="language-markdown">... content</code></pre>
```

No further rendering is done, as implementing arbitrary language parsing is a whole different beast, and not worth the effort when plenty of equivalent web-based implementations already exists. It's required that the implementing site sources highlightjs or equivalent manually, and loads the relevant languages for the code blocks to highlight. Violet's role is just in propagating the language information.

This also means that the supported languages and their names depends on what your syntax highlighter of choice supports and uses.

## Tables

Tables are not implemented at this time. They'll require a fair few changes internally to be implementable while also supporting markdown content, and will likely end up being a mostly novel implementation, or just GFM-like. GFM tables have multiple annoyances that make me somewhat hesitant to directly use the GFM markup, particularly in dealing with multiline cells and merged cells, both vertically and horizontally. Part of me suspects tables are just  better implemented in HTML, since HTML can actually describe the table properly. That is also the only solution for rendering tables for now.


## Lists

Lists are identical to the vast majority of flavours, but are much more strict on indent.

Each level of the list is indented by precisely two spaces. Similarly, content continuations are indented with exactly two spaces:

```markdown
* Unordered list
  with a single paragraph spread across two lines
* Bullet

  with two paragraphs
* Bullet
  * With sub-bullet
    1. with sub-numbered list
```

> [!note]
>
> List items currently always render with `<li><p></p></li>`, even if there's just one line/paragraph in the source markdown.

### Checklists

```markdown
- [ ] Unchecked list item
  - [ ] Nested list item
- [x] Checked list item
```

> - [ ] Unchecked list item
>   - [ ] Nested list item
> - [x] Checked list item

## Blockquotes

Blockquotes are implemented with `>`
````markdown
> this is a blockquote
> ```
> this is a code block in a blockquote
> ```
>
> > This is a quote in a quote
````

A single line without a > is enough to terminate a quote:

```markdown
> This is a quote
> > This is a nested quote

> This is a separate quote
>
> This is a continuation line
```

> This is a quote
> > This is a nested quote

> This is a separate quote
>
> This is a continuation line

### Callouts

Callouts are also supported. All the GitHub types are supported, as well as the extra `info` callout type. Note that these are strictly typed, and using an invalid callout type is a compile error.
```markdown
> [!note]
> Content

> [!info]
> Content

> [!tip]
> Content

> [!important]
> Content

> [!warning]
> Content

> [!caution]
> Content
```

This is how they appear with the default theme:

> [!note]
> Content

> [!info]
> Content

> [!tip]
> Content

> [!important]
> Content

> [!warning]
> Content

> [!caution]
> Content

Note that unlike other implementations, all the parser does is provide a callout type and a callout title paragraph object. The styling has to be manually implemented.


## Links

All three standard link formats are implemented, as well as angle bracket links[^angle-bracket-strictness]:

```markdown
# Named links
[link text](https://example.com/inline)

## Escaped links (new in 0.17.0)
[link text](<https://example.com/inline-escaped(>)

# Reference links
[link text][link-ref]

[link-ref]

## Reference link definition
[link-ref]: https://example.com/ref

## Angle bracket links (new in 0.12.0)
<https://example.com/angle-brackets>
```

Rendered (excl. headers):

> [link text](https://example.com/inline)
>
> [link text](<https://example.com/inline-escaped(>)
>
> [link text][link-ref]
>
> [link-ref]
>
> <https://example.com/angle-brackets>

[link-ref]: https://example.com/

[^angle-bracket-strictness]: Angle bracket links are less strict than most of the other markdown features, largely because brackets can and do appear in many other contexts that are too complex to parse. `<` can notably signal HTML, or be used as a standard expression. `<` is not auto-escaped in any context still, and requires manual escaping to show on the page as `<`, and this avoids breaking HTML.

  The consequence of this is that `<https://some url\n` (where `\n` is a newline) is rendered as a literal `<https://some url`, which may be interpreted as an invalid HTML tag by the browser. This may or may not break the rest of the paragraph. Use this format with care.

### Literal links

Links literally included in the text are not currently rendered. Doing so may or may not be implemented in the future. This is because implementing inline links would require markup to override the automatic link detection, which itself can result in extra requirements for URL encoding certain links to retain expected behaviour, which is annoying to implement.

Instead, use the standard link format, or angle bracket links:

```markdown
[https://example.com](https://example.com)
<https://example.com>
```

Rendered:

> [https://example.com](https://example.com)
>
> <https://example.com>

### Escaped links

EScaped links are a specialization of the `[]()` format where the parentheses include `<>` in them:

```markdown
[text](<url>)
```

This format allows for more flexible use of URLs that would otherwise be interpreted as markdown. For example, if you have a URL containing balanced parentheses, this is fine in standard named links:

```markdown
[text](https://en.wikipedia.org/wiki/Violet_(color))
```

Rendered:
> [text](https://en.wikipedia.org/wiki/Violet_(color))

If, however, you have a URL that only contains one `(`, or for example contains a `)` without a corresponding `(`, this is an invalid named URL. These are, however, valid escaped links:

```markdown
[text](<https://example.com/((((>)
```

Rendered:
> [text](<https://example.com/((((>)

Without escaped links in cases where balance isn't maintained in the URL, you'll get an error to this effect:

````
22:35:52.002 | error    | ErrorHandling.cpp:13     | Error: Unclosed URL. Hint: if your URL contains unbalanced parentheses and it's meant to be unbalanced, use an escaped link (`[text](<https://en.wikipedia.org/wiki/Violet_(color>)`). Otherwise, make sure you actually closed this URL correctly.
Location:
  [text](<https://example.com/((((>)
  ```
  
  sauce: [text](https://example.com/((((>)
  ~~~~~~~~~~~~~~^
  
  Rendered:
Site generation failed. See error log
````

## Images

Standard image syntax is supported, with the same features as standard links:

```markdown
# Without link
![alt text](https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png)
# With link
[![alt text](https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png)](https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png)
# With references
[![alt text][eepyfox]][eepyfox]
[eepyfox]:  https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png

# Escaped
![alt text](<https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png>)

```

Rendered:

> Without link: ![alt text](https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png)

> With link: [![alt text](https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png)](https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png)


> With references: [![alt text][eepyfox]][eepyfox]

[eepyfox]:  https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png

> Escaped: ![alt text](<https://codeberg.org/LunarWatcher/dotfiles/raw/branch/master/assets/eepyfox.png>)

## Horizontal rules

The standard markdown `---` is used to create horizontal rules (rendered as `<hr/>`).

Note that for parsing reasons, `---` with text immediately on the line before it does not produce a header, but produces a paragraph with a horizontal rule after it.

Example:
```
This is a paragraph

---

This is another paragraph

This is a pretend header
------------------------
```

Rendered:
> This is a paragraph
>
> ---
>
> This is another paragraph
>
> This is a pretend header
> ------------------------

## Escaping syntax elements

Syntax elements **in text** are escaped with `\`. Code blocks do not support escaping in the same way. 

### In text

As mentioned, syntax elements in text are escaped with `\`. This only has a effect on a few characters, listed below. If not escaping a syntax element, the `\` has no effect. For example, typing `\n` results in the literal text \n being showed, instead of just "n". This means you don't have to escape your backslashes when used before most standard letters.

The characters that are affected are either rendered literally, meaning the character is just inserted into the resulting text, or is rendered as HTML-escaped text. (i.e. `&gt;` instead of the literal `>` character). The visible and copied output is still identical.

**Rendered literally:**

* `*` (`\*\*text\*\*`: \*\*text\*\*)
* `\` (`\\`: \\)
* `_` (`\_`: \_)
* `~` (`\~`: \~)
* `[`, `]` (`\[brackets\]`: \[brackets\])
* `(`, `)` (no preview: has no functional effect outside links)
* `` ` `` (`` \` ``: \`)

**HTML-escaped:**

* `{`, `}` (`\{\{ page.table\_of\_contents \}\}`: \{\{ page.table\_of\_contents \}\})
  * Very useful to escape if you ever have anything outside code that could be misinterpreted for a template
* `<`, `>` (`\<div\>`: \<div\>)

### In code blocks

The only real use-cases for escaping elements in a code block is if you're using backticks inside a codeblock. The way to get around this is to add more backticks to the fence.

`````markdown
Inline: ``code with extra ` backtick``

Inline: ``code with trailing backtick (NOTE: the space after the backtick is loadbearing): ` ``

Code block:
````markdown
```markdown
This shows a code block in a codeblock
```
````
`````

> Inline: ``code with extra ` backtick``
> 
> Inline: ``code with trailing backtick (NOTE: the space after the backtick is loadbearing): ` ``
>
> Code block:
> ````markdown
> ```markdown
> This shows a code block in a codeblock
> ```
> ````

There is no limit on the maximum number of backticks. Full code blocks require a minimum of 3, but if you ever end up with a risk of a mismatch, I recommend using `{number of backticks inside the block} + 1`. The outer fence MUST always have more backticks than the number of sequential inner backticks. Otherwise, it'll be parsed to an invalid code block

