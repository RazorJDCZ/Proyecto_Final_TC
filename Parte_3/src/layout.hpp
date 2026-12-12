#ifndef PY2CPP_LAYOUT_HPP
#define PY2CPP_LAYOUT_HPP

#include <string_view>
#include <vector>

namespace py2cpp {

class Layout {
public:
    void leading(std::string_view whitespace);
    int begin_content();
    bool newline();
    void explicit_continuation();
    void open_parenthesis();
    void close_parenthesis();
    bool last_newline();
    bool close_indent();

    int line = 1;
    int pending_dedents = 0;

private:
    struct Indent {
        int visual = 0;
        int alternate = 0;
    };
    std::vector<Indent> indents_{Indent{}};
    Indent prefix_;
    int parentheses_ = 0;
    bool content_ = false;
    bool continued_ = false;
};

}  // namespace py2cpp

#endif
