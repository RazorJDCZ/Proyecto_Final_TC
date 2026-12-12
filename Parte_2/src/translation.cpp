#include "translation.hpp"

#include <unordered_set>
#include <utility>

namespace cpp2py {
namespace {

std::string python_name(const std::string& original) {
    static const std::unordered_set<std::string_view> reserved{
        "False", "None", "True", "__debug__", "and", "as", "assert", "async",
        "await", "break", "case", "class", "continue", "def", "del", "elif",
        "else", "except", "finally", "for", "format", "from", "global", "if",
        "import", "in", "is", "lambda", "match", "nonlocal", "not", "or", "pass",
        "print", "raise", "return", "try", "while", "with", "yield",
    };
    const bool internal_prefix = original.compare(0, 5, "_cpp_") == 0;
    return internal_prefix || reserved.count(original) ? "_cpp_" + original : original;
}

}  // namespace

TranslationError::TranslationError(ErrorKind error_kind, int line, const std::string& message)
    : std::runtime_error(message), kind(error_kind), source_line(line) {}

std::string_view error_label(ErrorKind kind) {
    switch (kind) {
        case ErrorKind::lexical: return "léxico";
        case ErrorKind::syntax: return "sintáctico";
        case ErrorKind::semantic: return "semántico";
    }
    throw std::logic_error("clase de error desconocida");
}

void Translation::open_scope() {
    scopes_.emplace_back();
}

void Translation::close_scope() {
    for (const auto id : scopes_.back()) {
        symbols_[id].active = false;
    }
    scopes_.pop_back();
}

SymbolId Translation::declare(Type type, std::string name, int source_line) {
    const auto id = symbols_.size();
    if (!by_name_.emplace(name, id).second) {
        throw TranslationError(ErrorKind::semantic, source_line, "redeclaración de '" + name + "'");
    }
    auto translated = python_name(name);
    symbols_.push_back({type, std::move(name), std::move(translated), true});
    scopes_.back().push_back(id);
    return id;
}

SymbolId Translation::lookup(std::string_view name, int source_line) const {
    const auto symbol = by_name_.find(std::string(name));
    if (symbol == by_name_.end() || !symbols_[symbol->second].active) {
        throw TranslationError(ErrorKind::semantic, source_line,
                               "variable sin declarar en este alcance: '" + std::string(name) + "'");
    }
    return symbol->second;
}

Expression Translation::variable(std::string_view name, int source_line) const {
    const auto id = lookup(name, source_line);
    Expression value;
    value.type = symbols_[id].type;
    value.code = symbols_[id].python;
    value.nonnegative = value.type == Type::boolean;
    value.reads.push_back({id, source_line});
    return value;
}

std::string Translation::temporary() {
    return "_cpp_tmp_" + std::to_string(++next_temporary_);
}

void Translation::set_program(Statements body) {
    program_ = std::move(body);
}

void Translation::check_statements(const Statements& statements, Assigned& assigned) const {
    using Kind = Statement::Kind;
    for (const auto& statement : statements) {
        if (statement.expression) {
            for (const auto& read : statement.expression->reads) {
                if (!assigned[read.symbol]) {
                    throw TranslationError(ErrorKind::semantic, read.line,
                                           "variable sin asignar: '" + symbols_[read.symbol].original + "'");
                }
            }
        }

        switch (statement.kind) {
            case Kind::block:
                check_statements(statement.body, assigned);
                break;
            case Kind::declaration:
            case Kind::assignment:
                assigned[statement.target] = statement.expression.has_value();
                break;
            case Kind::print:
            case Kind::precise_print:
                break;
            case Kind::conditional: {
                if (const auto truth = statement.expression->truth) {
                    check_statements(*truth ? statement.body : statement.alternative, assigned);
                    break;
                }
                auto then_assigned = assigned;
                auto else_assigned = assigned;
                check_statements(statement.body, then_assigned);
                check_statements(statement.alternative, else_assigned);
                for (std::size_t id = 0; id < assigned.size(); ++id) {
                    assigned[id] = then_assigned[id] && else_assigned[id];
                }
                break;
            }
            case Kind::loop:
                if (statement.expression->truth != false) {
                    auto in_loop = assigned;
                    check_statements(statement.body, in_loop);
                }
                break;
        }
    }
}

void Translation::emit_suite(const Statements& statements, PythonCode& output, int indent) {
    const auto start = output.size();
    emit_statements(statements, output, indent);
    if (output.size() == start) {
        output.push_back({indent, "pass"});
    }
}

void Translation::emit_statements(const Statements& statements, PythonCode& output, int indent) {
    for (const auto& statement : statements) {
        emit_statement(statement, output, indent);
    }
}

void Translation::emit_statement(const Statement& statement, PythonCode& output, int indent) {
    using Kind = Statement::Kind;
    if (statement.kind == Kind::block) {
        emit_statements(statement.body, output, indent);
        return;
    }
    if (!statement.expression) {
        return;  // Declaración de C++ sin inicializador.
    }
    const auto& value = *statement.expression;
    append_code(output, value.preparation, indent);

    switch (statement.kind) {
        case Kind::declaration:
        case Kind::assignment:
            output.push_back({indent, symbols_[statement.target].python + " = " + value.code});
            break;
        case Kind::precise_print:
            output.push_back({indent, "print(" + value.code + ")"});
            break;
        case Kind::print:
            if (value.type == Type::boolean) {
                output.push_back({indent, "if " + value.code + ":"});
                output.push_back({indent + 1, "print(1)"});
                output.push_back({indent, "else:"});
                output.push_back({indent + 1, "print(0)"});
            } else if (value.type == Type::real) {
                output.push_back({indent, "print(format(" + value.code + ", \".6g\"))"});
            } else {
                output.push_back({indent, "print(" + value.code + ")"});
            }
            break;
        case Kind::conditional: {
            std::string test = value.truth ? (*value.truth ? "True" : "False") : value.code;
            output.push_back({indent, "if " + test + ":"});
            if (value.truth == false) {
                output.push_back({indent + 1, "pass"});
            } else {
                emit_suite(statement.body, output, indent + 1);
            }
            if (!statement.alternative.empty()) {
                output.push_back({indent, "else:"});
                if (value.truth == true) {
                    output.push_back({indent + 1, "pass"});
                } else {
                    emit_suite(statement.alternative, output, indent + 1);
                }
            }
            break;
        }
        case Kind::loop:
            if (value.truth == false) {
                output.push_back({indent, "while False:"});
                output.push_back({indent + 1, "pass"});
            } else if (value.preparation.empty()) {
                output.push_back({indent, "while " + value.code + ":"});
                emit_suite(statement.body, output, indent + 1);
            } else {
                // Reevalúa también las preparaciones antes de cada vuelta.
                const auto test = temporary();
                output.push_back({indent, test + " = " + value.code});
                output.push_back({indent, "while " + test + ":"});
                emit_statements(statement.body, output, indent + 1);
                append_code(output, value.preparation, indent + 1);
                output.push_back({indent + 1, test + " = " + value.code});
            }
            break;
        case Kind::block:
            break;
    }
}

std::string Translation::render() {
    Assigned assigned(symbols_.size(), false);
    check_statements(program_, assigned);
    PythonCode output;
    if (uses_factorial_) {
        output.push_back({0, "from math import factorial"});
        output.push_back({0, ""});
    }
    emit_suite(program_, output, 0);

    std::string python;
    for (const auto& line : output) {
        python.append(static_cast<std::size_t>(line.indent) * 4, ' ');
        python += line.text;
        python += '\n';
    }
    return python;
}

}  // namespace cpp2py
