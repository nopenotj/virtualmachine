#pragma once

enum TokenType {
  // Single Char
  // (){}!*/<>=-+."'
  TOKEN_LEFT_PAREN, TOKEN_RIGHT_PAREN,
  TOKEN_LEFT_CURLY_PAREN, TOKEN_RIGHT_CURLY_PAREN,
  TOKEN_NOT,
  TOKEN_STAR,
  TOKEN_FORWARD_SLASH,
  TOKEN_LT,
  TOKEN_GT,
  TOKEN_EQ,
  TOKEN_MINUS,
  TOKEN_PLUS,
  TOKEN_DOT,

  // Double Char
  // != >= <= && || 
  TOKEN_NOT_EQ,
  TOKEN_GTE,
  TOKEN_LTE,
  TOKEN_AND,
  TOKEN_OR,

  // Literals
  TOKEN_NUMBER, 
  TOKEN_STRING, 
  TOKEN_IDENTIFIER,

  // KWs
  // if else while for print 
  TOKEN_IF,
  TOKEN_ELSE,
  TOKEN_WHILE,
  TOKEN_FOR,
  TOKEN_PRINT,

  // Misc.
  TOKEN_EOF,
  TOKEN_ERROR,

};

struct Scanner {
  const char* start;
  const char* cur;
};
struct Token {
  const char* start;
  int len;
  enum TokenType type;
};
extern struct Scanner scanner;

void scanInit(const char* src);
struct Token scan();
