# Password Space Search Analyzer

## CSE173 – Discrete Mathematics Project

**North South University**

| Information | Details |
|---|---|
| Course | CSE173 – Discrete Mathematics |
| Section | 4 |
| Project Group | 8 |
| Project Title | Password Space Search Analyzer |
| Programming Language | C |

---

## Project Overview

The **Password Space Search Analyzer** is a C programming project that demonstrates how Discrete Mathematics can be applied to password security.

The program analyzes a user-entered password, identifies the character categories it contains, and calculates its theoretical password search space, entropy, estimated average brute-force time, and password strength classification.

It also provides a password policy comparison feature that evaluates predefined password policies with different lengths and character-set sizes.

The main purpose of this project is to demonstrate how password length and character variety influence the number of possible password combinations.

## Objectives

- Analyze a user-entered password.
- Detect lowercase letters, uppercase letters, digits, special characters, and spaces.
- Calculate the theoretical password search space.
- Calculate password entropy in bits.
- Estimate average brute-force search time.
- Classify password strength based on calculated entropy.
- Compare different predefined password policies.
- Demonstrate the practical application of Discrete Mathematics in cybersecurity.

## Features

### 1. Custom Password Analysis
Allows users to enter a password and analyze its characteristics.

### 2. Character Set Detection
Identifies the character categories present in the entered password and calculates the total character-set size.

### 3. Search Space Calculation
Calculates the theoretical number of possible password combinations using:

\[
S = R^L
\]

Where:
- S = Total search space
- R = Character-set size
- L = Password length

### 4. Password Entropy
Calculates theoretical entropy using:

\[
H = L \times \log_2(R)
\]

### 5. Password Strength Classification
Classifies password strength into five categories:

- Very Weak
- Weak
- Moderate
- Strong
- Very Strong

### 6. Average Brute-Force Time Estimation
Estimates the average time required to search half of the theoretical password space using an assumed rate of 10 billion guesses per second.

### 7. Password Policy Comparison
Compares eight predefined password policy scenarios and displays their search spaces, entropy, estimated average search times, and strength classifications.

## Technologies and Concepts Used

**Programming Language:** C

**Libraries:**
- `stdio.h` – Input and output operations.
- `string.h` – String handling.
- `ctype.h` – Character classification.
- `math.h` – Mathematical calculations.

**Discrete Mathematics Concepts:**
- Product Rule of Counting
- Exponentiation
- Logarithms
- Combinatorics
- Entropy

**Programming Concepts:**
- Functions
- Arrays
- Structures
- Loops
- Conditional Statements
- Input Validation
- String Processing

## How to Run the Project

### Requirements

- A C compiler (GCC recommended).
- A terminal or command-line interface.
- Windows, Linux, or macOS.

### Compilation

Open the project directory in your terminal and compile the C source file:

```bash
gcc main.c -o password_analyzer -lm
```

*Replace `main.c` with the actual name of your source file if different.*

### Execution

**Windows:**

```bash
password_analyzer.exe
```

**Linux / macOS:**

```bash
./password_analyzer
```

## How the Program Works

1. Run the program.
2. Select an option from the main menu.
3. Choose custom password analysis or password policy comparison.
4. If custom analysis is selected, enter a password.
5. The program detects the character categories and validates the input.
6. Mathematical calculations are performed.
7. The analysis results are displayed.
8. Users can return to the menu or exit the program.

## Limitations

- The program supports printable ASCII characters rather than all Unicode characters.
- Search-space calculations are theoretical estimates and do not measure actual password randomness.
- Average brute-force time depends on an assumed guessing rate of 10 billion guesses per second.
- Strength classifications are educational thresholds, not official security certifications.
- Predefined policy comparisons are illustrative scenarios rather than universal security recommendations.

## Group Members

| Name | Student ID |
|---|---|
| Tasnia Hossain | 2121480642 |
| Sadia Anjum Sheikh Athoi | 2521922642 |
| Mahiraj Promo | 2622117042 |

## Academic Information

**Department:** Computer Science and Engineering  
**University:** North South University  
**Course:** CSE173 – Discrete Mathematics  
**Section:** 4  
**Group:** 8

---

## Conclusion

The Password Space Search Analyzer demonstrates the relationship between Discrete Mathematics and practical password security. By applying counting principles, mathematical calculations, and C programming concepts, the project provides an educational understanding of how password length and character-set size influence theoretical password search spaces.

**This project was developed for academic purposes as part of the CSE173 Discrete Mathematics course.**
