#include "compiler.h"
#include "scanner.h"
#include <stdbool.h>
#include <stdlib.h>
#include "chunk.h"

static void expression();
static void binary();
static void unary();
static void number();

struct Parser parser;
struct chunk *current_chunk;

enum Precedence {
  PREC_NONE,
  PREC_ASSIGNMENT,
  PREC_COMPARISON,
  PREC_TERM,
  PREC_FACTOR,
  PREC_LITERAL, 
};

typedef void (*ParseFn) ();
struct Rule {
  ParseFn prefix;
  ParseFn infix;
  enum Precedence prec;
};

struct Rule rules[] = {
  [TOKEN_STAR] = {NULL, binary, PREC_FACTOR},
  [TOKEN_FORWARD_SLASH] = {NULL, binary, PREC_FACTOR},
  [TOKEN_MINUS] = {unary, binary, PREC_TERM},
  [TOKEN_PLUS] = {unary, binary, PREC_TERM},
  [TOKEN_NUMBER] = {number, NULL, PREC_LITERAL},
  [TOKEN_EOF] = {NULL, NULL, PREC_NONE},
  // [TOKEN_LEFT_PAREN] = {NULL, NULL, NULL},
  // [TOKEN_RIGHT_PAREN] = {NULL, NULL, NULL},
  // [TOKEN_LEFT_CURLY_PAREN] = {NULL, NULL, NULL},
  // [TOKEN_RIGHT_CURLY_PAREN] = {NULL, NULL, NULL},
  // [TOKEN_NOT] = {NULL, NULL, NULL},
  // [TOKEN_LT] = {NULL, NULL, NULL},
  // [TOKEN_GT] = {NULL, NULL, NULL},
  // [TOKEN_EQ] = {NULL, NULL, NULL},
  // [TOKEN_DOT] = {NULL, NULL, NULL},
  // [TOKEN_NOT_EQ] = {NULL, NULL, NULL},
  // [TOKEN_GTE] = {NULL, NULL, NULL},
  // [TOKEN_LTE] = {NULL, NULL, NULL},
  // [TOKEN_AND] = {NULL, NULL, NULL},
  // [TOKEN_OR] = {NULL, NULL, NULL},
  // [TOKEN_IF] = {NULL, NULL, NULL},
  // [TOKEN_ELSE] = {NULL, NULL, NULL},
  // [TOKEN_WHILE] = {NULL, NULL, NULL},
  // [TOKEN_FOR] = {NULL, NULL, NULL},
  // [TOKEN_PRINT] = {NULL, NULL, NULL},
  // [TOKEN_ERROR] = {NULL, NULL, NULL},
};

static void parse_precedence(enum Precedence precedence);
static struct Rule* get_rule(enum TokenType type);




static void advance() {
  parser.prev = parser.curr;
  parser.curr = scan();
}

void compile(const char* src, struct chunk *chunk)
{
  parser = (struct Parser) {.hasErr = false, .curr = 0 , .prev = 0};
  scanInit(src);
  current_chunk = chunk;
  advance();

  expression();

}

static void parse_precedence(enum Precedence precedence) 
{
  advance();
  ParseFn prefix = get_rule(parser.prev.type)->prefix;
  prefix();

  while (precedence <= get_rule(parser.curr.type)->prec) {
    advance(); 
    get_rule(parser.prev.type)->infix();
  }

}

static void expression() 
{
  parse_precedence(PREC_ASSIGNMENT);
}

static void emitByte(uint8_t byte) 
{
    write_chunk(current_chunk, byte, parser.prev.line);
}

static void binary() 
{
  enum TokenType op = parser.prev.type;
  parse_precedence(get_rule(op)->prec + 1);

  switch (op) {
    case TOKEN_STAR: emitByte(OP_MULTIPLY); break;
    case TOKEN_FORWARD_SLASH: emitByte(OP_DIVIDE); break;
    case TOKEN_MINUS: emitByte(OP_SUBTRACT); break;
    case TOKEN_PLUS: emitByte(OP_ADD); break;
    default:
      return;
  }
}

static void unary() 
{
  enum TokenType op = parser.prev.type;
  parse_precedence(get_rule(op)->prec + 1);

  switch (op) {
    case TOKEN_MINUS: emitByte(OP_NEGATE); break;
    default:
      return;
  }
}

static void number() 
{
  double v = strtod(parser.prev.start, NULL);
  write_chunk(current_chunk, OP_CONSTANT, parser.prev.line);
  write_chunk(current_chunk, add_constant(current_chunk, v), parser.prev.line);
}

static struct Rule* get_rule(enum TokenType type)
{
  return &rules[type];
}
