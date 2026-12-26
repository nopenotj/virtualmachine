#include "scanner.h"
#include <stdbool.h>
#include <string.h>

struct Scanner scanner;

void scanInit(const char *src)
{
	scanner = (struct Scanner){
		.cur = src,
		.start = src,
	};
}

struct Token makeToken(enum TokenType type)
{
	return (struct Token){.start = scanner.start,
			      .len = scanner.cur - scanner.start,
			      .type = type};
}

bool match(char c)
{
	if (*scanner.cur != c)
		return false;
	scanner.cur++;
	return true;
}

bool is_alpha(char c)
{
	if (c >= 'a' && c <= 'z')
		return true;
	if (c >= 'A' && c <= 'Z')
		return true;
	return false;
}

bool is_numeric(char c)
{
	return c >= '0' && c <= '9';
}

bool is_whitespace(char c)
{
	switch (c) {
	case ' ':
	case '\n':
		return true;
	default:
		return false;
	}
}

static void skipWhiteSpace()
{
	while (is_whitespace(*scanner.cur))
		scanner.cur++;
}

static bool check_kw(int start, int len, const char *c)
{
	return scanner.cur - scanner.start - start == len &&
	       memcmp(scanner.start + start, c, len) == 0;
}

enum TokenType identifier_type()
{
	// The simplest of simple trie
	switch (*scanner.start) {
	case 'i':
		return check_kw(1, 1, "f") ? TOKEN_IF : TOKEN_IDENTIFIER;
	case 'e':
		return check_kw(1, 3, "lse") ? TOKEN_ELSE : TOKEN_IDENTIFIER;
	case 'w':
		return check_kw(1, 4, "hile") ? TOKEN_WHILE : TOKEN_IDENTIFIER;
	case 'f':
		return check_kw(1, 2, "or") ? TOKEN_FOR : TOKEN_IDENTIFIER;
	case 'p':
		return check_kw(1, 4, "rint") ? TOKEN_PRINT : TOKEN_IDENTIFIER;
	default:
		return TOKEN_IDENTIFIER;
	}
}

struct Token identifier()
{
	char c;
	while (true) {
		c = *scanner.cur;
		if (is_whitespace(c))
			break;

		if (!is_alpha(c) && !is_numeric(c)) {
			return makeToken(TOKEN_ERROR);
		}
		scanner.cur++;
	}
	return makeToken(identifier_type());
}

struct Token string()
{
	while (true) {
		switch (*scanner.cur++) {
		case '"':
			return makeToken(TOKEN_STRING);
		case '\0':
			return makeToken(TOKEN_ERROR);
		}
	}
}

static struct Token number()
{
	while (is_numeric(*scanner.cur))
		scanner.cur++;
	return makeToken(TOKEN_NUMBER);
}

struct Token scan()
{
	skipWhiteSpace();
	scanner.start = scanner.cur;

	if (is_alpha(*scanner.cur))
		return identifier();
	if (is_numeric(*scanner.cur))
		return number();

	switch (*scanner.cur++) {
	// Single char tokens
	case '\0':
		return makeToken(TOKEN_EOF);
	case '(':
		return makeToken(TOKEN_LEFT_PAREN);
	case ')':
		return makeToken(TOKEN_RIGHT_PAREN);
	case '{':
		return makeToken(TOKEN_LEFT_CURLY_PAREN);
	case '}':
		return makeToken(TOKEN_RIGHT_CURLY_PAREN);
	case '*':
		return makeToken(TOKEN_STAR);
	case '/':
		return makeToken(TOKEN_FORWARD_SLASH);
	case '=':
		return makeToken(TOKEN_EQ);
	case '-':
		return makeToken(TOKEN_MINUS);
	case '+':
		return makeToken(TOKEN_PLUS);
	case '.':
		return makeToken(TOKEN_DOT);
	case '"':
		return string();

	// Double character tokens
	case '!':
		return makeToken(match('=') ? TOKEN_NOT_EQ : TOKEN_NOT);
	case '>':
		return makeToken(match('=') ? TOKEN_GTE : TOKEN_GT);
	case '<':
		return makeToken(match('=') ? TOKEN_LTE : TOKEN_LT);
	case '&':
		return makeToken(match('&') ? TOKEN_AND : TOKEN_ERROR);
	case '|':
		return makeToken(match('|') ? TOKEN_OR : TOKEN_ERROR);

	default:
		return makeToken(TOKEN_ERROR);
	};
}
