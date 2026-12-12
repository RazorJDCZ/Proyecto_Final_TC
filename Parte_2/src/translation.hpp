#ifndef CPP2PY_TRANSLATION_HPP
#define CPP2PY_TRANSLATION_HPP

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace cpp2py {

enum class ErrorKind { lexical, syntax, semantic };

class TranslationError : public std::runtime_error {
public:
    TranslationError(ErrorKind kind, int source_line, const std::string& message);

    ErrorKind kind;
    int source_line;
};

std::string_view error_label(ErrorKind kind);

enum class Type { integer, real, boolean, text };
enum class Binary { add, subtract, multiply, divide, less, less_equal, greater,
                    greater_equal, equal, not_equal, logical_and, logical_or };
using SymbolId = std::size_t;

struct VariableRead {
    SymbolId symbol;
    int line;
};

struct PythonLine {
    int indent;
    std::string text;
};
using PythonCode = std::vector<PythonLine>;

// Los atributos Bison llevan el tipo y la expresión Python junto con las
// líneas que deben ejecutarse antes de usarla y las lecturas de variables.
struct Expression {
    Type type = Type::integer;
    std::string code;
    PythonCode preparation;
    std::vector<VariableRead> reads;
    bool nonnegative = false;
    std::optional<bool> truth;
    int depth = 0;
};

struct Statement {
    enum class Kind { block, declaration, assignment, print, precise_print, conditional, loop };

    Kind kind = Kind::block;
    std::optional<Expression> expression;
    SymbolId target = 0;
    std::vector<Statement> body;
    std::vector<Statement> alternative;
};
using Statements = std::vector<Statement>;

Expression integer_literal(std::string_view token, int line);
Expression real_literal(std::string token, int line);
Expression boolean_literal(bool value);
Expression string_literal(std::string_view token, int line);
Expression condition(Expression value);

class Translation {
public:
    void open_scope();
    void close_scope();
    SymbolId declare(Type type, std::string name, int line);
    SymbolId lookup(std::string_view name, int line) const;
    Expression variable(std::string_view name, int line) const;
    Statement store(Statement::Kind kind, SymbolId target, Expression value, int line);

    Expression negate(Expression value);
    Expression logical_not(Expression value);
    Expression binary(Binary op, Expression left, Expression right);
    Expression factorial(Expression value, int line);
    void set_program(Statements body);
    std::string render();

    int line = 1;
    int comment_line = 1;

private:
    struct Symbol {
        Type type;
        std::string original;
        std::string python;
        bool active = true;
    };
    using Assigned = std::vector<bool>;

    std::vector<Symbol> symbols_;
    std::unordered_map<std::string, SymbolId> by_name_;
    std::vector<std::vector<SymbolId>> scopes_;
    Statements program_;
    std::size_t next_temporary_ = 0;
    bool uses_factorial_ = false;

    std::string temporary();
    void compact(Expression& expression);
    Expression short_circuit(Binary op, Expression left, Expression right);
    void check_statements(const Statements& statements, Assigned& assigned) const;
    void emit_statements(const Statements& statements, PythonCode& output, int indent);
    void emit_statement(const Statement& statement, PythonCode& output, int indent);
    void emit_suite(const Statements& statements, PythonCode& output, int indent);
};

void append_code(PythonCode& destination, PythonCode source, int indent = 0);

}  // namespace cpp2py

#endif
