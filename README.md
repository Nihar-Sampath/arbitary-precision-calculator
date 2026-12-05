# Arbitrary Precision Calculator

An arbitrary-precision arithmetic calculator implemented in C using doubly linked lists to process calculations on arbitrarily large numbers without standard integer overflow limitations. The program takes command-line inputs representing signed operands and an arithmetic operator, dynamically constructs bidirectional node chains where each node stores a single digit, executes the requested operation (addition, subtraction, multiplication, or division with fractional precision), and prints the formatted result.

## Features

- **Arbitrary Size Representation**: Stores numeric digits across dynamically allocated bidirectional nodes (`node` structure containing `prev`, `int data`, and `next`), overcoming architecture-specific bit limits (`int`, `long long`).
- **Comprehensive Sign & Magnitude Resolution**: Parses signed inputs (`+` or `-`), detects operation inversion (e.g., subtracting a negative, or adding values with differing signs), normalizes leading zeros with `remove_zeros`, and compares magnitude using `comparing_for_largest` and `compare_list` to swap operands when necessary.
- **Addition (`addition`)**: Traverses operand chains backward from `tail1` and `tail2`, propagating digits and quotient carries into the result list via `insert_first`.
- **Subtraction (`subtraction`)**: Implements base-10 borrowing using a recursive lookahead borrow helper (`borrow`) to resolve cross-digit deficits across preceding nodes.
- **Multiplication (`multiplication`)**: Performs pencil-and-paper positional multiplication, tracking a floating list anchor (`current_tail`) to accumulate cross-products and carries directly into existing result nodes or prepending new nodes as the number expands.
- **Long Division with Decimal Precision (`division`)**: Simulates digit-by-digit long division using a sliding window buffer (`chead`, `ctail`). Subtraction is repeatedly performed via `divide_step` to calculate each quotient digit. If a remainder persists, a sentinel value (`-1`) representing a decimal point (`.`) is inserted and fractional division proceeds up to a fixed limit of 7 decimal places (`#define PRECISION 7`).
- **Command-Line Interface Validation**: `cla_validation` verifies argument count, operator legality (`+`, `-`, `x`, `X`, `/`), and validates that strings consist purely of valid signs and base-10 digits.
- **Memory Cleanup**: Explicit traversal and deallocation of lists (`delete_list`) to prevent memory leaks after calculations.

## Project Structure

- **`apc.h`**: Core header defining the `node` structure, function prototypes, return macros (`SUCCESS`, `FAILURE`), operand constants, and operator enumerations.
- **`apc.c`**: Core support routines including list management (`insert_first`, `insert_last`, `insert_at_pos`, `delete_list`, `print_list`), input string sanitization (`remove_zeros`), command-line validation (`cla_validation`), list magnitude comparison (`compare_list`, `comparing_for_largest`), and sign/operation resolution (`operation_type`, `remove_pre_zeros`).
- **`add.c`**: Implements `addition()` using tail pointers with carry propagation.
- **`sub.c`**: Implements `subtraction()` alongside the recursive `borrow()` helper function.
- **`mul.c`**: Implements `multiplication()` using accumulator-style partial-product list traversal.
- **`div.c`**: Implements sliding-window long division (`division()`) and quotient extraction (`divide_step()`) with fixed decimal support (`PRECISION 7`).
- **`main.c`**: Program entry point; handles command-line arguments, orchestrates string cleanup, list generation (`create_list`), operand swapping, execution routing, and output rendering.
- **`Makefile`**: Build script defining compilation flags, dependencies, and clean targets.
- **`assets/`**: Visual assets and documentation diagrams (`Presentation.pdf` and slide images `slide_1.png` through `slide_8.png`).

## How to Compile & Run

### Compilation
Compile using `make` (or invoke `gcc` directly):

```bash
make
```

*Direct compilation alternative:*
```bash
gcc -Wall -Wextra -g -o apc main.c apc.c add.c sub.c mul.c div.c
```

### Execution
Run the executable by passing operand 1, an operator (`+`, `-`, `x` / `X`, `/`), and operand 2 as command-line arguments:

```bash
# Addition
./apc 9999999999999999999999999999 + 1

# Subtraction
./apc 1000000000000000000000000000 - 1

# Multiplication
./apc 123456789123456789 x 987654321987654321

# Division
./apc 1 / 3

# Signed operands
./apc -500 + 200
```

### Clean
Remove generated object files and build binaries:

```bash
make clean
```

## Program Flow & Architecture

📄 **[View Full Presentation Deck (PDF)](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/Presentation.pdf)**

### System Overview & Representation

![System Architecture & Overview](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_1.png)
![Doubly Linked List Node Mapping](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_2.png)

### Operand Validation, Normalization & Routing

![Input Validation and Parsing](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_3.png)
![Sign Handling and Operation Classification](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_4.png)

### Arithmetic Execution Algorithms

![Addition and Subtraction Mechanics](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_5.png)
![Multiplication via Accumulative Insertion](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_6.png)
![Sliding-Window Division & Precision](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_7.png)

## Future Upgrades

![Where It Fits and What's Next](https://github.com/Nihar-Sampath/arbitary-precision-calculator/raw/main/assets/slide_8.png)

1. **Multi-Digit Base Node Packing (Base $10^9$)**: Upgrade node payload from single-digit base-10 integers (`int data`) to $10^9$ chunks within 64-bit integer nodes, reducing memory overhead, pointer indirection, and list traversals by a factor of 9.
2. **Sub-Quadratic Multiplication (Karatsuba Algorithm)**: Transition multiplication from standard $O(N \cdot M)$ grid convolution to recursive Karatsuba divide-and-conquer ($O(N^{\log_2 3}) \approx O(N^{1.585})$) for extreme digit counts.
3. **Dynamic User-Specified Precision & Fractional Operands**: Extend input parsing to accept floating-point numbers directly in operands and allow users to configure fractional division precision at runtime via flags (e.g., `-p 50`) instead of the compile-time macro `#define PRECISION 7`.
4. **Fast Division with Remainder / Modulo Operator**: Replace repeated subtraction steps in `divide_step` with scaled divisor estimates (binary search or Newton-Raphson division) and add direct support for the modulo (`%`) operator.
