#include "layout.hpp"
#include "translation.hpp"

namespace py2cpp {

void Layout::leading(std::string_view whitespace) {
    for (const auto character : whitespace) {
        if (character == '\f') {
            prefix_ = {};
        } else {
            ++prefix_.alternate;
            prefix_.visual += character == '\t' ? 8 - prefix_.visual % 8 : 1;
        }
    }
}

int Layout::begin_content() {
    content_ = true;
    const bool continuation = continued_;
    continued_ = false;
    if (parentheses_ != 0 || continuation) {
        return 0;
    }

    const auto inconsistent_tabs = [this] {
        return TranslationError(ErrorKind::indentation, line, "mezcla inconsistente de tabs y espacios");
    };
    const auto top = indents_.back();
    if (prefix_.visual > top.visual) {
        if (prefix_.alternate <= top.alternate) {
            throw inconsistent_tabs();
        }
        indents_.push_back(prefix_);
        return 1;
    }

    int closed = 0;
    while (prefix_.visual < indents_.back().visual) {
        indents_.pop_back();
        ++closed;
    }
    if (prefix_.visual != indents_.back().visual) {
        throw TranslationError(ErrorKind::indentation, line, "la sangría no coincide con un nivel abierto");
    }
    if (prefix_.alternate != indents_.back().alternate) {
        throw inconsistent_tabs();
    }
    return -closed;
}

bool Layout::newline() {
    ++line;
    prefix_ = {};
    continued_ = false;
    if (parentheses_ != 0 || !content_) {
        return false;
    }
    content_ = false;
    return true;
}

void Layout::explicit_continuation() {
    ++line;
    prefix_ = {};
    continued_ = true;
}

void Layout::open_parenthesis() {
    ++parentheses_;
}

void Layout::close_parenthesis() {
    if (parentheses_ > 0) {
        --parentheses_;
    }
}

bool Layout::last_newline() {
    if (continued_ || parentheses_ != 0) {
        return false;
    }
    if (content_) {
        content_ = false;
        return true;
    }
    return false;
}

bool Layout::close_indent() {
    if (indents_.size() == 1) {
        return false;
    }
    indents_.pop_back();
    return true;
}

}  // namespace py2cpp
