# Custom SQL Query Engine (C++)

A lightweight, strictly-typed SQL execution engine built entirely from scratch in C++. This project implements a custom compiler front-end and an in-memory B-Tree index to process and execute SQL commands efficiently without relying on external database libraries or regex engines.

## Core Architecture

1. **Lexical Analyzer (Tokenizer):** - Converts raw SQL strings into a stream of processable tokens.
   - Evaluates keywords, identifiers, symbols, and literals using a lightweight state machine.
2. **Recursive-Descent Parser:** - Consumes tokens and constructs an Abstract Syntax Tree (AST).
   - Validates syntax for standard SQL operations (`SELECT`, `INSERT`, `UPDATE`, `DELETE`).
3. **B-Tree Indexing:** - Implements an in-memory B-Tree index (degree t=3).
   - Provides $O(\log n)$ exact match lookups and highly efficient range queries (e.g., `WHERE id > 10 AND id < 50`).
4. **Execution Engine:** - Traverses the AST to execute database operations.
   - Maps indexed keys to physical row offsets in memory for rapid data retrieval.

## Technologies
- **Language:** C++17
- **Standard Library:** `<vector>`, `<string>`, `<fstream>`, `<unordered_set>`
- **Concepts:** Compiler Design (Lexing/Parsing), Abstract Syntax Trees (AST), Advanced Data Structures (B-Trees), File I/O.

## 💻 Build & Run

**1. Compile the engine using Make:**
\`\`\`bash
make
\`\`\`

**2. Start the SQL REPL:**
\`\`\`bash
./sql_engine
\`\`\`

**3. Example Usage:**
\`\`\`sql
sql> INSERT INTO users VALUES (1, JohnDoe, 25)
Query OK, 1 row affected. (ID: 1)

sql> SELECT * FROM users WHERE id = 1
Found Row -> ID: 1 | Data: 1 JohnDoe 25
\`\`\`