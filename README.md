# Arbitrary Precision Calculator

The **Arbitrary Precision Calculator (APC)** is an exact-arithmetic software utility written in C that overcomes the hardware-bound size limitations of standard integer primitives (`int`, `long long`, `__int128`). By storing numbers as dynamically allocated doubly linked lists where each node represents a numeric digit, the program executes arithmetic computations on arbitrarily large signed operands. It parses inputs via command-line arguments, validates formats and signs, normalizes leading zeros, swaps operands based on magnitude when necessary, and carries out addition, subtraction, multiplication, and long division with fractional precision up to 7 decimal places.

## Features

- **Infinite-Precision Node Architecture**: Operands are stored in bidirectional doubly linked list nodes (`node`), freeing calculations from hardware register overflow limits.
- **Full Signed Arithmetic**: Resolves positive and negative operand combinations across operations using `operation_type()`, adjusting magnitude precedence and output signs accordingly.
- **Four Core Arithmetic Operations**:
  - **Addition (`+`)**: Traverses operand lists from tail to head, computing column sums and propagating carries to the most significant digit.
  - **Subtraction (`-`)**: Employs an in-place recursive borrow mechanism (`borrow()`) across zero-nodes to process differences without operand mutation corruption.
  - **Multiplication (`x` or `X`)**: Employs an in-place column-wise accumulator traversal across the output list, multiplying digits node-by-node and adding carries.
  - **Division (`/`)**: Executes digit-by-digit long division using sliding window repeated subtraction (`divide_step`), producing an integer quotient and continuing up to 7 decimal places of precision (`PRECISION 7`) with decimal points flagged via a `-1` node sentinel.
- **Input Sanitization & Normalization**: Removes extraneous leading zeros from string representations (`remove_zeros()`) and list representations (`remove_pre_zeros()`), while preventing division-by-zero crashes.
- **Strict Validation & Memory Hygiene**: Validates command-line arguments (`cla_validation()`) ensuring strict syntax conformance, and releases all dynamically allocated list nodes via `delete_list()` before process termination.

## Project Structure

- **`apc.h`**: Core header file containing data structures (`node`), operation enums, macro definitions (`SUCCESS`, `FAILURE`, `PRECISION`), and all function prototypes.
- **`main.c`**: Application entry point that coordinates input validation, sign resolution, magnitude swapping, operation dispatching, formatted result printing, and heap memory cleanup.
- **`apc.c`**: Doubly linked list manipulation primitives (`insert_first`, `insert_last`, `insert_at_pos`, `delete_list`, `print_list`), zero sanitization functions, string/list magnitude comparison helpers (`comparing_for_largest`, `compare_list`), and input verification logic (`cla_validation`).
- **`add.c`**: Implements `addition()` using tail-first node traversal and carry propagation.
- **`sub.c`**: Implements `subtraction()` along with the recursive multi-node `borrow()` helper function.
- **`mul.c`**: Implements `multiplication()` via digit-by-digit partial products and in-place accumulator summation.
- **`div.c`**: Implements `division()` and `divide_step()` using a sliding window list comparator and repeated subtraction for integer and fractional components.
- **`Makefile`**: Build script configured to compile all modular source files into the final executable with proper flags, and clean generated binaries.
- **`assets/`**: Contains architectural diagrams, slides (`slide_1.png` through `slide_8.png`), and the project documentation deck (`Presentation.pdf`).

## How to Compile & Run

### Compilation

Compile the project using the provided `Makefile`:

```bash
make
```

Alternatively, compile manually with `gcc`:

```bash
gcc -Wall -Wextra main.c apc.c add.c sub.c mul.c div.c -o apc
```

### Execution

Run the binary by passing two numeric operands and an operator (`+`, `-`, `x`, `X`, `/`) as command-line arguments:

```bash
# Addition
./apc 987654321098765432109876543210 + 123456789012345678901234567890

# Subtraction
./apc 100000000000000000000000000000 - 1

# Multiplication
./apc 123456789123456789 x 987654321987654321

# Division (generates quotient and fractional precision up to 7 decimal places)
./apc 22 / 7

# Signed operands
./apc -500000000000000000000000000 + +250000000000000000000000000
```

### Cleanup

Remove compiled objects and binary executables:

```bash
make clean
```

## Program Flow & Architecture

📄 **[View Full Presentation Deck (PDF)](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/Presentation.pdf)**

### System Overview & Node Data Structures

![System Overview](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_1.png)
![Doubly Linked List Structure](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_2.png)

### Parsing, Validation & Sign Management

![Input Validation & Sanitization](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_3.png)
![Sign Handling & Operand Swap](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_4.png)

### Arithmetic Execution Engines

![Addition and Subtraction Flow](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_5.png)
![Multiplication Architecture](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_6.png)
![Division Algorithm and Precision](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_7.png)

## Future Upgrades

![Where It Fits and What's Next](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_8.png)

1. **Multi-Digit Node Packing (Base $10^9$ / Base $10^4$)**: Transition from packing a single decimal digit ($0-9$) per node to storing chunks of digits (e.g., base $10^9$ in an unsigned 32/64-bit integer) inside `node->data`. This reduces pointer overhead by up to 89% and accelerates arithmetic operations via hardware word utilization.
2. **Sub-Quadratic Multiplication (Karatsuba Algorithm)**: Upgrade the current $O(N \cdot M)$ grade-school multiplication loop in `mul.c` to Karatsuba's divide-and-conquer algorithm ($O(N^{\log_2 3}) \approx O(N^{1.585})$) to substantially improve performance on inputs exceeding thousands of digits.
3. **Remainder / Modulo Operator Support (`%`)**: Expose the remaining sliding-window remainder nodes (`chead`, `ctail`) from `divide_step()` in `div.c` before fractional expansion to allow exact arbitrary-precision integer modulo operations.
4. **Direct Floating-Point Input Processing**: Extend `cla_validation()` and `create_list()` to accept real floating-point strings containing decimals (e.g., `123.456`), tracking the decimal exponent as a scaling factor to unify arbitrary-precision float arithmetic beyond integer inputs.
