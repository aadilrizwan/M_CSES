export type TokenType =
  | "plain"
  | "comment"
  | "string"
  | "number"
  | "keyword"
  | "type"
  | "preprocessor"
  | "func";

export interface Token {
  type: TokenType;
  value: string;
}

const KEYWORDS = new Set([
  "auto",
  "bool",
  "break",
  "case",
  "catch",
  "class",
  "const",
  "constexpr",
  "continue",
  "default",
  "delete",
  "do",
  "else",
  "enum",
  "explicit",
  "extern",
  "false",
  "for",
  "friend",
  "goto",
  "if",
  "inline",
  "mutable",
  "namespace",
  "new",
  "noexcept",
  "nullptr",
  "operator",
  "private",
  "protected",
  "public",
  "return",
  "sizeof",
  "static",
  "struct",
  "switch",
  "template",
  "this",
  "throw",
  "true",
  "try",
  "typedef",
  "typename",
  "union",
  "using",
  "virtual",
  "while",
]);

const TYPES = new Set([
  "array",
  "bitset",
  "char",
  "complex",
  "deque",
  "double",
  "float",
  "function",
  "int",
  "int16_t",
  "int32_t",
  "int64_t",
  "ll",
  "long",
  "map",
  "mt19937",
  "mt19937_64",
  "multiset",
  "pair",
  "priority_queue",
  "queue",
  "set",
  "short",
  "signed",
  "size_t",
  "stack",
  "string",
  "tuple",
  "uint16_t",
  "uint32_t",
  "uint64_t",
  "unordered_map",
  "unordered_set",
  "unsigned",
  "vector",
  "void",
  "VI",
  "VII",
  "VLL",
  "MII",
  "__int128",
]);

/**
 * Lightweight, zero-dependency C++17 line tokenizer for crisp theme-aware highlighting.
 */
export function tokenizeCppLine(line: string): Token[] {
  const tokens: Token[] = [];
  const trimmed = line.trimStart();

  if (trimmed.startsWith("#")) {
    const indent = line.slice(0, line.length - trimmed.length);
    if (indent) tokens.push({ type: "plain", value: indent });
    tokens.push({ type: "preprocessor", value: trimmed });
    return tokens;
  }

  let i = 0;
  const n = line.length;

  while (i < n) {
    const ch = line[i];

    // Line comment
    if (ch === "/" && line[i + 1] === "/") {
      tokens.push({ type: "comment", value: line.slice(i) });
      break;
    }

    // String / char literal
    if (ch === '"' || ch === "'") {
      const quote = ch;
      let j = i + 1;
      while (j < n) {
        if (line[j] === "\\") {
          j += 2;
          continue;
        }
        if (line[j] === quote) {
          j += 1;
          break;
        }
        j += 1;
      }
      tokens.push({ type: "string", value: line.slice(i, j) });
      i = j;
      continue;
    }

    // Number literal
    if (
      (ch >= "0" && ch <= "9") &&
      (i === 0 || !/[A-Za-z0-9_]/.test(line[i - 1]))
    ) {
      let j = i;
      while (j < n && /[0-9A-Fa-fxX'._]/.test(line[j])) j += 1;
      tokens.push({ type: "number", value: line.slice(i, j) });
      i = j;
      continue;
    }

    // Identifier / keyword / type / function call
    if (/[A-Za-z_]/.test(ch)) {
      let j = i;
      while (j < n && /[A-Za-z0-9_]/.test(line[j])) j += 1;
      const word = line.slice(i, j);
      if (KEYWORDS.has(word)) {
        tokens.push({ type: "keyword", value: word });
      } else if (TYPES.has(word)) {
        tokens.push({ type: "type", value: word });
      } else {
        let k = j;
        while (k < n && line[k] === " ") k += 1;
        if (line[k] === "(") {
          tokens.push({ type: "func", value: word });
        } else {
          tokens.push({ type: "plain", value: word });
        }
      }
      i = j;
      continue;
    }

    // Plain run
    let j = i + 1;
    while (
      j < n &&
      !(line[j] === "/" && line[j + 1] === "/") &&
      line[j] !== '"' &&
      line[j] !== "'" &&
      !/[A-Za-z0-9_]/.test(line[j])
    ) {
      j += 1;
    }
    tokens.push({ type: "plain", value: line.slice(i, j) });
    i = j;
  }

  return tokens;
}
