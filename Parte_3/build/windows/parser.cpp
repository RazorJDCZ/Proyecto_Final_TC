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
namespace py2cpp {
#line 137 "build/windows/parser.cpp"

  /// Build a parser object.
  Parser::Parser (Translation& translation_yyarg, Layout& layout_yyarg)
#if YYDEBUG
    : yydebug_ (false),
      yycdebug_ (&std::cerr),
#else
    :
#endif
      yy_lac_established_ (false),
      translation (translation_yyarg),
      layout (layout_yyarg)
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
      case symbol_kind::S_comparands: // comparands
        value.copy< Comparison > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.copy< Expression > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_comparator: // comparator
        value.copy< Op > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statement: // statement
      case symbol_kind::S_simple_statement: // simple_statement
        value.copy< Statement > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_suite: // suite
      case symbol_kind::S_alternatives: // alternatives
        value.copy< Statements > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // "identificador"
      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal float"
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
      case symbol_kind::S_comparands: // comparands
        value.move< Comparison > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.move< Expression > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_comparator: // comparator
        value.move< Op > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_statement: // statement
      case symbol_kind::S_simple_statement: // simple_statement
        value.move< Statement > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_suite: // suite
      case symbol_kind::S_alternatives: // alternatives
        value.move< Statements > (YY_MOVE (s.value));
        break;

      case symbol_kind::S_ID: // "identificador"
      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal float"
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
      case symbol_kind::S_comparands: // comparands
        value.YY_MOVE_OR_COPY< Comparison > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.YY_MOVE_OR_COPY< Expression > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_comparator: // comparator
        value.YY_MOVE_OR_COPY< Op > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statement: // statement
      case symbol_kind::S_simple_statement: // simple_statement
        value.YY_MOVE_OR_COPY< Statement > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_suite: // suite
      case symbol_kind::S_alternatives: // alternatives
        value.YY_MOVE_OR_COPY< Statements > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // "identificador"
      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal float"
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
      case symbol_kind::S_comparands: // comparands
        value.move< Comparison > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.move< Expression > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_comparator: // comparator
        value.move< Op > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statement: // statement
      case symbol_kind::S_simple_statement: // simple_statement
        value.move< Statement > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_suite: // suite
      case symbol_kind::S_alternatives: // alternatives
        value.move< Statements > (YY_MOVE (that.value));
        break;

      case symbol_kind::S_ID: // "identificador"
      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal float"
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
      case symbol_kind::S_comparands: // comparands
        value.copy< Comparison > (that.value);
        break;

      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.copy< Expression > (that.value);
        break;

      case symbol_kind::S_comparator: // comparator
        value.copy< Op > (that.value);
        break;

      case symbol_kind::S_statement: // statement
      case symbol_kind::S_simple_statement: // simple_statement
        value.copy< Statement > (that.value);
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_suite: // suite
      case symbol_kind::S_alternatives: // alternatives
        value.copy< Statements > (that.value);
        break;

      case symbol_kind::S_ID: // "identificador"
      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal float"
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
      case symbol_kind::S_comparands: // comparands
        value.move< Comparison > (that.value);
        break;

      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        value.move< Expression > (that.value);
        break;

      case symbol_kind::S_comparator: // comparator
        value.move< Op > (that.value);
        break;

      case symbol_kind::S_statement: // statement
      case symbol_kind::S_simple_statement: // simple_statement
        value.move< Statement > (that.value);
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_suite: // suite
      case symbol_kind::S_alternatives: // alternatives
        value.move< Statements > (that.value);
        break;

      case symbol_kind::S_ID: // "identificador"
      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal float"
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
            yyla.kind_ = yytranslate_ (yylex (&yyla.value, &yyla.location, layout));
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
      case symbol_kind::S_comparands: // comparands
        yylhs.value.emplace< Comparison > ();
        break;

      case symbol_kind::S_STRING: // "cadena"
      case symbol_kind::S_output: // output
      case symbol_kind::S_output_string: // output_string
      case symbol_kind::S_expression: // expression
      case symbol_kind::S_arithmetic: // arithmetic
        yylhs.value.emplace< Expression > ();
        break;

      case symbol_kind::S_comparator: // comparator
        yylhs.value.emplace< Op > ();
        break;

      case symbol_kind::S_statement: // statement
      case symbol_kind::S_simple_statement: // simple_statement
        yylhs.value.emplace< Statement > ();
        break;

      case symbol_kind::S_statements: // statements
      case symbol_kind::S_suite: // suite
      case symbol_kind::S_alternatives: // alternatives
        yylhs.value.emplace< Statements > ();
        break;

      case symbol_kind::S_ID: // "identificador"
      case symbol_kind::S_INTEGER: // "literal entero"
      case symbol_kind::S_REAL: // "literal float"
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
  case 2: // program: optional_import statements
#line 47 "src/parser.y"
                               { translation.set_program(std::move(yystack_[0].value.as < Statements > ())); }
#line 869 "build/windows/parser.cpp"
    break;

  case 4: // optional_import: "from" "identificador" "import" "factorial" "fin de línea"
#line 52 "src/parser.y"
                                     { translation.import_factorial(yystack_[3].value.as < std::string > (), yystack_[3].location.begin.line); }
#line 875 "build/windows/parser.cpp"
    break;

  case 5: // statements: %empty
#line 56 "src/parser.y"
           { yylhs.value.as < Statements > () = {}; }
#line 881 "build/windows/parser.cpp"
    break;

  case 6: // statements: statements statement
#line 57 "src/parser.y"
                         {
        yystack_[1].value.as < Statements > ().push_back(std::move(yystack_[0].value.as < Statement > ()));
        yylhs.value.as < Statements > () = std::move(yystack_[1].value.as < Statements > ());
    }
#line 890 "build/windows/parser.cpp"
    break;

  case 7: // statement: simple_statement "fin de línea"
#line 64 "src/parser.y"
                             { yylhs.value.as < Statement > () = std::move(yystack_[1].value.as < Statement > ()); }
#line 896 "build/windows/parser.cpp"
    break;

  case 8: // statement: "if" expression ':' suite alternatives
#line 65 "src/parser.y"
                                         {
        yylhs.value.as < Statement > () = {Statement::Kind::conditional, condition(std::move(yystack_[3].value.as < Expression > ())), 0, std::move(yystack_[1].value.as < Statements > ()), std::move(yystack_[0].value.as < Statements > ())};
    }
#line 904 "build/windows/parser.cpp"
    break;

  case 9: // statement: "while" expression ':' suite
#line 68 "src/parser.y"
                               {
        yylhs.value.as < Statement > () = {Statement::Kind::loop, condition(std::move(yystack_[2].value.as < Expression > ())), 0, std::move(yystack_[0].value.as < Statements > ()), {}};
    }
#line 912 "build/windows/parser.cpp"
    break;

  case 10: // suite: "fin de línea" "INDENT" statements "DEDENT"
#line 74 "src/parser.y"
                                     { yylhs.value.as < Statements > () = std::move(yystack_[1].value.as < Statements > ()); }
#line 918 "build/windows/parser.cpp"
    break;

  case 11: // suite: simple_statement "fin de línea"
#line 75 "src/parser.y"
                             { yylhs.value.as < Statements > ().push_back(std::move(yystack_[1].value.as < Statement > ())); }
#line 924 "build/windows/parser.cpp"
    break;

  case 12: // alternatives: %empty
#line 79 "src/parser.y"
           { yylhs.value.as < Statements > () = {}; }
#line 930 "build/windows/parser.cpp"
    break;

  case 13: // alternatives: "else" ':' suite
#line 80 "src/parser.y"
                   { yylhs.value.as < Statements > () = std::move(yystack_[0].value.as < Statements > ()); }
#line 936 "build/windows/parser.cpp"
    break;

  case 14: // alternatives: "elif" expression ':' suite alternatives
#line 81 "src/parser.y"
                                           {
        yylhs.value.as < Statements > ().push_back({Statement::Kind::conditional, condition(std::move(yystack_[3].value.as < Expression > ())), 0,
                       std::move(yystack_[1].value.as < Statements > ()), std::move(yystack_[0].value.as < Statements > ())});
    }
#line 945 "build/windows/parser.cpp"
    break;

  case 15: // simple_statement: "pass"
#line 88 "src/parser.y"
         { yylhs.value.as < Statement > () = {}; }
#line 951 "build/windows/parser.cpp"
    break;

  case 16: // simple_statement: "identificador" '=' expression
#line 89 "src/parser.y"
                      { yylhs.value.as < Statement > () = translation.assign(std::move(yystack_[2].value.as < std::string > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[2].location.begin.line); }
#line 957 "build/windows/parser.cpp"
    break;

  case 17: // simple_statement: "print" '(' output ')'
#line 90 "src/parser.y"
                         {
        yylhs.value.as < Statement > () = {Statement::Kind::print, checked(std::move(yystack_[1].value.as < Expression > ())), 0, {}, {}};
    }
#line 965 "build/windows/parser.cpp"
    break;

  case 18: // simple_statement: "print" '(' "identificador" '(' expression ',' "cadena" ')' ')'
#line 93 "src/parser.y"
                                                   {
        yylhs.value.as < Statement > () = translation.formatted_print(yystack_[6].value.as < std::string > (), std::move(yystack_[4].value.as < Expression > ()), yystack_[2].value.as < Expression > (), yystack_[6].location.begin.line);
    }
#line 973 "build/windows/parser.cpp"
    break;

  case 19: // output: expression
#line 99 "src/parser.y"
                  { yylhs.value.as < Expression > () = std::move(yystack_[0].value.as < Expression > ()); }
#line 979 "build/windows/parser.cpp"
    break;

  case 20: // output: output_string
#line 100 "src/parser.y"
                  { yylhs.value.as < Expression > () = std::move(yystack_[0].value.as < Expression > ()); }
#line 985 "build/windows/parser.cpp"
    break;

  case 21: // output_string: "cadena"
#line 104 "src/parser.y"
                          { yylhs.value.as < Expression > () = std::move(yystack_[0].value.as < Expression > ()); }
#line 991 "build/windows/parser.cpp"
    break;

  case 22: // output_string: '(' output_string ')'
#line 105 "src/parser.y"
                          { yylhs.value.as < Expression > () = std::move(yystack_[1].value.as < Expression > ()); }
#line 997 "build/windows/parser.cpp"
    break;

  case 23: // expression: comparands
#line 109 "src/parser.y"
               { yylhs.value.as < Expression > () = translation.compare(std::move(yystack_[0].value.as < Comparison > ())); }
#line 1003 "build/windows/parser.cpp"
    break;

  case 24: // expression: "not" expression
#line 110 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.logical_not(std::move(yystack_[0].value.as < Expression > ())); }
#line 1009 "build/windows/parser.cpp"
    break;

  case 25: // expression: expression "and" expression
#line 111 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Op::logical_and, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1015 "build/windows/parser.cpp"
    break;

  case 26: // expression: expression "or" expression
#line 112 "src/parser.y"
                              { yylhs.value.as < Expression > () = translation.binary(Op::logical_or, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1021 "build/windows/parser.cpp"
    break;

  case 27: // comparands: arithmetic
#line 116 "src/parser.y"
               { yylhs.value.as < Comparison > ().operands.push_back(std::move(yystack_[0].value.as < Expression > ())); }
#line 1027 "build/windows/parser.cpp"
    break;

  case 28: // comparands: comparands comparator arithmetic
#line 117 "src/parser.y"
                                     {
        yystack_[2].value.as < Comparison > ().operators.push_back(yystack_[1].value.as < Op > ());
        yystack_[2].value.as < Comparison > ().operands.push_back(std::move(yystack_[0].value.as < Expression > ()));
        yylhs.value.as < Comparison > () = std::move(yystack_[2].value.as < Comparison > ());
    }
#line 1037 "build/windows/parser.cpp"
    break;

  case 29: // comparator: '<'
#line 125 "src/parser.y"
        { yylhs.value.as < Op > () = Op::less; }
#line 1043 "build/windows/parser.cpp"
    break;

  case 30: // comparator: "<="
#line 126 "src/parser.y"
        { yylhs.value.as < Op > () = Op::less_equal; }
#line 1049 "build/windows/parser.cpp"
    break;

  case 31: // comparator: '>'
#line 127 "src/parser.y"
        { yylhs.value.as < Op > () = Op::greater; }
#line 1055 "build/windows/parser.cpp"
    break;

  case 32: // comparator: ">="
#line 128 "src/parser.y"
        { yylhs.value.as < Op > () = Op::greater_equal; }
#line 1061 "build/windows/parser.cpp"
    break;

  case 33: // comparator: "=="
#line 129 "src/parser.y"
        { yylhs.value.as < Op > () = Op::equal; }
#line 1067 "build/windows/parser.cpp"
    break;

  case 34: // comparator: "!="
#line 130 "src/parser.y"
        { yylhs.value.as < Op > () = Op::not_equal; }
#line 1073 "build/windows/parser.cpp"
    break;

  case 35: // arithmetic: "literal entero"
#line 134 "src/parser.y"
            { yylhs.value.as < Expression > () = parse_integer(yystack_[0].value.as < std::string > (), yystack_[0].location.begin.line); }
#line 1079 "build/windows/parser.cpp"
    break;

  case 36: // arithmetic: "literal float"
#line 135 "src/parser.y"
            { yylhs.value.as < Expression > () = parse_real(std::move(yystack_[0].value.as < std::string > ()), yystack_[0].location.begin.line); }
#line 1085 "build/windows/parser.cpp"
    break;

  case 37: // arithmetic: "True"
#line 136 "src/parser.y"
            { yylhs.value.as < Expression > () = parse_boolean(true, yystack_[0].location.begin.line); }
#line 1091 "build/windows/parser.cpp"
    break;

  case 38: // arithmetic: "False"
#line 137 "src/parser.y"
            { yylhs.value.as < Expression > () = parse_boolean(false, yystack_[0].location.begin.line); }
#line 1097 "build/windows/parser.cpp"
    break;

  case 39: // arithmetic: "identificador"
#line 138 "src/parser.y"
            { yylhs.value.as < Expression > () = translation.variable(yystack_[0].value.as < std::string > (), yystack_[0].location.begin.line); }
#line 1103 "build/windows/parser.cpp"
    break;

  case 40: // arithmetic: '(' expression ')'
#line 139 "src/parser.y"
                       { yylhs.value.as < Expression > () = std::move(yystack_[1].value.as < Expression > ()); }
#line 1109 "build/windows/parser.cpp"
    break;

  case 41: // arithmetic: "factorial" '(' expression ')'
#line 140 "src/parser.y"
                                 { yylhs.value.as < Expression > () = translation.factorial(std::move(yystack_[1].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1115 "build/windows/parser.cpp"
    break;

  case 42: // arithmetic: '-' arithmetic
#line 141 "src/parser.y"
                                 { yylhs.value.as < Expression > () = translation.negate(std::move(yystack_[0].value.as < Expression > ())); }
#line 1121 "build/windows/parser.cpp"
    break;

  case 43: // arithmetic: arithmetic '+' arithmetic
#line 142 "src/parser.y"
                                { yylhs.value.as < Expression > () = translation.binary(Op::add, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1127 "build/windows/parser.cpp"
    break;

  case 44: // arithmetic: arithmetic '-' arithmetic
#line 143 "src/parser.y"
                                { yylhs.value.as < Expression > () = translation.binary(Op::subtract, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1133 "build/windows/parser.cpp"
    break;

  case 45: // arithmetic: arithmetic '*' arithmetic
#line 144 "src/parser.y"
                                { yylhs.value.as < Expression > () = translation.binary(Op::multiply, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1139 "build/windows/parser.cpp"
    break;

  case 46: // arithmetic: arithmetic '/' arithmetic
#line 145 "src/parser.y"
                                { yylhs.value.as < Expression > () = translation.binary(Op::divide, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1145 "build/windows/parser.cpp"
    break;

  case 47: // arithmetic: arithmetic "//" arithmetic
#line 146 "src/parser.y"
                                { yylhs.value.as < Expression > () = translation.binary(Op::floor_divide, std::move(yystack_[2].value.as < Expression > ()), std::move(yystack_[0].value.as < Expression > ()), yystack_[1].location.begin.line); }
#line 1151 "build/windows/parser.cpp"
    break;


#line 1155 "build/windows/parser.cpp"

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
    "end of file", "error", "invalid token", "fin de línea", "INDENT",
  "DEDENT", "if", "elif", "else", "while", "pass", "from", "import",
  "factorial", "print", "or", "and", "not", "//", "<=", ">=", "==", "!=",
  "True", "False", "identificador", "literal entero", "literal float",
  "cadena", "'+'", "'-'", "'*'", "'/'", "UMINUS", "':'", "'='", "'('",
  "')'", "','", "'<'", "'>'", "$accept", "program", "optional_import",
  "statements", "statement", "suite", "alternatives", "simple_statement",
  "output", "output_string", "expression", "comparands", "comparator",
  "arithmetic", YY_NULLPTR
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




  const signed char Parser::yypact_ninf_ = -50;

  const signed char Parser::yytable_ninf_ = -1;

  const signed char
  Parser::yypact_[] =
  {
       2,   -18,    20,   -50,    17,   -50,   101,    27,    51,    51,
     -50,     6,    12,   -50,    57,    58,    33,    51,   -50,   -50,
     -50,   -50,   -50,    67,    51,    68,    79,    98,    80,    -9,
      51,   -50,   -50,    51,   -50,   -50,     9,    51,    51,    45,
     -50,   -50,   -50,   -50,   -50,   -50,    67,    67,    67,    67,
      67,    67,    45,    35,   -50,    26,    28,   -50,    -4,    -4,
      29,   -50,    47,   -50,    69,    50,    82,    98,   -50,   104,
     104,   -50,   -50,   -50,    51,    49,   -50,   -50,   -50,    51,
      48,   -50,   -50,   -10,   -50,    99,   105,    45,    60,   -50,
      45,   -50,    52,    50,    75,   -50,   -50
  };

  const signed char
  Parser::yydefact_[] =
  {
       3,     0,     0,     5,     0,     1,     2,     0,     0,     0,
      15,     0,     0,     6,     0,     0,     0,     0,    37,    38,
      39,    35,    36,     0,     0,     0,    23,    27,     0,     0,
       0,     7,     4,     0,    24,    42,     0,     0,     0,     0,
      30,    32,    33,    34,    29,    31,     0,     0,     0,     0,
       0,     0,     0,    39,    21,     0,     0,    20,    19,    16,
       0,    40,    26,    25,     0,    12,     0,    28,    47,    43,
      44,    45,    46,     9,     0,     0,    17,    41,     5,     0,
       0,     8,    11,     0,    22,     0,     0,     0,     0,    10,
       0,    13,     0,    12,     0,    14,    18
  };

  const signed char
  Parser::yypgoto_[] =
  {
     -50,   -50,   -50,    39,   -50,   -49,    13,    -6,   -50,    70,
      -7,   -50,   -50,   -14
  };

  const signed char
  Parser::yydefgoto_[] =
  {
       0,     2,     3,     6,    13,    65,    81,    66,    56,    57,
      36,    26,    46,    27
  };

  const signed char
  Parser::yytable_[] =
  {
      14,    25,    28,    73,    16,    37,    38,     4,    17,    35,
      34,    37,    38,     1,    18,    19,    53,    21,    22,    54,
       5,    23,    58,    59,    37,    38,    60,    55,    88,     7,
      62,    63,    67,    68,    69,    70,    71,    72,    91,    16,
      15,    93,    29,    17,    37,    38,    61,    30,    64,    18,
      19,    20,    21,    22,    54,    10,    23,    79,    80,    11,
      31,    32,    55,    38,    16,    76,    77,    83,    17,    33,
      12,    74,    86,    78,    18,    19,    20,    21,    22,    14,
      16,    23,    87,    37,    38,    82,    84,    24,    92,    94,
      18,    19,    20,    21,    22,    37,    38,    23,    40,    41,
      42,    43,    39,    24,    89,     8,    95,     8,     9,    10,
       9,    10,    96,    11,    52,    11,    47,    85,    44,    45,
      37,    38,    47,     0,    12,    75,    12,    48,    49,    50,
      51,     0,     0,     0,     0,    50,    51,     0,     0,    90
  };

  const signed char
  Parser::yycheck_[] =
  {
       6,     8,     9,    52,    13,    15,    16,    25,    17,    23,
      17,    15,    16,    11,    23,    24,    25,    26,    27,    28,
       0,    30,    29,    30,    15,    16,    33,    36,    38,    12,
      37,    38,    46,    47,    48,    49,    50,    51,    87,    13,
      13,    90,    36,    17,    15,    16,    37,    35,     3,    23,
      24,    25,    26,    27,    28,    10,    30,     7,     8,    14,
       3,     3,    36,    16,    13,    37,    37,    74,    17,    36,
      25,    36,    79,     4,    23,    24,    25,    26,    27,    85,
      13,    30,    34,    15,    16,     3,    37,    36,    28,    37,
      23,    24,    25,    26,    27,    15,    16,    30,    19,    20,
      21,    22,    34,    36,     5,     6,    93,     6,     9,    10,
       9,    10,    37,    14,    34,    14,    18,    78,    39,    40,
      15,    16,    18,    -1,    25,    55,    25,    29,    30,    31,
      32,    -1,    -1,    -1,    -1,    31,    32,    -1,    -1,    34
  };

  const signed char
  Parser::yystos_[] =
  {
       0,    11,    42,    43,    25,     0,    44,    12,     6,     9,
      10,    14,    25,    45,    48,    13,    13,    17,    23,    24,
      25,    26,    27,    30,    36,    51,    52,    54,    51,    36,
      35,     3,     3,    36,    51,    54,    51,    15,    16,    34,
      19,    20,    21,    22,    39,    40,    53,    18,    29,    30,
      31,    32,    34,    25,    28,    36,    49,    50,    51,    51,
      51,    37,    51,    51,     3,    46,    48,    54,    54,    54,
      54,    54,    54,    46,    36,    50,    37,    37,     4,     7,
       8,    47,     3,    51,    37,    44,    51,    34,    38,     5,
      34,    46,    28,    46,    37,    47,    37
  };

  const signed char
  Parser::yyr1_[] =
  {
       0,    41,    42,    43,    43,    44,    44,    45,    45,    45,
      46,    46,    47,    47,    47,    48,    48,    48,    48,    49,
      49,    50,    50,    51,    51,    51,    51,    52,    52,    53,
      53,    53,    53,    53,    53,    54,    54,    54,    54,    54,
      54,    54,    54,    54,    54,    54,    54,    54
  };

  const signed char
  Parser::yyr2_[] =
  {
       0,     2,     2,     0,     5,     0,     2,     2,     5,     4,
       4,     2,     0,     3,     5,     1,     3,     4,     9,     1,
       1,     1,     3,     1,     2,     3,     3,     1,     3,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       3,     4,     2,     3,     3,     3,     3,     3
  };




#if YYDEBUG
  const unsigned char
  Parser::yyrline_[] =
  {
       0,    47,    47,    51,    52,    56,    57,    64,    65,    68,
      74,    75,    79,    80,    81,    88,    89,    90,    93,    99,
     100,   104,   105,   109,   110,   111,   112,   116,   117,   125,
     126,   127,   128,   129,   130,   134,   135,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,   146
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
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
      36,    37,    31,    29,    38,    30,     2,    32,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    34,     2,
      39,    35,    40,     2,     2,     2,     2,     2,     2,     2,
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
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    33
    };
    // Last valid token kind.
    const int code_max = 284;

    if (t <= 0)
      return symbol_kind::S_YYEOF;
    else if (t <= code_max)
      return static_cast <symbol_kind_type> (translate_table[t]);
    else
      return symbol_kind::S_YYUNDEF;
  }

#line 3 "src/parser.y"
} // py2cpp
#line 1752 "build/windows/parser.cpp"

#line 149 "src/parser.y"


void py2cpp::Parser::report_syntax_error(const context& issue) const {
    const auto token = issue.token();
    const int line = issue.location().begin.line;
    if (token == symbol_kind::S_INDENT || token == symbol_kind::S_DEDENT) {
        throw TranslationError(ErrorKind::indentation, line, "cambio de sangría inesperado");
    }
    std::string message = token == symbol_kind::S_YYEOF
        ? "fin de entrada inesperado"
        : "símbolo inesperado " + std::string(symbol_name(token));
    symbol_kind_type expected[4];
    const auto count = issue.expected_tokens(expected, 4);
    for (int i = 0; i < count; ++i) {
        if (expected[i] == symbol_kind::S_INDENT) {
            throw TranslationError(ErrorKind::indentation, line, "se esperaba un bloque con sangría");
        }
        message += i == 0 ? "; se esperaba " : " o ";
        message += symbol_name(expected[i]);
    }
    throw TranslationError(ErrorKind::syntax, line, message);
}

void py2cpp::Parser::error(const location_type& location, const std::string& message) {
    throw TranslationError(ErrorKind::syntax, location.begin.line, message);
}
