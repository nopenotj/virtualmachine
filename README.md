# building a virtual machine

reference: craftinginterpreters.com
reading the reference material first and trying to code it out from my goldfish memory


Backus Nauuurrrr Grammar:
```
expression: term
term: factor ( ('+' | '-') factor )*
factor: unary ( ('*' | '/') unary )*
unary: ('-' | '+') unary | primary
primary: false | true | NUMBER | STRING | expression
```
