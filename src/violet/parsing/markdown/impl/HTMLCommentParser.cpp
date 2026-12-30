#include "violet/util/LockStreamPos.hpp"
#include <violet/parsing/markdown/ParseAPI.hpp>

bool violet::Markdown::parseHtmlComment(
    std::stringstream& in,
    DOMTree* out,
    DocumentContext&
) {
    thread_local std::array<char, 2> trailBuff;
    prepareStream(in, out, false);
    if (in.peek() != '<' && in.peek() != '!') {
        [[unlikely]]
        throw std::runtime_error(
            std::format(
                "Developer error: parseHtmlComment expected < or !, but got '{}'. This is a bug in violet, please "
                "open a bug report on codeberg.",
                in.peek()
            )
        );
    }
    if (in.peek() == '<') {
        in.ignore();
    }
    if (in.peek() == '!') {
        char ch;
        auto pos = in.tellg();
        // Possible HTML comment
        LockStreamPos lock(in);
        in.ignore(); // consume !

        auto read = in.readsome(trailBuff.data(), trailBuff.size());

        if (read == trailBuff.size() && std::string_view { trailBuff } == "--") {
            // We have a comment. Find the end
            while (in >> ch) {
                if (ch == '-') {
                    auto pos = in.tellg();
                    auto read = in.readsome(trailBuff.data(), trailBuff.size());

                    if (read == trailBuff.size() && std::string_view { trailBuff } == "->") {
                        goto validHtmlComment;
                    }

                    // Invalid comment, revert in case this is a technically malformed comment
                    in.seekg(pos);
                }
            }
            throw SyntaxError(
                "Unclosed HTML comment",
                pos
            );
        validHtmlComment:
            lock.commit();

            while (in.peek() == ' ') {
                in.ignore();
            }
            if (in.peek() == '\n') {
                in.ignore();
            }

            return true;
        }
    }
    // This will only ever be hit when this function is called via paragraph parsing. When called as a major mode node,
    // this is unreachable
    [[unlikely]]
    return false;
}
