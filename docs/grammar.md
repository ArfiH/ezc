
# EZC Grammar

## Production Rules

```text
Program -> Statement*

Statement -> Exit | Let

Exit -> EXIT OPEN_PAREN EXPRESSION CLOSE_PAREN SEMI
Let -> LET IDENTIFIER EQ EXPRESSION SEMI

EXPRESSION -> INT_LITERAL | IDENTIFIER
```