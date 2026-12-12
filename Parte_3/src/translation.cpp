#include "translation.hpp"

#include <unordered_set>
#include <utility>

namespace py2cpp {
namespace {

std::string cpp_name(const std::string& name) {
    static const std::unordered_set<std::string_view> blocked{
        "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor",
        "bool", "break", "case", "catch", "char", "char16_t", "char32_t", "class",
        "compl", "const", "constexpr", "const_cast", "continue", "cout", "decltype",
        "default", "delete", "do", "double", "dynamic_cast", "else", "endl", "enum",
        "explicit", "export", "extern", "factorial", "false", "float", "for", "friend",
        "goto", "if", "inline", "int", "long", "main", "mutable", "namespace", "new",
        "noexcept", "not", "not_eq", "nullptr", "operator", "or", "or_eq", "private",
        "protected", "public", "register", "reinterpret_cast", "return", "setprecision",
        "short", "signed", "sizeof", "static", "static_assert", "static_cast", "std",
        "struct", "switch", "template", "this", "thread_local", "throw", "true",
        "try", "typedef", "typeid", "typename", "union", "unsigned", "using", "virtual",
        "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
    };
    const bool starts_upper_underscore = name.size() > 1 && name.front() == '_' &&
                                        name[1] >= 'A' && name[1] <= 'Z';
    if (!starts_upper_underscore && name.find("__") == std::string::npos &&
        name.compare(0, 3, "py_") != 0 && !blocked.count(name)) {
        return name;
    }
    // El prefijo queda reservado para el traductor y cada byte se codifica.
    constexpr char hex[] = "0123456789abcdef";
    std::string encoded = "py_user_";
    for (const unsigned char character : name) {
        encoded += hex[character >> 4];
        encoded += hex[character & 15];
    }
    return encoded;
}

const char* cpp_type(Type type) {
    switch (type) {
        case Type::integer: return "long long";
        case Type::real: return "double";
        case Type::boolean: return "bool";
        case Type::text: break;
    }
    throw std::logic_error("una cadena no puede declarar una variable");
}

const char* initial_value(Type type) {
    switch (type) {
        case Type::integer: return "0LL";
        case Type::real: return "0.0";
        case Type::boolean: return "false";
        case Type::text: break;
    }
    throw std::logic_error("una cadena no puede declarar una variable");
}

}  // namespace

TranslationError::TranslationError(ErrorKind reason, int source_line, const std::string& message)
    : std::runtime_error(message), kind(reason), line(source_line) {}

std::string_view error_label(ErrorKind kind) {
    switch (kind) {
        case ErrorKind::lexical: return "léxico";
        case ErrorKind::indentation: return "de sangría";
        case ErrorKind::syntax: return "sintáctico";
        case ErrorKind::semantic: return "semántico";
    }
    throw std::logic_error("tipo de error desconocido");
}

void Translation::import_factorial(std::string_view module, int line) {
    if (module != "math") {
        throw TranslationError(ErrorKind::syntax, line, "la única importación admitida es from math import factorial");
    }
    factorial_imported_ = true;
}

Expression Translation::variable(std::string_view name, int line) const {
    const auto place = names_.find(std::string(name));
    if (place == names_.end()) {
        throw TranslationError(ErrorKind::semantic, line, "variable sin asignar: '" + std::string(name) + "'");
    }
    const auto& symbol = symbols_[place->second];
    Expression value;
    value.type = symbol.type;
    value.code = symbol.cpp;
    value.reads.push_back({place->second, line});
    value.probe = [id = place->second](const Facts& facts) { return facts[id]; };
    value.nonnegative = value.type == Type::boolean;
    value.line = line;
    return value;
}

Statement Translation::assign(std::string name, Expression value, int line) {
    value = checked(std::move(value));
    const auto [place, introduced] = names_.emplace(name, symbols_.size());
    if (introduced) {
        auto translated = cpp_name(name);
        symbols_.push_back({value.type, std::move(name), std::move(translated)});
    }
    const auto id = place->second;
    if (symbols_[id].type != value.type) {
        throw TranslationError(ErrorKind::semantic, line, "cambio de tipo en '" + symbols_[id].source + "'");
    }
    return {Statement::Kind::assignment, std::move(value), id, {}, {}};
}

Statement Translation::formatted_print(std::string_view function, Expression value,
                                       const Expression& format, int line) {
    value = checked(std::move(value));
    if (function != "format" || names_.count("format") || format.code != "\".6g\"") {
        throw TranslationError(ErrorKind::syntax, line, "solo se admite print(format(expresión, \".6g\"))");
    }
    if (value.type != Type::real) {
        throw TranslationError(ErrorKind::semantic, line, "el formato .6g del traductor espera un float");
    }
    return {Statement::Kind::formatted_print, std::move(value), 0, {}, {}};
}

std::string Translation::temporary(Type type) {
    auto name = "py_tmp_" + std::to_string(temporaries_.size() + 1);
    temporaries_.push_back({type, "", name});
    return name;
}

void Translation::set_program(Statements statements) {
    program_ = std::move(statements);
}

void Translation::forget_assignments(const Statements& statements, Facts& facts) const {
    for (const auto& statement : statements) {
        if (statement.kind == Statement::Kind::assignment) facts[statement.target].reset();
        forget_assignments(statement.body, facts);
        forget_assignments(statement.alternative, facts);
    }
}

void Translation::check(const Statements& statements, Flow& flow, bool revisiting) const {
    using Kind = Statement::Kind;
    for (const auto& statement : statements) {
        if (statement.expression) {
            for (const auto& read : statement.expression->reads) {
                if (!flow.assigned[read.symbol]) {
                    throw TranslationError(ErrorKind::semantic, read.line,
                                           "variable posiblemente sin asignar: '" + symbols_[read.symbol].source + "'");
                }
            }
        }
        if (statement.kind == Kind::assignment) {
            flow.assigned[statement.target] = true;
            const auto& probe = statement.expression->probe;
            flow.facts[statement.target] = probe ? probe(flow.facts) : std::nullopt;
        } else if (statement.kind == Kind::conditional) {
            if (const auto truth = known_truth(*statement.expression, flow.facts)) {
                check(*truth ? statement.body : statement.alternative, flow, revisiting);
            } else {
                auto when_true = flow;
                auto when_false = flow;
                check(statement.body, when_true, revisiting);
                check(statement.alternative, when_false, revisiting);
                for (std::size_t id = 0; id < flow.assigned.size(); ++id) {
                    flow.assigned[id] = when_true.assigned[id] && when_false.assigned[id];
                    // Perder la distinción entre +0.0 y -0.0 sería incorrecto.
                    flow.facts[id].reset();
                }
            }
        } else if (statement.kind == Kind::loop) {
            const auto entry = known_truth(*statement.expression, flow.facts);
            if (entry == false) continue;
            auto first = flow;
            if (revisiting) forget_assignments(statement.body, first.facts);
            check(statement.body, first, revisiting);
            const bool later = known_truth(*statement.expression, first.facts) != false;
            if (later && !revisiting) {
                auto next = first;
                forget_assignments(statement.body, next.facts);
                check(statement.body, next, true);
            }
            if (entry == true) flow = std::move(first);
            if (entry != true || later) forget_assignments(statement.body, flow.facts);
        }
    }
}

void Translation::emit(const Statements& statements, Code& output, int indent) {
    for (const auto& statement : statements) emit(statement, output, indent);
}

void Translation::emit(const Statement& statement, Code& output, int indent) {
    using Kind = Statement::Kind;
    if (statement.kind == Kind::pass) return;
    const auto& value = *statement.expression;
    append_code(output, value.preparation, indent);
    switch (statement.kind) {
        case Kind::assignment:
            output.push_back({indent, symbols_[statement.target].cpp + " = " + value.code + ";"});
            break;
        case Kind::print:
        case Kind::formatted_print:
            if (value.type == Type::boolean) {
                output.push_back({indent, "if (" + value.code + ") {"});
                output.push_back({indent + 1, "cout << \"True\" << endl;"});
                output.push_back({indent, "} else {"});
                output.push_back({indent + 1, "cout << \"False\" << endl;"});
                output.push_back({indent, "}"});
            } else if (value.type == Type::real && statement.kind == Kind::print) {
                full_precision_ = true;
                output.push_back({indent, "cout << setprecision(17) << (" + value.code +
                                          ") << setprecision(6) << endl;"});
            } else {
                output.push_back({indent, "cout << (" + value.code + ") << endl;"});
            }
            break;
        case Kind::conditional: {
            const auto test = value.truth ? (*value.truth ? "true" : "false") : value.code;
            output.push_back({indent, "if (" + test + ") {"});
            if (value.truth != false) emit(statement.body, output, indent + 1);
            if (!statement.alternative.empty()) {
                output.push_back({indent, "} else {"});
                if (value.truth != true) emit(statement.alternative, output, indent + 1);
            }
            output.push_back({indent, "}"});
            break;
        }
        case Kind::loop:
            if (value.truth == false) {
                output.push_back({indent, "while (false) {}"});
            } else if (value.preparation.empty()) {
                output.push_back({indent, "while (" + value.code + ") {"});
                emit(statement.body, output, indent + 1);
                output.push_back({indent, "}"});
            } else {
                // La preparación de la condición se repite en cada vuelta.
                const auto test = temporary(Type::boolean);
                output.push_back({indent, test + " = " + value.code + ";"});
                output.push_back({indent, "while (" + test + ") {"});
                emit(statement.body, output, indent + 1);
                append_code(output, value.preparation, indent + 1);
                output.push_back({indent + 1, test + " = " + value.code + ";"});
                output.push_back({indent, "}"});
            }
            break;
        case Kind::pass:
            break;
    }
}

std::string Translation::render() {
    Flow flow{std::vector<bool>(symbols_.size(), false), Facts(symbols_.size())};
    check(program_, flow);
    Code body;
    emit(program_, body, 1);
    std::string result = "#include <iostream>\n";
    if (full_precision_) result += "#include <iomanip>\n";
    result += "#include \"factorial.h\"\nusing namespace std;\n\nint main() {\n";
    for (const auto& symbol : symbols_) {
        result += "    " + std::string(cpp_type(symbol.type)) + " " + symbol.cpp +
                  " = " + initial_value(symbol.type) + ";\n";
    }
    for (const auto& symbol : temporaries_) {
        result += "    " + std::string(cpp_type(symbol.type)) + " " + symbol.cpp + ";\n";
    }
    if (!symbols_.empty() || !temporaries_.empty()) result += '\n';
    for (const auto& line : body) {
        result.append(static_cast<std::size_t>(line.indent) * 4, ' ');
        result += line.text + '\n';
    }
    return result + "    return 0;\n}\n";
}

}  // namespace py2cpp
