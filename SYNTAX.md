# Sonic Config (.snc) Syntax Rules

## Overview
Sonic Config is a configuration language designed for structured data representation with a clean, readable syntax.

## Basic Structure

### Blocks
```
block_name {
    // content
}
```

### Key-Value Pairs
```
key: "value"
key: 123
key: true
```

### Arrays/Objects
```
{
    name: "package"
    version: "1.0.0"
}
```

## Data Types

### Strings
- Double quotes: `"Hello World"`
- Single quotes: `'Hello World'`
- Escape sequences supported: `\\`, `\"`, `\'`, `\n`, `\t`, `\r`

### Numbers
- Integers: `42`, `123`
- Floats: `3.14`, `2.5`
- Version strings: `"1.0.0"` (treated as strings)

### Booleans
- `true`, `yes` (truthy)
- `false`, `no` (falsy)

### Identifiers
- Alphanumeric characters and underscores
- Examples: `project`, `build`, `dependencies`, `my_config`

## Grammar Rules

```
config ::= (block)*

block ::= identifier '{' (property | object)* '}'

property ::= identifier ':' value

object ::= '{' (property)* '}'

value ::= string | number | boolean | identifier

string ::= '"' chars '"' | '\'' chars '\''
number ::= digits ('.' digits)?
boolean ::= 'true' | 'false' | 'yes' | 'no'
identifier ::= (letter | '_') (letter | digit | '_')*
```

## Example

```snc
project {
    name: "MyApp"
    version: "1.0.0"
    author: "John Doe"
    website: "https://example.com"
}

build {
    optimization: "O2"
    target: "linux"
    arch: "x86_64"
}

dependencies {
    { name: "std" version: "1.0.0" }
    { name: "http" version: "2.0.0" }
}
```

## Comments
- Line comments start with `//` and continue to end of line
- Comments are ignored by the parser

## Whitespace
- Spaces, tabs, and newlines are ignored outside of strings
- Indentation is not significant but recommended for readability

## Token Types
- `Identifier`: Variable names and block names
- `String`: Quoted text values
- `Number`: Numeric values
- `Bool`: true/false values
- `Colon`: `:` separator
- `Comma: `,` separator (optional in objects)
- `LeftBrace`: `{`
- `RightBrace`: `}`
- `Eof`: End of file
