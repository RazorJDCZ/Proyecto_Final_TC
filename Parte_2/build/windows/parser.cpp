// A Bison parser, made by GNU Bison 3.8.2.

// Skeleton implementation for Bison LALR(1) parsers in C++

// Copyright (C) 2002-2015, 2018-2021 Free Software Foundation, Inc.

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.

// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

// As a special exception, you may create a larger work that contains
// part or all of the Bison parser skeleton and distribute that work
// under terms of your choice, so long as that work isn't itself a
// parser generator using the skeleton or a modified version thereof
// as a parser skeleton.  Alternatively, if you modify or redistribute
// the parser skeleton itself, you may (at your option) remove this
// special exception, which will cause the skeleton and the resulting
// Bison output files to be licensed under the GNU General Public
// License without this special exception.

// This special exception was added by the Free Software Foundation in
// version 2.2 of Bison.

// DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
// especially those whose name start with YY_ or yy_.  They are
// private implementation details that can be changed or removed.





#include "parser.hpp"




#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> // FIXME: INFRINGES ON USER NAME SPACE.
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif


// Whether we are compiled with exception support.
#ifndef YY_EXCEPTIONS
# if defined __GNUC__ && !defined __EXCEPTIONS
#  define YY_EXCEPTIONS 0
# else
#  define YY_EXCEPTIONS 1
# endif
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K].location)
/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

# ifndef YYLLOC_DEFAULT
#  define YYLLOC_DEFAULT(Current, Rhs, N)                               \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).begin  = YYRHSLOC (Rhs, 1).begin;                   \
          (Current).end    = YYRHSLOC (Rhs, N).end;                     \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).begin = (Current).end = YYRHSLOC (Rhs, 0).end;      \
        }                                                               \
    while (false)
# endif


// Enable debugging if requested.
#if YYDEBUG

// A pseudo ostream that takes yydebug_ into account.
# define YYCDEBUG if (yydebug_) (*yycdebug_)

# define YY_SYMBOL_PRINT(Title, Symbol)         \
  do {                                          \
    if (yydebug_)                               \
    {                                           \
      *yycdebug_ << Title << ' ';               \
      yy_print_ (*yycdebug_, Symbol);           \
      *yycdebug_ << '\n';                       \
    }                                           \
  } while (false)

# define YY_REDUCE_PRINT(Rule)          \
  do {                                  \
    if (yydebug_)                       \
      yy_reduce_print_ (Rule);          \
  } while (false)

# define YY_STACK_PRINT()               \
  do {                                  \
    if (yydebug_)                       \
      yy_stack_print_ ();                \
  } while (false)

#else // !YYDEBUG

# define YYCDEBUG if (false) std::cerr
# define YY_SYMBOL_PRINT(Title, Symbol)  YY_USE (Symbol)
# define YY_REDUCE_PRINT(Rule)           static_cast<void> (0)
# define YY_STACK_PRINT()                static_cast<void> (0)

#endif // !YYDEBUG

#define yyerrok         (yyerrstatus_ = 0)
#define yyclearin       (yyla.clear ())

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYRECOVERING()  (!!yyerrstatus_)

#line 3 "src/parser.y"
namespace cpp2py {
#line 137 "build/windows/parser.cpp"

  /// Build a parser object.
  Parser::Parser (Translation& translation_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      yy_lac_established_ (false),
      translation (translation_yyarg)
  {}

  Parser::~Parser ()
  {}

  Parser::syntax_error::~syntax_error () YY_NOEXCEPT YY_NOTHROW
  {}

  /*---------.
  | symbol.  |
  `---------*/

  // basic_symbol.
  template <typename Base>
  Parser::basic_symbol<Base>::basic_symbol (const basic_symbol& that)
    : Base (that)
    , value ()
    , location (that.location)
  {
    switch (this->kind ())
    {
      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_if_header: // if_header
      case symbol_kind::S_while_header: // while_header
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.copy< Expression > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statement: // statement
        value.copy< Statement > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_body: // body
        value.copy< Statements > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_declaration: // declaration
        value.copy< SymbolId > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.copy< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal double"
      case symbol_kind::S_IDENTIFIER: // "identificador"
      case symbol_kind::S_precision: // precision
        value.copy< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

  }




  template <typename Base>
  Parser::symbol_kind_type
  Parser::basic_symbol<Base>::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }


  template <typename Base>
  bool
  Parser::basic_symbol<Base>::empty () const YY_NOEXCEPT
  {
    return this->kind () == symbol_kind::S_YYEMPTY;
  }

  template <typename Base>
  void
  Parser::basic_symbol<Base>::move (basic_symbol& s)
  {
    super_type::move (s);
    switch (this->kind ())
    {
      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_if_header: // if_header
      case symbol_kind::S_while_header: // while_header
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.move< Expression > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_statement: // statement
        value.move< Statement > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_body: // body
        value.move< Statements > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_declaration: // declaration
        value.move< SymbolId > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal double"
      case symbol_kind::S_IDENTIFIER: // "identificador"
      case symbol_kind::S_precision: // precision
        value.move< std::string > (YY_MOVE (s.value));
        break;

      default:
        break;
    }

    location = YY_MOVE (s.location);
  }

  // by_kind.
  Parser::by_kind::by_kind () YY_NOEXCEPT
    : kind_ (symbol_kind::S_YYEMPTY)
  {}

#if 201103L <= YY_CPLUSPLUS
  Parser::by_kind::by_kind (by_kind&& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {
    that.clear ();
  }
#endif

  Parser::by_kind::by_kind (const by_kind& that) YY_NOEXCEPT
    : kind_ (that.kind_)
  {}

  Parser::by_kind::by_kind (token_kind_type t) YY_NOEXCEPT
    : kind_ (yytranslate_ (t))
  {}



  void
  Parser::by_kind::clear () YY_NOEXCEPT
  {
    kind_ = symbol_kind::S_YYEMPTY;
  }

  void
  Parser::by_kind::move (by_kind& that)
  {
    kind_ = that.kind_;
    that.clear ();
  }

  Parser::symbol_kind_type
  Parser::by_kind::kind () const YY_NOEXCEPT
  {
    return kind_;
  }


  Parser::symbol_kind_type
  Parser::by_kind::type_get () const YY_NOEXCEPT
  {
    return this->kind ();
  }



  // by_state.
  Parser::by_state::by_state () YY_NOEXCEPT
    : state (empty_state)
  {}

  Parser::by_state::by_state (const by_state& that) YY_NOEXCEPT
    : state (that.state)
  {}

  void
  Parser::by_state::clear () YY_NOEXCEPT
  {
    state = empty_state;
  }

  void
  Parser::by_state::move (by_state& that)
  {
    state = that.state;
    that.clear ();
  }

  Parser::by_state::by_state (state_type s) YY_NOEXCEPT
    : state (s)
  {}

  Parser::symbol_kind_type
  Parser::by_state::kind () const YY_NOEXCEPT
  {
    if (state == empty_state)
      return symbol_kind::S_YYEMPTY;
    else
      return YY_CAST (symbol_kind_type, yystos_[+state]);
  }

  Parser::stack_symbol_type::stack_symbol_type ()
  {}

  Parser::stack_symbol_type::stack_symbol_type (YY_RVREF (stack_symbol_type) that)
    : super_type (YY_MOVE (that.state), YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_if_header: // if_header
      case symbol_kind::S_while_header: // while_header
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.YY_MOVE_OR_COPY< Expression > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statement: // statement
        value.YY_MOVE_OR_COPY< Statement > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_body: // body
        value.YY_MOVE_OR_COPY< Statements > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_declaration: // declaration
        value.YY_MOVE_OR_COPY< SymbolId > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.YY_MOVE_OR_COPY< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal double"
      case symbol_kind::S_IDENTIFIER: // "identificador"
      case symbol_kind::S_precision: // precision
        value.YY_MOVE_OR_COPY< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

#if 201103L <= YY_CPLUSPLUS
    // that is emptied.
    that.state = empty_state;
#endif
  }

  Parser::stack_symbol_type::stack_symbol_type (state_type s, YY_MOVE_REF (symbol_type) that)
    : super_type (s, YY_MOVE (that.location))
  {
    switch (that.kind ())
    {
      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_if_header: // if_header
      case symbol_kind::S_while_header: // while_header
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.move< Expression > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statement: // statement
        value.move< Statement > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_body: // body
        value.move< Statements > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_declaration: // declaration
        value.move< SymbolId > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal double"
      case symbol_kind::S_IDENTIFIER: // "identificador"
      case symbol_kind::S_precision: // precision
        value.move< std::string > (YY_MOVE (that.value));
        break;

      default:
        break;
    }

    // that is emptied.
    that.kind_ = symbol_kind::S_YYEMPTY;
  }

#if YY_CPLUSPLUS < 201103L
  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (const stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_if_header: // if_header
      case symbol_kind::S_while_header: // while_header
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.copy< Expression > (that.value);
        break;

      case symbol_kind::S_statement: // statement
        value.copy< Statement > (that.value);
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_body: // body
        value.copy< Statements > (that.value);
        break;

      case symbol_kind::S_declaration: // declaration
        value.copy< SymbolId > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.copy< Type > (that.value);
        break;

      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal double"
      case symbol_kind::S_IDENTIFIER: // "identificador"
      case symbol_kind::S_precision: // precision
        value.copy< std::string > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    return *this;
  }

  Parser::stack_symbol_type&
  Parser::stack_symbol_type::operator= (stack_symbol_type& that)
  {
    state = that.state;
    switch (that.kind ())
    {
      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_if_header: // if_header
      case symbol_kind::S_while_header: // while_header
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.move< Expression > (that.value);
        break;

      case symbol_kind::S_statement: // statement
        value.move< Statement > (that.value);
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_body: // body
        value.move< Statements > (that.value);
        break;

      case symbol_kind::S_declaration: // declaration
        value.move< SymbolId > (that.value);
        break;

      case symbol_kind::S_type: // type
        value.move< Type > (that.value);
        break;

      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal double"
      case symbol_kind::S_IDENTIFIER: // "identificador"
      case symbol_kind::S_precision: // precision
        value.move< std::string > (that.value);
        break;

      default:
        break;
    }

    location = that.location;
    // that is emptied.
    that.state = empty_state;
    return *this;
  }
#endif

  template <typename Base>
  void
  Parser::yy_destroy_ (const char* yymsg, basic_symbol<Base>& yysym) const
  {
    if (yymsg)
      YY_SYMBOL_PRINT (yymsg, yysym);
  }

#if YYDEBUG
  template <typename Base>
  void
  Parser::yy_print_ (std::ostream& yyo, const basic_symbol<Base>& yysym) const
  {
    std::ostream& yyoutput = yyo;
    YY_USE (yyoutput);
    if (yysym.empty ())
      yyo << "empty symbol";
    else
      {
        symbol_kind_type yykind = yysym.kind ();
        yyo << (yykind < YYNTOKENS ? "token" : "nterm")
            << ' ' << yysym.name () << " ("
            << yysym.location << ": ";
        YY_USE (yykind);
        yyo << ')';
      }
  }
#endif

  void
  Parser::yypush_ (const char* m, YY_MOVE_REF (stack_symbol_type) sym)
  {
    if (m)
      YY_SYMBOL_PRINT (m, sym);
    yystack_.push (YY_MOVE (sym));
  }

  void
  Parser::yypush_ (const char* m, state_type s, YY_MOVE_REF (symbol_type) sym)
  {
#if 201103L <= YY_CPLUSPLUS
    yypush_ (m, stack_symbol_type (s, std::move (sym)));
#else
    stack_symbol_type ss (s, sym);
    yypush_ (m, ss);
#endif
  }

  void
  Parser::yypop_ (int n) YY_NOEXCEPT
  {
    yystack_.pop (n);
  }

#if YYDEBUG
  std::ostream&
  Parser::debug_stream () const
  {
    return *yycdebug_;
  }

  void
  Parser::set_debug_stream (std::ostream& o)
  {
    yycdebug_ = &o;
  }


  Parser::debug_level_type
  Parser::debug_level () const
  {
    return yydebug_;
  }

  void
  Parser::set_debug_level (debug_level_type l)
  {
    yydebug_ = l;
  }
#endif // YYDEBUG

  Parser::state_type
  Parser::yy_lr_goto_state_ (state_type yystate, int yysym)
  {
    int yyr = yypgoto_[yysym - YYNTOKENS] + yystate;
    if (0 <= yyr && yyr <= yylast_ && yycheck_[yyr] == yystate)
      return yytable_[yyr];
    else
      return yydefgoto_[yysym - YYNTOKENS];
  }

  bool
  Parser::yy_pact_value_is_default_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yypact_ninf_;
  }

  bool
  Parser::yy_table_value_is_error_ (int yyvalue) YY_NOEXCEPT
  {
    return yyvalue == yytable_ninf_;
  }

  int
  Parser::operator() ()
  {
    return parse ();
  }

  int
  Parser::parse ()
  {
    int yyn;
    /// Length of the RHS of the rule being reduced.
    int yylen = 0;

    // Error handling.
    int yynerrs_ = 0;
    int yyerrstatus_ = 0;

    /// The lookahead symbol.
    symbol_type yyla;

    /// The locations where the error started and ended.
    stack_symbol_type yyerror_range[3];

    /// The return value of parse ().
    int yyresult;

    // Discard the LAC context in case there still is one left from a
    // previous invocation.
    yy_lac_discard_ ("init");

#if YY_EXCEPTIONS
    try
#endif // YY_EXCEPTIONS
      {
    YYCDEBUG << "Starting parse\n";


    /* Initialize the stack.  The initial state will be set in
       yynewstate, since the latter expects the semantical and the
       location values to have been already stored, initialize these
       stacks with a primary value.  */
    yystack_.clear ();
    yypush_ (YY_NULLPTR, 0, YY_MOVE (yyla));

  /*-----------------------------------------------.
  | yynewstate -- push a new symbol on the stack.  |
  `-----------------------------------------------*/
  yynewstate:
    YYCDEBUG << "Entering state " << int (yystack_[0].state) << '\n';
    YY_STACK_PRINT ();

    // Accept?
    if (yystack_[0].state == yyfinal_)
      YYACCEPT;

    goto yybackup;


  /*-----------.
  | yybackup.  |
  `-----------*/
  yybackup:
    // Try to take a decision without lookahead.
    yyn = yypact_[+yystack_[0].state];
    if (yy_pact_value_is_default_ (yyn))
      goto yydefault;

    // Read a lookahead token.
    if (yyla.empty ())
      {
        YYCDEBUG << "Reading a token\n";
#if YY_EXCEPTIONS
        try
#endif // YY_EXCEPTIONS
          {
            yyla.kind_ = yytranslate_ (yylex (&yyla.value, &yyla.location, translation));
          }
#if YY_EXCEPTIONS
        catch (const syntax_error& yyexc)
          {
            YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
            error (yyexc);
            goto yyerrlab1;
          }
#endif // YY_EXCEPTIONS
      }
    YY_SYMBOL_PRINT ("Next token is", yyla);

    if (yyla.kind () == symbol_kind::S_YYerror)
    {
      // The scanner already issued an error message, process directly
      // to error recovery.  But do not keep the error token as
      // lookahead, it is too special and may lead us to an endless
      // loop in error recovery. */
      yyla.kind_ = symbol_kind::S_YYUNDEF;
      goto yyerrlab1;
    }

    /* If the proper action on seeing token YYLA.TYPE is to reduce or
       to detect an error, take that action.  */
    yyn += yyla.kind ();
    if (yyn < 0 || yylast_ < yyn || yycheck_[yyn] != yyla.kind ())
      {
        if (!yy_lac_establish_ (yyla.kind ()))
          goto yyerrlab;
        goto yydefault;
      }

    // Reduce or error.
    yyn = yytable_[yyn];
    if (yyn <= 0)
      {
        if (yy_table_value_is_error_ (yyn))
          goto yyerrlab;
        if (!yy_lac_establish_ (yyla.kind ()))
          goto yyerrlab;

        yyn = -yyn;
        goto yyreduce;
      }

    // Count tokens shifted since error; after three, turn off error status.
    if (yyerrstatus_)
      --yyerrstatus_;

    // Shift the lookahead token.
    yypush_ ("Shifting", state_type (yyn), YY_MOVE (yyla));
    yy_lac_discard_ ("shift");
    goto yynewstate;


  /*-----------------------------------------------------------.
  | yydefault -- do the default action for the current state.  |
  `-----------------------------------------------------------*/
  yydefault:
    yyn = yydefact_[+yystack_[0].state];
    if (yyn == 0)
      goto yyerrlab;
    goto yyreduce;


  /*-----------------------------.
  | yyreduce -- do a reduction.  |
  `-----------------------------*/
  yyreduce:
    yylen = yyr2_[yyn];
    {
      stack_symbol_type yylhs;
      yylhs.state = yy_lr_goto_state_ (yystack_[yylen].state, yyr1_[yyn]);
      /* Variants are always initialized to an empty instance of the
         correct type. The default '$$ = $1' action is NOT applied
         when using variants.  */
      switch (yyr1_[yyn])
    {
      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_if_header: // if_header
      case symbol_kind::S_while_header: // while_header
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        yylhs.value.emplace< Expression > ();
        break;

      case symbol_kind::S_statement: // statement
        yylhs.value.emplace< Statement > ();
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_body: // body
        yylhs.value.emplace< Statements > ();
        break;

      case symbol_kind::S_declaration: // declaration
        yylhs.value.emplace< SymbolId > ();
        break;

      case symbol_kind::S_type: // type
        yylhs.value.emplace< Type > ();
        break;

      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal double"
      case symbol_kind::S_IDENTIFIER: // "identificador"
      case symbol_kind::S_precision: // precision
        yylhs.value.emplace< std::string > ();
        break;

      default:
        break;
    }


      // Default location.
      {
        stack_type::slice range (yystack_, yylen);
        YYLLOC_DEFAULT (yylhs.location, range, yylen);
        yyerror_range[1].location = yylhs.location;
      }

      // Perform the reduction.
      YY_REDUCE_PRINT (yyn);
#if YY_EXCEPTIONS
      try
#endif // YY_EXCEPTIONS
        {
          switch (yyn)
            {
  case 2: // program: preamble "int" "main" '(' ')' '{' scope statements "return" "literal entero" ';' '}'
#line 50 "src/parser.y"
                                                                          {
        if (yystack_[2].value.as < std::string > () != "0") {
            throw TranslationError(ErrorKind::syntax, yystack_[2].location.begin.line, "main debe terminar con return 0;");
        }
        translation.close_scope();
        translation.set_program(std::move(yystack_[4].value.as < Statements > ()));
    }
#line 881 "build/windows/parser.cpp"
    break;

  case 5: // scope: %empty
#line 65 "src/parser.y"
           { translation.open_scope(); }
#line 887 "build/windows/parser.cpp"
    break;

  case 6: // statements: %empty
#line 69 "src/parser.y"
           { yylhs.value.as < Statements > () = {}; }
#line 893 "build/windows/parser.cpp"
    break;

  case 7: // statements: statements statement
#line 70 "src/parser.y"
                         {
        yystack_[1].value.as < Statements > ().push_back(std::move(yystack_[0].value.as < Statement > ()));
        yylhs.value.as < Statements > () = std::move(yystack_[1].value.as < Statements > ());
    }
#line 902 "build/windows/parser.cpp"
    break;

  case 8: // body: scope statement
#line 77 "src/parser.y"
                    {
        translation.close_scope();
        yylhs.value.as < Statements > ().push_back(std::move(yystack_[0].value.as < Statement > ()));
    }
#line 911 "build/windows/parser.cpp"
    break;

  case 9: // if_header: "if" '(' expression ')'
#line 84 "src/parser.y"
                          { yylhs.value.as < Expression > () = condition(std::move(yystack_[1].value.as < Expression > ())); }
#line 917 "build/windows/parser.cpp"
    break;

  case 10: // while_header: "while" '(' expression ')'
#line 88 "src/parser.y"
                             { yylhs.value.as < Expression > () = condition(std::move(yystack_[1].value.as < Expression > ())); }
#line 923 "build/windows/parser.cpp"
    break;

  case 11: // statement: '{' scope statements '}'
#line 92 "src/parser.y"
                             {
        translation.close_scope();
        yylhs.value.as < Statement > () = {Statement::Kind::block, std::nullopt, 0, std::move(yystack_[1].value.as < Statements > ()), {}};
    }
#line 932 "build/windows/parser.cpp"
    break;

  case 12: // statement: declaration ';'
#line 96 "src/parser.y"
                    {
        yylhs.value.as < Statement > () = {Statement::Kind::declaration, std::nullopt, yystack_[1].value.as < SymbolId > (), {}, {}};
    }
#line 940 "build/windows/parser.cpp"
    break;

  case 13: // statement: declaration '=' expression ';'
#line 99 "src/parser.y"
                                   {
        yylhs.value.as < Statement > () = translation.store(Statement::Kind::declaration, yystack_[3].value.as < SymbolId > (), std::move(yystack_[1].value.as < Expression > ()), yystack_[1].location.begin.line);
    }
#line 948 "build/windows/parser.cpp"
    break;

  case 14: // statement: "identificador" '=' expression ';'
#line 102 "src/parser.y"
                                  {
        const auto id = translation.lookup(yystack_[3].value.as < std::string > (), yystack_[3].location.begin.line);
        yylhs.value.as < Statement > () = translation.store(Statement::Kind::assignment, id, std::move(yystack_[1].value.as < Expression > ()), yystack_[1].location.begin.line);
    }
#line 957 "build/windows/parser.cpp"
    break;

  case 15: // statement: stream "<<" output "<<" endline ';'
#line 106 "src/parser.y"
                                      {
        yylhs.value.as < Statement > () = {Statement::Kind::print, std::move(yystack_[3].value.as < Expression > ()), 0, {}, {}};
    }
#line 965 "build/windows/parser.cpp"
    break;

  case 16: // statement: stream "<<" precision "<<" arithmetic "<<" precision "<<" endline ';'
#line 109 "src/parser.y"
                                                                      {
        if (yystack_[7].value.as < std::string > () != "17" || yystack_[3].value.as < std::string > () != "6") {
            throw TranslationError(ErrorKind::syntax, yystack_[7].location.begin.line,
                                   "se esperaba setprecision(17) y después setprecision(6)");
        }
        if (yystack_[5].value.as < Expression > ().type != Type::real) {
            throw TranslationError(ErrorKind::semantic, yystack_[5].location.begin.line, "setprecision requiere imprimir un double");
        }
        yylhs.value.as < Statement > () = {Statement::Kind::precise_print, std::move(yystack_[5].value.as < Expression > ()), 0, {}, {}};
    }
#line 980 "build/windows/parser.cpp"
    break;

  case 17: // statement: if_header body
#line 119 "src/parser.y"
                                         {
        yylhs.value.as < Statement > () = {Statement::Kind::conditional, std::move(yystack_[1].value.as < Expression > ()), 0, std::move(yystack_[0].value.as < Statements > ()), {}};
    }
#line 988 "build/windows/parser.cpp"
    break;

  case 18: // statement: if_header body "else" body
#line 122 "src/parser.y"
                             {
        yylhs.value.as < Statement > () = {Statement::Kind::conditional, std::move(yystack_[3].value.as < Expression > ()), 0, std::move(yystack_[2].value.as < Statements > ()), std::move(yystack_[0].value.as < Statements > ())};
    }
#line 996 "build/windows/parser.cpp"
    break;

  case 19: // statement: while_header body
#line 125 "src/parser.y"
                      {
        yylhs.value.as < Statement > () = {Statement::Kind::loop, std::move(yystack_[1].value.as < Expression > ()), 0, std::move(yystack_[0].value.as < Statements > ()), {}};
    }
#line 1004 "build/windows/parser.cpp"
    break;

  case 20: // declaration: type "identificador"
#line 131 "src/parser.y"
                    { yylhs.value.as < SymbolId > () = translation.declare(yystack_[1].value.as < Type > (), std::move(yystack_[0].value.as < std::string > ()), yystack_[0].location.begin.line); }
#line 1010 "build/windows/parser.cpp"
    break;

  case 21: // type: "int"
#line 135 "src/parser.y"
              { yylhs.value.as < Type > () = Type::integer; }
#line 1016 "build/windows/parser.cpp"
    break;

  case 22: // type: "long" "long"
#line 136 "src/parser.y"
              { yylhs.value.as < Type > () = Type::integer; }
#line 1022 "build/windows/parser.cpp"
    break;

  case 23: // type: "double"
#line 137 "src/parser.y"
              { yylhs.value.as < Type > () = Type::real; }
#line 1028 "build/windows/parser.cpp"
    break;

  case 24: // type: "bool"
#line 138 "src/parser.y"
              { yylhs.value.as < Type > () = Type::boolean; }
#line 1034 "build/windows/parser.cpp"
    break;

  case 25: // output: arithmetic
#line 142 "src/parser.y"
                  { yylhs.value.as < Expression > () = std::move(yystack_[0].value.as < Expression > ()); }
#line 1040 "build/windows/parser.cpp"
    break;

  case 26: // output: output_string
#line 143 "src/parser.y"
                  { yylhs.value.as < Expression > () = std::move(yystack_[0].value.as < Expression > ()); }
#line 1046 "build/windows/parser.cpp"
    break;

  case 27: // output_string: "cadena"
#line 147 "src/parser.y"
                          { yylhs.value.as < Expression > () = std::move(yystack_[0].value.as < Expression > ()); }
#line 1052 "build/windows/parser.cpp"
    break;

  case 28: // output_string: '(' output_string ')'
#line 148 "src/parser.y"
                          { yylhs.value.as < Expression > () = std::move(yystack_[1].value.as < Expression > ()); }
#line 1058 "build/windows/parser.cpp"
    break;

  case 33: // precision: "identificador" '(' "literal entero" ')'
#line 162 "src/parser.y"
                               {
        if (yystack_[3].value.as < std::string > () != "setprecision") {
            throw TranslationError(ErrorKind::syntax, yystack_[3].location.begin.line, "se esperaba setprecision");
        }
        yylhs.value.as < std::string > () = std::move(yystack_[1].value.as < std::string > ());
    }
#line 1069 "build/windows/parser.cpp"
    break;

  case 34: // expression: arithmetic
#line 171 "src/parser.y"
               { yylhs.value.as < Expression > () = std::move(yystack_[0].value.as < Expression > ()); }
#line 1075 "build/windows/parser.cpp"
    break;

  case 35: // expression: expression '<' expression
#line 172 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::less, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1081 "build/windows/parser.cpp"
    break;

  case 36: // expression: expression '>' expression
#line 173 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::greater, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1087 "build/windows/parser.cpp"
    break;

  case 37: // expression: expression "<=" expression
#line 174 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::less_equal, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1093 "build/windows/parser.cpp"
    break;

  case 38: // expression: expression ">=" expression
#line 175 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::greater_equal, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1099 "build/windows/parser.cpp"
    break;

  case 39: // expression: expression "==" expression
#line 176 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::equal, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1105 "build/windows/parser.cpp"
    break;

  case 40: // expression: expression "!=" expression
#line 177 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::not_equal, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1111 "build/windows/parser.cpp"
    break;

  case 41: // expression: expression "&&" expression
#line 178 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::logical_and, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1117 "build/windows/parser.cpp"
    break;

  case 42: // expression: expression "||" expression
#line 179 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::logical_or, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1123 "build/windows/parser.cpp"
    break;

  case 43: // arithmetic: "literal entero"
#line 183 "src/parser.y"
              { yylhs.value.as < Expression > () = integer_literal(yystack_[0].value.as < std::string > (), yystack_[0].location.begin.line); }
#line 1129 "build/windows/parser.cpp"
    break;

  case 44: // arithmetic: "literal double"
#line 184 "src/parser.y"
              { yylhs.value.as < Expression > () = real_literal(std::move(yystack_[0].value.as < std::string > ()), yystack_[0].location.begin.line); }
#line 1135 "build/windows/parser.cpp"
    break;

  case 45: // arithmetic: "true"
#line 185 "src/parser.y"
              { yylhs.value.as < Expression > () = boolean_literal(true); }
#line 1141 "build/windows/parser.cpp"
    break;

  case 46: // arithmetic: "false"
#line 186 "src/parser.y"
              { yylhs.value.as < Expression > () = boolean_literal(false); }
#line 1147 "build/windows/parser.cpp"
    break;

  case 47: // arithmetic: "identificador"
#line 187 "src/parser.y"
               { yylhs.value.as < Expression > () = translation.variable(yystack_[0].value.as < std::string > (), yystack_[0].location.begin.line); }
#line 1153 "build/windows/parser.cpp"
    break;

  case 48: // arithmetic: '(' expression ')'
#line 188 "src/parser.y"
                       { yylhs.value.as < Expression > () = std::move(yystack_[1].value.as < Expression > ()); }
#line 1159 "build/windows/parser.cpp"
    break;

  case 49: // arithmetic: "factorial" '(' expression ')'
#line 189 "src/parser.y"
                                 { yylhs.value.as < Expression > () = translation.factorial(std::move(yystack_[1].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1165 "build/windows/parser.cpp"
    break;

  case 50: // arithmetic: '-' arithmetic
#line 190 "src/parser.y"
                                { yylhs.value.as < Expression > () = translation.negate(std::move(yystack_[0].value.as < Expression > ())); }
#line 1171 "build/windows/parser.cpp"
    break;

  case 51: // arithmetic: '!' arithmetic
#line 191 "src/parser.y"
                   { yylhs.value.as < Expression > () = translation.logical_not(std::move(yystack_[0].value.as < Expression > ())); }
#line 1177 "build/windows/parser.cpp"
    break;

  case 52: // arithmetic: arithmetic '+' arithmetic
#line 192 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::add, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1183 "build/windows/parser.cpp"
    break;

  case 53: // arithmetic: arithmetic '-' arithmetic
#line 193 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::subtract, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1189 "build/windows/parser.cpp"
    break;

  case 54: // arithmetic: arithmetic '*' arithmetic
#line 194 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::multiply, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1195 "build/windows/parser.cpp"
    break;

  case 55: // arithmetic: arithmetic '/' arithmetic
#line 195 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Binary::divide, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ())); }
#line 1201 "build/windows/parser.cpp"
    break;


#line 1205 "build/windows/parser.cpp"

            default:
              break;
            }
        }
#if YY_EXCEPTIONS
      catch (const syntax_error& yyexc)
        {
          YYCDEBUG << "Caught exception: " << yyexc.what() << '\n';
          error (yyexc);
          YYERROR;
        }
#endif // YY_EXCEPTIONS
      YY_SYMBOL_PRINT ("-> $$ =", yylhs);
      yypop_ (yylen);
      yylen = 0;

      // Shift the result of the reduction.
      yypush_ (YY_NULLPTR, YY_MOVE (yylhs));
    }
    goto yynewstate;


  /*--------------------------------------.
  | yyerrlab -- here on detecting error.  |
  `--------------------------------------*/
  yyerrlab:
    // If not already recovering from an error, report this error.
    if (!yyerrstatus_)
      {
        ++yynerrs_;
        context yyctx (*this, yyla);
        report_syntax_error (yyctx);
      }


    yyerror_range[1].location = yyla.location;
    if (yyerrstatus_ == 3)
      {
        /* If just tried and failed to reuse lookahead token after an
           error, discard it.  */

        // Return failure if at end of input.
        if (yyla.kind () == symbol_kind::S_YYEOF)
          YYABORT;
        else if (!yyla.empty ())
          {
            yy_destroy_ ("Error: discarding", yyla);
            yyla.clear ();
          }
      }

    // Else will try to reuse lookahead token after shifting the error token.
    goto yyerrlab1;


  /*---------------------------------------------------.
  | yyerrorlab -- error raised explicitly by YYERROR.  |
  `---------------------------------------------------*/
  yyerrorlab:
    /* Pacify compilers when the user code never invokes YYERROR and
       the label yyerrorlab therefore never appears in user code.  */
    if (false)
      YYERROR;

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYERROR.  */
    yypop_ (yylen);
    yylen = 0;
    YY_STACK_PRINT ();
    goto yyerrlab1;


  /*-------------------------------------------------------------.
  | yyerrlab1 -- common code for both syntax error and YYERROR.  |
  `-------------------------------------------------------------*/
  yyerrlab1:
    yyerrstatus_ = 3;   // Each real token shifted decrements this.
    // Pop stack until we find a state that shifts the error token.
    for (;;)
      {
        yyn = yypact_[+yystack_[0].state];
        if (!yy_pact_value_is_default_ (yyn))
          {
            yyn += symbol_kind::S_YYerror;
            if (0 <= yyn && yyn <= yylast_
                && yycheck_[yyn] == symbol_kind::S_YYerror)
              {
                yyn = yytable_[yyn];
                if (0 < yyn)
                  break;
              }
          }

        // Pop the current state because it cannot handle the error token.
        if (yystack_.size () == 1)
          YYABORT;

        yyerror_range[1].location = yystack_[0].location;
        yy_destroy_ ("Error: popping", yystack_[0]);
        yypop_ ();
        YY_STACK_PRINT ();
      }
    {
      stack_symbol_type error_token;

      yyerror_range[2].location = yyla.location;
      YYLLOC_DEFAULT (error_token.location, yyerror_range, 2);

      // Shift the error token.
      yy_lac_discard_ ("error recovery");
      error_token.state = state_type (yyn);
      yypush_ ("Shifting", YY_MOVE (error_token));
    }
    goto yynewstate;


  /*-------------------------------------.
  | yyacceptlab -- YYACCEPT comes here.  |
  `-------------------------------------*/
  yyacceptlab:
    yyresult = 0;
    goto yyreturn;


  /*-----------------------------------.
  | yyabortlab -- YYABORT comes here.  |
  `-----------------------------------*/
  yyabortlab:
    yyresult = 1;
    goto yyreturn;


  /*-----------------------------------------------------.
  | yyreturn -- parsing is finished, return the result.  |
  `-----------------------------------------------------*/
  yyreturn:
    if (!yyla.empty ())
      yy_destroy_ ("Cleanup: discarding lookahead", yyla);

    /* Do not reclaim the symbols of the rule whose action triggered
       this YYABORT or YYACCEPT.  */
    yypop_ (yylen);
    YY_STACK_PRINT ();
    while (1 < yystack_.size ())
      {
        yy_destroy_ ("Cleanup: popping", yystack_[0]);
        yypop_ ();
      }

    return yyresult;
  }
#if YY_EXCEPTIONS
    catch (...)
      {
        YYCDEBUG << "Exception caught: cleaning lookahead and stack\n";
        // Do not try to display the values of the reclaimed symbols,
        // as their printers might throw an exception.
        if (!yyla.empty ())
          yy_destroy_ (YY_NULLPTR, yyla);

        while (1 < yystack_.size ())
          {
            yy_destroy_ (YY_NULLPTR, yystack_[0]);
            yypop_ ();
          }
        throw;
      }
#endif // YY_EXCEPTIONS
  }

  void
  Parser::error (const syntax_error& yyexc)
  {
    error (yyexc.location, yyexc.what ());
  }

  const char *
  Parser::symbol_name (symbol_kind_type yysymbol)
  {
    static const char *const yy_sname[] =
    {
    "end of file", "error", "invalid token", "int", "long", "double",
  "bool", "main", "using", "namespace", "std", "return", "if", "else",
  "while", "cout", "endl", "<<", "::", "true", "false", "factorial", "<=",
  ">=", "==", "!=", "&&", "||", "literal entero", "literal double",
  "identificador", "cadena", "IF_WITHOUT_ELSE", "'<'", "'>'", "'+'", "'-'",
  "'*'", "'/'", "'!'", "UMINUS", "'('", "')'", "'{'", "';'", "'}'", "'='",
  "$accept", "program", "preamble", "scope", "statements", "body",
  "if_header", "while_header", "statement", "declaration", "type",
  "output", "output_string", "stream", "endline", "precision",
  "expression", "arithmetic", YY_NULLPTR
    };
    return yy_sname[yysymbol];
  }



  // Parser::context.
  Parser::context::context (const Parser& yyparser, const symbol_type& yyla)
    : yyparser_ (yyparser)
    , yyla_ (yyla)
  {}

  int
  Parser::context::expected_tokens (symbol_kind_type yyarg[], int yyargn) const
  {
    // Actual number of expected tokens
    int yycount = 0;

#if YYDEBUG
    // Execute LAC once. We don't care if it is successful, we
    // only do it for the sake of debugging output.
    if (!yyparser_.yy_lac_established_)
      yyparser_.yy_lac_check_ (yyla_.kind ());
#endif

    for (int yyx = 0; yyx < YYNTOKENS; ++yyx)
      {
        symbol_kind_type yysym = YY_CAST (symbol_kind_type, yyx);
        if (yysym != symbol_kind::S_YYerror
            && yysym != symbol_kind::S_YYUNDEF
            && yyparser_.yy_lac_check_ (yysym))
          {
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = yysym;
          }
      }
    if (yyarg && yycount == 0 && 0 < yyargn)
      yyarg[0] = symbol_kind::S_YYEMPTY;
    return yycount;
  }




  bool
  Parser::yy_lac_check_ (symbol_kind_type yytoken) const
  {
    // Logically, the yylac_stack's lifetime is confined to this function.
    // Clear it, to get rid of potential left-overs from previous call.
    yylac_stack_.clear ();
    // Reduce until we encounter a shift and thereby accept the token.
#if YYDEBUG
    YYCDEBUG << "LAC: checking lookahead " << symbol_name (yytoken) << ':';
#endif
    std::ptrdiff_t lac_top = 0;
    while (true)
      {
        state_type top_state = (yylac_stack_.empty ()
                                ? yystack_[lac_top].state
                                : yylac_stack_.back ());
        int yyrule = yypact_[+top_state];
        if (yy_pact_value_is_default_ (yyrule)
            || (yyrule += yytoken) < 0 || yylast_ < yyrule
            || yycheck_[yyrule] != yytoken)
          {
            // Use the default action.
            yyrule = yydefact_[+top_state];
            if (yyrule == 0)
              {
                YYCDEBUG << " Err\n";
                return false;
              }
          }
        else
          {
            // Use the action from yytable.
            yyrule = yytable_[yyrule];
            if (yy_table_value_is_error_ (yyrule))
              {
                YYCDEBUG << " Err\n";
                return false;
              }
            if (0 < yyrule)
              {
                YYCDEBUG << " S" << yyrule << '\n';
                return true;
              }
            yyrule = -yyrule;
          }
        // By now we know we have to simulate a reduce.
        YYCDEBUG << " R" << yyrule - 1;
        // Pop the corresponding number of values from the stack.
        {
          std::ptrdiff_t yylen = yyr2_[yyrule];
          // First pop from the LAC stack as many tokens as possible.
          std::ptrdiff_t lac_size = std::ptrdiff_t (yylac_stack_.size ());
          if (yylen < lac_size)
            {
              yylac_stack_.resize (std::size_t (lac_size - yylen));
              yylen = 0;
            }
          else if (lac_size)
            {
              yylac_stack_.clear ();
              yylen -= lac_size;
            }
          // Only afterwards look at the main stack.
          // We simulate popping elements by incrementing lac_top.
          lac_top += yylen;
        }
        // Keep top_state in sync with the updated stack.
        top_state = (yylac_stack_.empty ()
                     ? yystack_[lac_top].state
                     : yylac_stack_.back ());
        // Push the resulting state of the reduction.
        state_type state = yy_lr_goto_state_ (top_state, yyr1_[yyrule]);
        YYCDEBUG << " G" << int (state);
        yylac_stack_.push_back (state);
      }
  }

  // Establish the initial context if no initial context currently exists.
  bool
  Parser::yy_lac_establish_ (symbol_kind_type yytoken)
  {
    /* Establish the initial context for the current lookahead if no initial
       context is currently established.

       We define a context as a snapshot of the parser stacks.  We define
       the initial context for a lookahead as the context in which the
       parser initially examines that lookahead in order to select a
       syntactic action.  Thus, if the lookahead eventually proves
       syntactically unacceptable (possibly in a later context reached via a
       series of reductions), the initial context can be used to determine
       the exact set of tokens that would be syntactically acceptable in the
       lookahead's place.  Moreover, it is the context after which any
       further semantic actions would be erroneous because they would be
       determined by a syntactically unacceptable token.

       yy_lac_establish_ should be invoked when a reduction is about to be
       performed in an inconsistent state (which, for the purposes of LAC,
       includes consistent states that don't know they're consistent because
       their default reductions have been disabled).

       For parse.lac=full, the implementation of yy_lac_establish_ is as
       follows.  If no initial context is currently established for the
       current lookahead, then check if that lookahead can eventually be
       shifted if syntactic actions continue from the current context.  */
    if (yy_lac_established_)
      return true;
    else
      {
#if YYDEBUG
        YYCDEBUG << "LAC: initial context established for "
                 << symbol_name (yytoken) << '\n';
#endif
        yy_lac_established_ = true;
        return yy_lac_check_ (yytoken);
      }
  }

  // Discard any previous initial lookahead context.
  void
  Parser::yy_lac_discard_ (const char* event)
  {
   /* Discard any previous initial lookahead context because of Event,
      which may be a lookahead change or an invalidation of the currently
      established initial context for the current lookahead.

      The most common example of a lookahead change is a shift.  An example
      of both cases is syntax error recovery.  That is, a syntax error
      occurs when the lookahead is syntactically erroneous for the
      currently established initial context, so error recovery manipulates
      the parser stacks to try to find a new initial context in which the
      current lookahead is syntactically acceptable.  If it fails to find
      such a context, it discards the lookahead.  */
    if (yy_lac_established_)
      {
        YYCDEBUG << "LAC: initial context discarded due to "
                 << event << '\n';
        yy_lac_established_ = false;
      }
  }




  const signed char Parser::yypact_ninf_ = -46;

  const signed char Parser::yytable_ninf_ = -1;

  const short
  Parser::yypact_[] =
  {
     -46,    11,    27,   -46,    21,     9,    -5,    28,    -3,    -4,
       8,   -46,   -46,   -46,    62,   -46,    48,   -46,   -46,    45,
      41,    29,    30,   -46,    32,   -46,   -46,   -46,   -46,   -25,
      55,    58,   -46,    72,    49,   107,   107,   107,   -46,    76,
      83,   -46,   -46,   107,   -46,    79,   -46,    44,   -46,   -46,
      56,   -46,   -46,   -46,   107,   107,   107,   153,    66,   166,
     127,    19,   -46,   -46,   140,    70,   -46,    93,    99,   -46,
     100,    66,   -46,   107,   -46,   -46,   179,   107,   107,   107,
     107,   107,   107,   107,   107,   -46,   107,   107,   107,   107,
     -46,   -46,   -46,   -46,   -46,    97,    88,    16,   107,   192,
     -46,   -46,   -46,    61,    61,   -17,   205,   -46,   -46,   -34,
     -34,   -46,   -46,    89,   -46,   115,   -46,    94,    10,   -46,
     -46,   123,   -46,   110,   -46,    70,   124,    16,    98,   -46
  };

  const signed char
  Parser::yydefact_[] =
  {
       3,     0,     0,     1,     0,     0,     0,     0,     0,     0,
       0,     4,     5,     6,     0,    21,     0,    23,    24,     0,
       0,     0,     0,    29,     0,     5,     5,     5,     7,     0,
       0,     0,    22,     0,     0,     0,     0,     0,     6,     0,
      17,    19,    12,     0,    20,     0,    30,     0,    45,    46,
       0,    43,    44,    47,     0,     0,     0,     0,    34,     0,
       0,     0,     8,     5,     0,    47,    27,     0,     0,    26,
       0,    25,     2,     0,    50,    51,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     9,     0,     0,     0,     0,
      10,    14,    11,    18,    13,     0,     0,     0,     0,     0,
      48,    37,    38,    39,    40,    41,    42,    35,    36,    52,
      53,    54,    55,     0,    28,     0,    31,     0,     0,    49,
      33,     0,    15,     0,    32,     0,     0,     0,     0,    16
  };

  const signed char
  Parser::yypgoto_[] =
  {
     -46,   -46,   -46,   -10,   106,   -26,   -46,   -46,   108,   -46,
     -46,   -46,    78,   -46,    31,    33,   -23,   -45
  };

  const signed char
  Parser::yydefgoto_[] =
  {
       0,     1,     2,    39,    14,    40,    26,    27,    28,    29,
      30,    68,    69,    31,   117,    70,    76,    58
  };

  const unsigned char
  Parser::yytable_[] =
  {
      71,    41,    13,    88,    89,    77,    78,    79,    80,    74,
      75,     3,    57,    59,    60,    38,    83,    84,     7,    42,
      64,    43,    15,    16,    17,    18,   115,   123,     6,    19,
       4,    21,   116,    22,    23,     5,     8,    93,     9,    10,
      11,   109,   110,   111,   112,    86,    87,    88,    89,    24,
      99,    12,    32,   118,   101,   102,   103,   104,   105,   106,
     107,   108,    25,    33,    92,    15,    16,    17,    18,    34,
      35,    36,    19,    20,    21,    45,    22,    23,    37,    15,
      16,    17,    18,    77,    78,    44,    19,    46,    21,    72,
      22,    23,    24,    47,    83,    84,    63,    73,    48,    49,
      50,    86,    87,    88,    89,    25,    24,    51,    52,    65,
      66,    95,    48,    49,    50,    54,    97,    98,    55,    25,
      67,    51,    52,    53,    66,   113,    48,    49,    50,    54,
     114,   120,    55,   121,    67,    51,    52,    53,   122,   124,
     125,   127,   129,    54,    61,    96,    55,    62,    56,    77,
      78,    79,    80,    81,    82,     0,   126,     0,   128,     0,
      83,    84,    77,    78,    79,    80,    81,    82,     0,     0,
       0,    91,     0,    83,    84,    77,    78,    79,    80,    81,
      82,     0,     0,     0,    94,     0,    83,    84,    77,    78,
      79,    80,    81,    82,     0,    85,     0,     0,     0,    83,
      84,    77,    78,    79,    80,    81,    82,     0,    90,     0,
       0,     0,    83,    84,    77,    78,    79,    80,    81,    82,
       0,   100,     0,     0,     0,    83,    84,    77,    78,    79,
      80,    81,     0,     0,   119,     0,     0,     0,    83,    84
  };

  const signed char
  Parser::yycheck_[] =
  {
      45,    27,    12,    37,    38,    22,    23,    24,    25,    54,
      55,     0,    35,    36,    37,    25,    33,    34,     9,    44,
      43,    46,     3,     4,     5,     6,    10,    17,     7,    10,
       3,    12,    16,    14,    15,     8,    41,    63,    10,    42,
      44,    86,    87,    88,    89,    35,    36,    37,    38,    30,
      73,    43,     4,    98,    77,    78,    79,    80,    81,    82,
      83,    84,    43,    18,    45,     3,     4,     5,     6,    28,
      41,    41,    10,    11,    12,    17,    14,    15,    46,     3,
       4,     5,     6,    22,    23,    30,    10,    15,    12,    45,
      14,    15,    30,    44,    33,    34,    13,    41,    19,    20,
      21,    35,    36,    37,    38,    43,    30,    28,    29,    30,
      31,    41,    19,    20,    21,    36,    17,    17,    39,    43,
      41,    28,    29,    30,    31,    28,    19,    20,    21,    36,
      42,    42,    39,    18,    41,    28,    29,    30,    44,    16,
      30,    17,    44,    36,    38,    67,    39,    39,    41,    22,
      23,    24,    25,    26,    27,    -1,   123,    -1,   127,    -1,
      33,    34,    22,    23,    24,    25,    26,    27,    -1,    -1,
      -1,    44,    -1,    33,    34,    22,    23,    24,    25,    26,
      27,    -1,    -1,    -1,    44,    -1,    33,    34,    22,    23,
      24,    25,    26,    27,    -1,    42,    -1,    -1,    -1,    33,
      34,    22,    23,    24,    25,    26,    27,    -1,    42,    -1,
      -1,    -1,    33,    34,    22,    23,    24,    25,    26,    27,
      -1,    42,    -1,    -1,    -1,    33,    34,    22,    23,    24,
      25,    26,    -1,    -1,    42,    -1,    -1,    -1,    33,    34
  };

  const signed char
  Parser::yystos_[] =
  {
       0,    48,    49,     0,     3,     8,     7,     9,    41,    10,
      42,    44,    43,    50,    51,     3,     4,     5,     6,    10,
      11,    12,    14,    15,    30,    43,    53,    54,    55,    56,
      57,    60,     4,    18,    28,    41,    41,    46,    50,    50,
      52,    52,    44,    46,    30,    17,    15,    44,    19,    20,
      21,    28,    29,    30,    36,    39,    41,    63,    64,    63,
      63,    51,    55,    13,    63,    30,    31,    41,    58,    59,
      62,    64,    45,    41,    64,    64,    63,    22,    23,    24,
      25,    26,    27,    33,    34,    42,    35,    36,    37,    38,
      42,    44,    45,    52,    44,    41,    59,    17,    17,    63,
      42,    63,    63,    63,    63,    63,    63,    63,    63,    64,
      64,    64,    64,    28,    42,    10,    16,    61,    64,    42,
      42,    18,    44,    17,    16,    30,    62,    17,    61,    44
  };

  const signed char
  Parser::yyr1_[] =
  {
       0,    47,    48,    49,    49,    50,    51,    51,    52,    53,
      54,    55,    55,    55,    55,    55,    55,    55,    55,    55,
      56,    57,    57,    57,    57,    58,    58,    59,    59,    60,
      60,    61,    61,    62,    63,    63,    63,    63,    63,    63,
      63,    63,    63,    64,    64,    64,    64,    64,    64,    64,
      64,    64,    64,    64,    64,    64
  };

  const signed char
  Parser::yyr2_[] =
  {
       0,     2,    12,     0,     5,     0,     0,     2,     2,     4,
       4,     4,     2,     4,     4,     6,    10,     2,     4,     2,
       2,     1,     2,     1,     1,     1,     1,     1,     3,     1,
       3,     1,     3,     4,     1,     3,     3,     3,     3,     3,
       3,     3,     3,     1,     1,     1,     1,     1,     3,     4,
       2,     2,     3,     3,     3,     3
  };




#if YYDEBUG
  const unsigned char
  Parser::yyrline_[] =
  {
       0,    50,    50,    60,    61,    65,    69,    70,    77,    84,
      88,    92,    96,    99,   102,   106,   109,   119,   122,   125,
     131,   135,   136,   137,   138,   142,   143,   147,   148,   152,
     153,   157,   158,   162,   171,   172,   173,   174,   175,   176,
     177,   178,   179,   183,   184,   185,   186,   187,   188,   189,
     190,   191,   192,   193,   194,   195
  };

  void
  Parser::yy_stack_print_ () const
  {
    *yycdebug_ << "Stack now";
    for (stack_type::const_iterator
           i = yystack_.begin (),
           i_end = yystack_.end ();
         i != i_end; ++i)
      *yycdebug_ << ' ' << int (i->state);
    *yycdebug_ << '\n';
  }

  void
  Parser::yy_reduce_print_ (int yyrule) const
  {
    int yylno = yyrline_[yyrule];
    int yynrhs = yyr2_[yyrule];
    // Print the symbols being reduced, and their result.
    *yycdebug_ << "Reducing stack by rule " << yyrule - 1
               << " (line " << yylno << "):\n";
    // The symbols being reduced.
    for (int yyi = 0; yyi < yynrhs; yyi++)
      YY_SYMBOL_PRINT ("   $" << yyi + 1 << " =",
                       yystack_[(yynrhs) - (yyi + 1)]);
  }
#endif // YYDEBUG

  Parser::symbol_kind_type
  Parser::yytranslate_ (int t) YY_NOEXCEPT
  {
    // YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to
    // TOKEN-NUM as returned by yylex.
    static
    const signed char
    translate_table[] =
    {
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    39,     2,     2,     2,     2,     2,     2,
      41,    42,    37,    35,     2,    36,     2,    38,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,    44,
      33,    46,    34,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    43,     2,    45,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    40
    };
    // Last valid token kind.
    const int code_max = 288;

    if (t <= 0)
      return symbol_kind::S_YYEOF;
    else if (t <= code_max)
      return static_cast <symbol_kind_type> (translate_table[t]);
    else
      return symbol_kind::S_YYUNDEF;
  }

#line 3 "src/parser.y"
} // cpp2py
#line 1835 "build/windows/parser.cpp"

#line 198 "src/parser.y"


void cpp2py::Parser::report_syntax_error(const context& issue) const {
    const auto token = issue.token();
    std::string message = token == symbol_kind::S_YYEOF
        ? "fin de entrada inesperado"
        : "símbolo inesperado " + std::string(symbol_name(token));
    symbol_kind_type expected[4];
    const auto count = issue.expected_tokens(expected, 4);
    for (int i = 0; i < count; ++i) {
        message += i == 0 ? "; se esperaba " : " o ";
        message += symbol_name(expected[i]);
    }
    throw TranslationError(ErrorKind::syntax, issue.location().begin.line, message);
}

void cpp2py::Parser::error(const location_type& location, const std::string& message) {
    throw TranslationError(ErrorKind::syntax, location.begin.line, message);
}
