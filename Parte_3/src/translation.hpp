#ifndef PY2CPP_TRANSLATION_HPP
#define PY2CPP_TRANSLATION_HPP

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

namespace py2cpp {

enum class ErrorKind { lexical, indentation, syntax, semantic };

class TranslationError : public std::runtime_error {
public:
    TranslationError(ErrorKind kind, int line, const std::string& message);
    ErrorKind kind;
    int line;
};

std::string_view error_label(ErrorKind kind);

enum class Type { integer, real, boolean, text };
enum class Op { add, subtract, multiply, divide, floor_divide, less, less_equal,
                greater, greater_equal, equal, not_equal, logical_and, logical_or };
using SymbolId = std::size_t;
using Constant = std::variant<std::int64_t, double, bool>;
using Facts = std::vector<std::optional<Constant>>;
using Probe = std::function<std::optional<Constant>(const Facts&)>;

struct Read {
    SymbolId symbol;
    int line;
};

struct CodeLine {
    int indent;
    std::string text;
};
using Code = std::vector<CodeLine>;

// Cada expresión en la pila de Bison conserva su tipo y su código C++.
struct Expression {
    Type type = Type::integer;
    std::string code;
    Code preparation;
    std::vector<Read> reads;
    std::optional<bool> truth;
    bool nonnegative = false;
    bool negative = false;
    bool minimum_magnitude = false;
    int line = 1;
    int depth = 0;
    Probe probe;
};

struct Comparison {
    std::vector<Expression> operands;
    std::vector<Op> operators;
};

struct Statement {
    enum class Kind { pass, assignment, print, formatted_print, conditional, loop };
    Kind kind = Kind::pass;
    std::optional<Expression> expression;
    SymbolId target = 0;
    std::vector<Statement> body;
    std::vector<Statement> alternative;
};
using Statements = std::vector<Statement>;

Expression parse_integer(std::string_view token, int line);
Expression parse_real(std::string token, int line);
Expression parse_boolean(bool value, int line);
Expression parse_string(std::string_view token, int line);
Expression checked(Expression value);
Expression condition(Expression value);
void append_code(Code& destination, Code source, int offset = 0);
Probe constant(Constant value);
Probe unary_probe(Probe operand, bool negate);
Probe binary_probe(Op op, Probe left, Probe right);
std::optional<bool> known_truth(const Expression& value, const Facts& facts);

class Translation {
public:
    void import_factorial(std::string_view module, int line);
    Expression variable(std::string_view name, int line) const;
    Statement assign(std::string name, Expression value, int line);
    Statement formatted_print(std::string_view function, Expression value, const Expression& format, int line);
    Expression factorial(Expression value, int line);
    Expression negate(Expression value);
    Expression logical_not(Expression value);
    Expression binary(Op op, Expression left, Expression right, int line);
    Expression compare(Comparison comparison);
    void set_program(Statements statements);
    std::string render();

private:
    struct Symbol {
        Type type;
        std::string source;
        std::string cpp;
    };
    struct Flow {
        std::vector<bool> assigned;
        Facts facts;
    };
    std::vector<Symbol> symbols_;
    std::unordered_map<std::string, SymbolId> names_;
    std::vector<Symbol> temporaries_;
    Statements program_;
    bool factorial_imported_ = false;
    bool full_precision_ = false;

    std::string temporary(Type type);
    void compact(Expression& value);
    Expression short_circuit(Op op, Expression left, Expression right, int line);
    Expression floor_divide(Expression left, Expression right);
    void check(const Statements& statements, Flow& flow, bool revisiting = false) const;
    void forget_assignments(const Statements& statements, Facts& facts) const;
    void emit(const Statements& statements, Code& output, int indent);
    void emit(const Statement& statement, Code& output, int indent);
};

}  // namespace py2cpp

#endif
