#include "violet/parsing/markdown/ParseAPI.hpp"

#include "violet/parsing/markdown/MetaNodes.hpp"
#include "violet/util/LockStreamPos.hpp"

namespace violet {

void Markdown::parseTemplate(
    std::stringstream& in,
    DOMTree* out,
    DocumentContext& ctx
) {
    prepareStream(in, out, true);
    std::stringstream ss;
    ss << "\n";
    char ch;
    while (in >> std::noskipws >> ch) {
        // Inside raw HTML blocks, we still try to identify HTML comments
        if (ch == '<' && in.peek() == '!' && parseHtmlComment(in, out, ctx)) {
            // Force `\n`s consumed by parseHtmlComment into the raw HTML
            in.seekg(size_t(in.tellg()) - 1);
            if (in.tellg() > 0 && in.get() == '\n') {
                ss << "\n";
            }
            // Prevent breaking the block into two if a comment is involved
            if (!prepareStream(in, out, false)) {
                break;
            }
            continue;
        }
        ss << ch;
        if (ch == '\n') {
            LockStreamPos lock(in);

            // If we have a newline, we conditionally break. We first prepare the stream to see if we have broken out of
            // the parent. This avoids contamination across bullets
            if (!prepareStream(in, out, false)) {
                break;
            }

            // If the stream prep worked, we check if the next item is a space or a tab (tab checks are not done broadly
            // enough at this time, but it really should be checked more).
            // If it isn't, and it isn't any of the template or HTML markers, we consider the template complete
            if (
                in.peek() != ' '
                && in.peek() != '\t'
                && in.peek() != '<'
                && in.peek() != '{'
            ) {
                break;
            }

            lock.commit();
        }
    }

    auto node = new TemplateNode();
    out->addChild(
        node
    );

    node->addChild(
        new ContentNode(ss.str())
    );
}

}
