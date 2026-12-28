
# EZC Grammar

## Production Rules

```text
Exit        → EXIT Expression SEMI
Expression  → INT_LITERAL
```

## Valid Programs

```text
exit 69;
exit 100;
```

## Invalid Programs

```text
exit;
exit 69
69;
exit 1 + 2;
```
