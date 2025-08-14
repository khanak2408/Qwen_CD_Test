# Pattern Identification Program

## Overview
This LEX program identifies various patterns in a text file including:
1. Valid mobile numbers (10 digits)
2. Valid URLs (http/https)
3. Valid identifiers (C-style)
4. Valid dates (dd/mm/yyyy format)
5. Valid times (hh:mm:ss format)

The program reads a file and outputs all identified patterns with their types.

## Regular Expressions Used

### 1. Mobile Number
```
[0-9]{10}
```
- Matches exactly 10 consecutive digits
- Does not include country codes or separators

### 2. URL
```
https?://([a-zA-Z0-9.-]+\.[a-zA-Z]{2,4})(/[^\s]*)?
```
- `https?` - Matches "http" or "https"
- `://` - Literal characters
- `([a-zA-Z0-9.-]+\.[a-zA-Z]{2,4})` - Domain name
  - `[a-zA-Z0-9.-]+` - One or more alphanumeric characters, dots, or hyphens
  - `\.` - Literal dot
  - `[a-zA-Z]{2,4}` - 2 to 4 alphabetic characters for TLD
- `(/[^\s]*)?` - Optional path (slash followed by non-whitespace characters)

### 3. Identifier
```
[a-zA-Z_][a-zA-Z0-9_]*
```
- First character: letter or underscore
- Following characters: letters, digits, or underscores
- Matches standard C-style identifiers

### 4. Date (dd/mm/yyyy)
```
(0[1-9]|[12][0-9]|3[01])/(0[1-9]|1[0-2])/[0-9]{4}
```
- Day: `(0[1-9]|[12][0-9]|3[01])`
  - `0[1-9]` - 01 to 09
  - `[12][0-9]` - 10 to 29
  - `3[01]` - 30 to 31
- Month: `(0[1-9]|1[0-2])`
  - `0[1-9]` - 01 to 09
  - `1[0-2]` - 10 to 12
- Year: `[0-9]{4}` - Exactly 4 digits

### 5. Time (hh:mm:ss)
```
([01][0-9]|2[0-3]):[0-5][0-9]:[0-5][0-9]
```
- Hour: `([01][0-9]|2[0-3])`
  - `[01][0-9]` - 00 to 19
  - `2[0-3]` - 20 to 23
- Minute: `[0-5][0-9]` - 00 to 59
- Second: `[0-5][0-9]` - 00 to 59

## LEX Rules Structure
1. Each pattern has a specific rule that matches and prints the pattern type
2. Whitespace characters are ignored
3. All other characters are ignored

## Execution Commands

Generate C code:
```bash
lex pattern_identify.l
```

Compile:
```bash
gcc lex.yy.c -o pattern_identify -ll
```

Run:
```bash
./pattern_identify <filename>
```

## Sample Input File (test.txt)
```
Contact: 9876543210
Website: https://www.example.com/page
Variable: myVariable_123
Date: 25/12/2023
Time: 14:30:45
Invalid: 99/99/9999
```

## Sample Output
```
Valid mobile number: 9876543210
Valid URL: https://www.example.com/page
Valid identifier: Contact
Valid identifier: Website
Valid identifier: https
Valid identifier: www
Valid identifier: example
Valid identifier: com
Valid identifier: page
Valid identifier: Variable
Valid identifier: myVariable_123
Valid date: 25/12/2023
Valid time: 14:30:45
```

## Notes
1. The program identifies all matching patterns, including substrings that might be part of larger tokens
2. For more precise matching, additional context rules or start conditions could be added
3. Date validation is format-based only (doesn't check actual calendar validity)
4. URL pattern is simplified and may not match all valid URLs

## Possible Improvements
1. Add start conditions to differentiate between contexts
2. More precise date validation (leap years, days per month)
3. Support for additional date/time formats
4. Email address validation
5. IPv4/IPv6 address validation